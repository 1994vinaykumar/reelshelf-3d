"""Check the inputs used by the release film without running the renderer."""
import json
from pathlib import Path
import unittest

import shelf


class DemoTest(unittest.TestCase):
    def test_film_inputs(self):
        demo = Path(__file__).resolve().parent / "demo"
        root = demo / "assets"
        rows = json.loads((root / "catalog.json").read_text())
        ids = (demo / "assets.txt").read_text().splitlines()
        self.assertEqual(len(set(ids)), 22)
        self.assertEqual([row["id"] for row in rows], ids)
        self.assertEqual(ids[0], "kenney-cube-pets/animal-fox")
        clips = {"head-tilt", "run", "jump", "hover", "idle", "wave"}
        self.assertLessEqual(clips, set(rows[0]["clips"]))
        for row in rows:
            with self.subTest(model=row["id"]):
                self.assertEqual(row["license"], "CC0-1.0")
                shelf.checked(root, row)
