"""Build an optional file:// gallery with local Three.js and model chunks."""
import base64
import json
import os
from pathlib import Path
import subprocess
import shelf

here = shelf.HERE
root = Path(os.environ.get('REELSHELF_HOME') or shelf.DEFAULT).expanduser().resolve()
rows = json.loads((root / 'catalog.json').read_text())
lib = here / 'node_modules/three'
build = here / 'node_modules/.bin/esbuild'
target = root / 'gallery'
target.mkdir(exist_ok=True)
subprocess.run([str(build),str(here/'viewer.js'),'--bundle','--minify',
                '--outfile='+str(target/'viewer.js')],check=True)
shelf.write(target/'Three-LICENSE.txt',(lib/'LICENSE').read_bytes())
groups = {}
variants = (item for row in rows for item in [row] + row.get('aliases', []))
for r in variants:
    if r['kind']!='fbx':
        data = shelf.checked(root,r).read_bytes()
        groups.setdefault(r['pack'],{})[r['id']] = base64.b64encode(data).decode()
for name, values in groups.items():
    shelf.write(target/(name+'.js'),('window.modelData='+json.dumps(values)+';\n').encode())
shelf.write(target/'index.js',('window.shelfRows='+json.dumps(rows)+';\n').encode())
shelf.write(root/'Browse-ReelShelf.html',(here/'viewer.html').read_bytes())
print('Ready:',root/'Browse-ReelShelf.html')
