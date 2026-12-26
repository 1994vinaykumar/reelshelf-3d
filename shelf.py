#!/usr/bin/env python3
"""Build, verify and search a local collection of CC0 models."""
import argparse, base64, csv, hashlib, json, os, posixpath, re, shutil, struct, zipfile
from pathlib import Path
from urllib.parse import unquote

HERE = Path(__file__).resolve().parent
PACKS = json.loads((HERE/'packs.json').read_text())
POINTER = HERE/'library.path'
DEFAULT = POINTER.read_text().strip() if POINTER.exists() else HERE.parent/'ReelShelf'


def slug(s):
    s = re.sub('([a-z0-9])([A-Z])', r'\1-\2', s)
    return re.sub('[^a-z0-9]+','-',s.lower()).strip('-')


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix+'.part')
    tmp.write_bytes(data)
    tmp.replace(path)


def save(path, value):
    write(path, (json.dumps(value, indent=1)+'\n').encode())


def require(value, message):
    if not value:
        raise ValueError(message)


def unpack(data):
    magic, v, length, n, tag = struct.unpack_from('<4sIII4s', data)
    require((magic,v,length,tag) == (b'glTF',2,len(data),b'JSON'), 'Invalid GLB')
    g = json.loads(data[20:20+n])
    off = 20+n
    if off == length:
        return g, b''
    size, tag = struct.unpack_from('<I4s', data, off)
    require(tag == b'BIN\0' and off+8+size == length, 'Invalid BIN chunk')
    return g, data[off+8:]


def verify_glb(data):
    g, blob = unpack(data)
    require(g['asset']['version']=='2.0' and len(g['buffers'])==1, 'Invalid header')
    require('uri' not in g['buffers'][0] and g['buffers'][0]['byteLength']<=len(blob), 'External buffer')
    for v in g['bufferViews']:
        require(v['buffer']==0 and 0<=v.get('byteOffset',0)<=len(blob)-v['byteLength'], 'Buffer bounds')
    for image in g.get('images',[]):
        require('uri' not in image and 0<=image['bufferView']<len(g['bufferViews']), 'External image')
    for a in g.get('animations',[]):
        require(a['channels'] and a['samplers'], 'Empty animation')
        for c in a['channels']:
            require(0<=c['sampler']<len(a['samplers']) and 0<=c['target']['node']<len(g['nodes']), 'Clip target')
    return g


def convert(z, file, lookup):
    def read(uri):
        if uri.startswith('data:') and ';base64,' in uri:
            return base64.b64decode(uri.split(',',1)[1],validate=True)
        target = posixpath.normpath(posixpath.join(posixpath.dirname(file), unquote(uri)))
        return z.read(lookup[target.lower()])

    if file.lower().endswith('.glb'):
        g, raw = unpack(z.read(file))
    else:
        g, raw = json.loads(z.read(file)), b''
    blob = bytearray()
    starts = []

    def align():
        blob.extend(b'\0'*(-len(blob)%4))

    for buf in g['buffers']:
        align()
        starts.append(len(blob))
        data = read(buf['uri']) if 'uri' in buf else raw
        require(len(data)>=buf['byteLength'], 'Short buffer')
        blob.extend(data[:buf['byteLength']])
    for v in g['bufferViews']:
        v['byteOffset'] = v.get('byteOffset',0)+starts[v['buffer']]
        v['buffer'] = 0
    for i in g.get('images',[]):
        if 'uri' in i:
            data = read(i.pop('uri'))
            align()
            require(data.startswith((b'\x89PNG',b'\xff\xd8')), 'Unknown texture type')
            i['mimeType'] = 'image/png' if data.startswith(b'\x89PNG') else 'image/jpeg'
            i['bufferView'] = len(g['bufferViews'])
            g['bufferViews'].append(dict(buffer=0,byteOffset=len(blob),byteLength=len(data)))
            blob.extend(data)
    g['buffers'] = [dict(byteLength=len(blob))]
    align()
    js = json.dumps(g,separators=(',',':'),ensure_ascii=False).encode()
    js += b' '*(-len(js)%4)
    result = struct.pack('<4sIII4s',b'glTF',2,28+len(js)+len(blob),len(js),b'JSON')+js
    result += struct.pack('<I4s',len(blob),b'BIN\0')+blob
    return result, verify_glb(result)


def stats(rows):
    return dict(items=len(rows), packs=len({x['pack'] for r in rows for x in [r]+r.get('aliases',[])}),
                models=sum(r['kind']=='model' for r in rows), fbx=sum(r['kind']=='fbx' for r in rows),
                motion_files=sum(r['kind']=='motion' for r in rows),
                animated_models=sum(bool(r['clips']) and r['kind']=='model' for r in rows),
                clip_entries=sum(len(r['clips']) for r in rows),
                clip_names=len({a for r in rows for a in r['clips']}))


def ingest(root, folder):
    issues, imported = [], 0
    for p in PACKS:
        key = p['id']
        src = folder/p['archive']
        if not src.is_file():
            continue
        if sha(src.read_bytes()) != p['sha256']:
            issues.append([key,'Unrecognised archive checksum, skipped'])
            continue
        out = root/'packs'/key
        rows, used = [], set()
        with zipfile.ZipFile(src) as z:
            lookup = {x.lower():x for x in z.namelist()}
            lic = z.read(next(x for x in z.namelist() if x.lower().endswith('license.txt')))
            require(b'CC0' in lic,key)
            save(out/'source.json',p)
            write(out/'License.txt',lic)
            for x in sorted(z.namelist()):
                ext = Path(x).suffix.lower()
                if x.startswith('Skins/') and ext=='.png':
                    write(out/'skins'/Path(x).name,z.read(x))
                if ext not in ('.gltf','.glb') and not (ext=='.fbx' and key.endswith('characters-survivors')):
                    continue
                kind = 'motion' if x.startswith('Animations/') else 'model'
                try:
                    if ext=='.fbx':
                        data, g, kind = z.read(x), {}, 'fbx'
                    else:
                        data, g = convert(z,x,lookup)
                        ext = '.glb'
                    digest = sha(data)
                    stem = slug(Path(x).stem.replace('.gltf',''))
                    if stem in used:
                        stem += '-'+digest[:10]
                    used.add(stem)
                    path = out/(stem+ext)
                    clips = [a.get('name',str(i)) for i,a in enumerate(g.get('animations',[]))]
                    write(path,data)
                    rows.append(dict(id=key+'/'+stem, pack=key, name=stem, kind=kind,
                                     path=path.relative_to(root).as_posix(), clips=clips,
                                     skinned=bool(g.get('skins')), sha256=digest,
                                     source=p['source'], license=p['license']))
                except (ValueError,KeyError,IndexError,struct.error) as err:
                    issues.append([key,x,repr(err)])
        save(out/'index.json',rows)
        imported += 1
    if not imported:
        raise SystemExit('No pinned archives imported. Check filenames and hashes. '+str(issues[:2]))
    rows, seen = [], {}
    for index in sorted((root/'packs').glob('*/index.json')):
        for item in json.loads(index.read_text()):
            if item['sha256'] not in seen:
                rows.append(item)
                seen[item['sha256']] = item
            else:
                seen[item['sha256']].setdefault('aliases',[]).append(item)
    save(root/'catalog.json',rows)
    save(root/'summary.json',stats(rows))
    save(root/'issues.json',issues)
    with (root/'catalog.csv').open('w',newline='') as f:
        fields = ['id','pack','kind','path','clips','source','license','sha256']
        w = csv.DictWriter(f,fieldnames=fields,extrasaction='ignore')
        w.writeheader()
        for row in rows:
            w.writerow(dict(row,clips=' | '.join(row['clips'])))
    print('Imported',imported,'packs.',stats(rows))
    if issues:
        raise SystemExit(f'{len(issues)} issues, see issues.json. First: {issues[0]}')


def search(rows,q,clip):
    words = slug(q).split('-')
    def score(r):
        return (r['name']!=slug(q),not r['name'].startswith(slug(q)),not bool(r['clips']),len(r['name']),r['id'])
    return sorted((r for r in rows if all(w in r['id'] for w in words)
                   and (not clip or any(slug(clip) in slug(a) for a in r['clips']))), key=score)


def checked(root,row):
    key = row['id']
    require(re.fullmatch('[a-z0-9-]+/[a-z0-9-]+',key) and row['path'] in
            {'packs/'+key+s for s in ['.glb','.fbx']},key)
    f = (root/row['path']).resolve()
    require(f.is_relative_to(root) and b'CC0' in (f.parent/'License.txt').read_bytes(),key)
    require(json.loads((f.parent/'source.json').read_text()) in PACKS,key)
    data = f.read_bytes()
    require(sha(data)==row['sha256'],key)
    if f.suffix=='.glb':
        verify_glb(data)
    return f


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path(os.environ.get('REELSHELF_HOME') or DEFAULT))
    sub = parser.add_subparsers(dest='action',required=True)
    sub.add_parser('import').add_argument('folder',type=Path)
    for name in ['stats','verify','clips','path']:
        sub.add_parser(name)
    s = sub.add_parser('find')
    s.add_argument('query',nargs='?',default='')
    s.add_argument('--clip',default='')
    s.add_argument('--limit',type=int,default=8)
    s = sub.add_parser('stage')
    s.add_argument('destination',type=Path)
    s.add_argument('ids',nargs='+')
    args = parser.parse_args()
    root = args.root.expanduser().resolve()
    if args.action=='path':
        return print(root)
    if args.action=='import':
        return ingest(root,args.folder)
    if not (root/'catalog.json').is_file():
        raise SystemExit('Catalogue missing at '+str(root))
    rows = json.loads((root/'catalog.json').read_text())
    if args.action=='stats':
        print(stats(rows))
    if args.action=='clips':
        print('\n'.join(sorted({c for r in rows for c in r['clips']})))
    expanded = [x for row in rows for x in [row]+row.get('aliases',[])]
    if args.action=='find':
        for r in search(expanded,args.query,args.clip)[:args.limit]:
            print(r['id'],r['kind'],len(r['clips']),'clips',
                  ', '.join(c for c in r['clips'] if slug(args.clip) in slug(c))[:160])
    if args.action=='verify':
        require(rows and len({r['id'] for r in rows})==len(rows),'Empty catalogue or duplicate ID')
        for row in expanded:
            checked(root,row)
        print('Verified files, GLB structure and licences:',len(rows))
    if args.action=='stage':
        byid = {row['id']:row for row in expanded}
        if set(args.ids)-byid.keys():
            raise SystemExit('Unknown IDs: '+str(set(args.ids)-byid.keys()))
        dst = args.destination
        selected = [{field:v for field,v in byid[k].items() if field!='aliases'} for k in dict.fromkeys(args.ids)]
        files = [checked(root,row) for row in selected]
        dst.mkdir(parents=True,exist_ok=False)
        for f in files:
            target = dst/'packs'/f.parent.name
            target.mkdir(parents=True,exist_ok=True)
            for x in [f,f.parent/'License.txt',f.parent/'source.json']:
                shutil.copy2(x,target/x.name)
            if (f.parent/'skins').exists():
                shutil.copytree(f.parent/'skins',target/'skins',dirs_exist_ok=True)
        save(dst/'catalog.json',selected)
        print('Staged',len(selected),'items at',dst)


if __name__=='__main__':
    main()
