"""Run with python3 -m unittest. No third-party files are needed."""
import json
from pathlib import Path
import tempfile
import unittest
from zipfile import ZipFile
from unittest.mock import patch

import shelf


class Collection(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.src = Path(tmp.name).resolve()
        self.root = self.src/'output'
        zpath = self.src/'example.zip'
        with ZipFile(zpath, 'w') as z:
            z.writestr('License.txt', 'CC0')
            z.writestr('box.gltf', json.dumps({
                'asset':{'version':'2.0'},
                'buffers':[{'uri':'data.bin','byteLength':3}],
                'bufferViews':[{'buffer':0,'byteLength':3}],
                'images':[{'uri':'Textures/blue%20sky.png'}]
            }))
            z.writestr('data.bin',b'box')
            z.writestr('Textures/blue sky.png', b'\x89PNG\r\n\x1a\n')
        p = dict(id='example', archive=zpath.name, license='CC0-1.0',
                 source='https://example.org/', sha256=shelf.sha(zpath.read_bytes()))
        context = patch.object(shelf, 'PACKS', [p,dict(p,id='variant')])
        context.start()
        self.addCleanup(context.stop)

    def test_relative_uri_alignment_and_alias(self):
        shelf.ingest(self.root, self.src)
        rows = json.loads((self.root/'catalog.json').read_text())
        self.assertEqual(len(rows),1)
        self.assertEqual(shelf.stats(rows)['packs'],2)
        f = shelf.checked(self.root, rows[0])
        g,b = shelf.unpack(f.read_bytes())
        self.assertNotIn('uri',g['images'][0])
        self.assertEqual(b[:4], b'box\0')
        self.assertEqual(b[4:8], b'\x89PNG')
        f.write_bytes(b'corrupt')
        with self.assertRaises(ValueError):
            shelf.checked(self.root,rows[0])

    def test_untrusted_archive(self):
        (self.src/'example.zip').write_bytes(b'changed')
        with self.assertRaises(SystemExit):
            shelf.ingest(self.root,self.src)
        self.assertFalse(self.root.exists())

    def test_motion_search(self):
        rows = [dict(id='pets/dog',name='dog',clips=['Run_Fast'])]
        self.assertEqual(shelf.search(rows,'dog','run fast'),rows)
        self.assertFalse(shelf.search(rows,'dog','walk'))
