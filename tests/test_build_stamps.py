"""Tests for the post-link build stamp step (tools/original_target/build_stamps.py, manifests/build_stamps.json; user
approval 2026-12-03, lane O282): the source's placeholders, stamped from the manifest's meaning-level values, give the
original's 128 bytes; the step refuses source that already carries the stamp.

Run: python -m unittest discover -s tests"""
import json
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools' / 'original_target'))
import build_stamps as S     # noqa: E402

CONFIG = ROOT / 'private/original-target.interactive.json'


def placeholders():
    """{name: 64 bytes} of the records as src/globals.cpp lays them (the string literal plus its NUL)."""
    text = (ROOT / 'src/globals.cpp').read_text()
    found = {}
    for name, literal in re.findall(r'char (Build\w+)\s*\[64\] = \{\s*"([^"\\]*)"\s*\};', text):
        found[name] = literal.encode('ascii') + b'\0'
    return found


def original_reader():
    if not CONFIG.exists():
        return None
    executable = Path(json.loads(CONFIG.read_text())['executable'])
    if not executable.exists():
        return None
    import pefile
    pe = pefile.PE(str(executable), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    return lambda va, count: pe.get_data(va - base, count)


class ManifestTest(unittest.TestCase):
    def test_values_are_held_by_meaning(self):
        doc = S.load()
        kinds = {f['type'] for r in doc['records'] for f in r['fields']}
        self.assertEqual(kinds, {'uint32', 'cstring', 'filetime'})
        text = (ROOT / 'manifests/build_stamps.json').read_text()
        self.assertNotRegex(text, r'\\x[0-9A-Fa-f]{2}|\\u00')             # no byte escapes
        self.assertEqual(sum(e - s for s, e in S.ranges(doc)), 128)

    def test_filetime_from_iso(self):
        field = dict(name='t', type='filetime', value='1601-01-01T00:00:01')
        self.assertEqual(S.field_bytes(field), (10 ** 7).to_bytes(8, 'little'))


class StampTest(unittest.TestCase):
    def setUp(self):
        self.doc = S.load()
        self.places = placeholders()

    def test_source_lays_the_placeholders(self):
        self.assertEqual(sorted(self.places), ['BuildDate', 'BuildNumber'])
        for record in self.doc['records']:
            data = self.places[record['name']]
            self.assertEqual(len(data), record['size'])
            self.assertTrue(data.startswith(record['marker'].encode('ascii')))

    def test_reproduces_the_original_128_bytes(self):
        original = original_reader()
        if original is None:
            self.skipTest('the supplied executable is not available')
        for record in self.doc['records']:
            address = int(record['address'], 16)
            self.assertEqual(S.stamp(self.places[record['name']], address, self.doc),
                             original(address, record['size']), record['name'])

    def test_whole_block_and_data_outside(self):
        original = original_reader()
        if original is None:
            self.skipTest('the supplied executable is not available')
        # globals' .data block 0x7D88D4-0x7D8967: the stamp step changes only the two records.
        block = bytearray(original(0x7D88D4, 148))
        for record in self.doc['records']:
            at = int(record['address'], 16) - 0x7D88D4
            block[at:at + record['size']] = self.places[record['name']]
        self.assertEqual(S.stamp(bytes(block), 0x7D88D4, self.doc), original(0x7D88D4, 148))
        self.assertEqual(S.stamp(b'\1' * 8, 0x401000, self.doc), b'\1' * 8)

    def test_refusals(self):
        record = self.doc['records'][0]
        address = int(record['address'], 16)
        data = self.places[record['name']]
        stamped = S.stamp(data, address, self.doc)
        with self.assertRaises(ValueError):          # the stamp written into the source
            S.stamp(stamped, address, self.doc)
        with self.assertRaises(ValueError):          # no marker
            S.stamp(b' ' * 64, address, self.doc)
        with self.assertRaises(ValueError):          # record cut by the data's end
            S.stamp(data[:32], address, self.doc)


if __name__ == '__main__':
    unittest.main()
