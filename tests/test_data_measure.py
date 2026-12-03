"""Tests for tools/original_target/data_measure.py ("data reproduced from source", lane O89, 2026-11-25): the
counting of proven, referenced and remaining bytes per kind over a synthetic kind map, the left-out vtable slots,
bss outside the file-backed total, the kinds taken from the supplied executable outside the measure (user,
2026-12-01, lane O221), and the receipt the progress series reads.

Run: python -m unittest discover -s tests"""
import json
import os
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools' / 'original_target'))
import data_measure as D     # noqa: E402

BASE = 0x400000


class FakeImage:
    """A kind map of 80 bytes: 16 of strings, 16 of tables, 16 of globals, 16 of bss, then 16 file-backed bytes of
    the excluded kinds (8 of imports, 4 of resources, 4 of headers)."""

    def __init__(self):
        self.base = BASE
        self.kind = bytearray([D.CODE['strings']] * 16 + [D.CODE['tables']] * 16 + [D.CODE['globals']] * 16 +
                              [D.BSS] * 16 + [D.CODE['imports']] * 8 + [D.CODE['resources']] * 4 +
                              [D.CODE['headers']] * 4)
        self.backed = [(BASE, BASE + 48), (BASE + 64, BASE + 80)]

    def kind_at(self, va):
        offset = va - self.base
        return self.kind[offset] if 0 <= offset < len(self.kind) else 0


class MeasureTest(unittest.TestCase):
    def setUp(self):
        self.saved = D.classify, D.item_starts
        D.classify = lambda pe, catalog, repository=None, library_data=(): FakeImage()
        D.item_starts = lambda image, repository=None, extra=(): sorted(set(extra) | {BASE + 40})

    def tearDown(self):
        D.classify, D.item_starts = self.saved

    def run_measure(self, copies, placeholders=(), relocations=(), bss=()):
        catalog = dict(regions=[dict(relocations=[dict(kind=6, target=t) for t in relocations])])
        proof = dict(copies=list(copies), placeholders=list(placeholders), bss=list(bss), refused=[])
        return D.measure(None, catalog, proof)

    def test_proven_bytes_counted_once_per_address(self):
        # Two objects emit the same literal (a COMDAT copy each): counted once.
        r = self.run_measure([(BASE, 8, '??_C@a', '.data'), (BASE, 8, '??_C@a', '.data'), (BASE + 16, 4, 'x', '.rdata')])
        self.assertEqual(r['reproduced_bytes'], 12)
        self.assertEqual(r['file_backed_bytes'], 64)
        self.assertEqual(r['measured_bytes'], 48)
        self.assertEqual(r['reproduced_percent'], 25.0)
        self.assertEqual(r['kinds']['strings']['proven'], 8)
        self.assertEqual(r['kinds']['tables']['proven'], 4)
        self.assertEqual(r['reproduced_ranges'], ['00400000-00400008', '00400010-00400014'])

    def test_vtable_slot_kept_from_original_is_left_out(self):
        r = self.run_measure([(BASE + 16, 16, '??_7X@@6B@', '.rdata')], placeholders=[(BASE + 20, 4)])
        self.assertEqual(r['reproduced_bytes'], 12)
        self.assertEqual(r['vtable_slot_bytes_left_out'], 4)

    def test_referenced_runs_to_next_item_or_proven_byte(self):
        # Target in globals at +32: the next item start is +40 (8 bytes referenced).
        r = self.run_measure([], relocations=[BASE + 32])
        self.assertEqual(r['kinds']['globals']['referenced'], 8)
        self.assertEqual(r['kinds']['globals']['rest'], 8)
        # A proven byte stops the run before the next item.
        r = self.run_measure([(BASE + 36, 2, 'g', '.data')], relocations=[BASE + 32])
        self.assertEqual(r['kinds']['globals']['referenced'], 4)

    def test_bss_is_outside_the_file_backed_total(self):
        r = self.run_measure([(BASE + 48, 8, 'z', '.bss')], bss=[(BASE + 48, 8)])
        self.assertEqual(r['reproduced_bytes'], 0)
        self.assertEqual(r['kinds']['bss']['bytes'], 16)
        self.assertEqual(r['kinds']['bss']['proven'], 0)
        self.assertEqual(r['bss_laid_out_bytes'], 8)

    def test_with_generated_modules_adds_each_block_once(self):
        # The authored headline stays; the sub-line adds a generated block over bytes no object proves (lane O104).
        catalog = dict(regions=[])
        proof = dict(copies=[(BASE + 16, 4, 'x', '.rdata')], placeholders=[], bss=[], refused=[])
        module = dict(name='m', range=['%08x' % (BASE + 16), '%08x' % (BASE + 32)], bytes=16,
                      flagged_constants=['K'])
        r = D.measure(None, catalog, proof, generated=[module])
        self.assertEqual(r['reproduced_bytes'], 4)
        self.assertEqual(r['with_generated_bytes'], 16)
        self.assertEqual(r['generated_modules'][0]['flagged_constants'], ['K'])
        r = D.measure(None, catalog, proof)
        self.assertEqual(r['with_generated_bytes'], r['reproduced_bytes'])

    def test_excluded_kinds_are_outside_the_measure(self):
        # Imports, resources and headers are taken from the supplied executable: reported on their own, never in the
        # denominator or the numerator, even were an object to lay bytes there.
        r = self.run_measure([(BASE, 16, 's', '.data'), (BASE + 64, 8, 'i', '.idata')])
        self.assertEqual(r['excluded_bytes'], 16)
        self.assertEqual(r['excluded_kinds'], ['imports', 'resources', 'headers'])
        self.assertEqual(r['measured_bytes'], 48)
        self.assertEqual(r['reproduced_bytes'], 16)
        self.assertAlmostEqual(r['reproduced_percent'], 33.333)
        self.assertEqual(r['kinds']['imports']['bytes'], 8)
        self.assertEqual(r['kinds']['resources']['bytes'], 4)
        self.assertEqual(r['kinds']['headers']['bytes'], 4)
        # A generated block over excluded bytes adds nothing to the sub-line.
        catalog = dict(regions=[])
        proof = dict(copies=[], placeholders=[], bss=[], refused=[])
        module = dict(name='m', range=['%08x' % (BASE + 40), '%08x' % (BASE + 80)], bytes=40)
        r = D.measure(None, catalog, proof, generated=[module])
        self.assertEqual(r['with_generated_bytes'], 8)

    def test_build_stamps_are_outside_the_measure(self):
        # Post-link build stamps (user approval 2026-12-03, lane O282): proven by the object's placeholder plus the
        # stamp step, yet never credited; their own figure, outside the denominator.
        def stamped(pe, catalog, repository=None, library_data=()):
            image = FakeImage()
            image.kind[40:48] = bytes([D.CODE['stamps']]) * 8
            return image
        D.classify = stamped
        r = self.run_measure([(BASE + 32, 16, 'g', '.data')])
        self.assertEqual(r['stamped_bytes'], 8)
        self.assertEqual(r['measured_bytes'], 40)
        self.assertEqual(r['excluded_bytes'], 16)
        self.assertEqual(r['reproduced_bytes'], 8)
        self.assertIn('Post-link build stamps', D.table_markdown(r))

    def test_restate_old_receipt(self):
        r = self.run_measure([(BASE, 16, 's', '.data')])
        old = {k: v for k, v in r.items() if k not in ('measured_bytes', 'excluded_bytes', 'excluded_kinds')}
        old.update(reproduced_percent=25.0, with_generated_percent=25.0)
        new = D.restate(old)
        self.assertEqual((new['measured_bytes'], new['excluded_bytes'], new['reproduced_bytes']), (48, 16, 16))
        self.assertAlmostEqual(new['reproduced_percent'], 33.333)

    def test_table_totals(self):
        r = self.run_measure([(BASE, 16, 's', '.data')])
        table = D.table_markdown(r)
        self.assertIn('| **Measured total (file-backed, less the kinds taken from the supplied executable)** | **48** '
                      '| **16** | **0** | **0** | **32** |', table)
        self.assertIn('| Resources (.rsrc): excluded, taken from the supplied executable | 4 | 0 | 0 | 0 | 4 |', table)
        self.assertIn('| **Taken from the supplied executable, not reproduced (user, 2026-12-01)** | **16** | **0** '
                      '| **0** | **0** | **16** |', table)

    def test_library_data_is_its_own_column(self):
        # Library data placed from the pinned archives (lane O288): its own column and figure, never in the headline;
        # bytes a compiled object also proves stay reproduced from source.
        catalog = dict(regions=[])
        proof = dict(copies=[(BASE + 16, 4, 'x', '.rdata')], placeholders=[], bss=[], refused=[])
        section = dict(range=['%08x' % (BASE + 16), '%08x' % (BASE + 28)], bytes=12, sha256='')
        r = D.measure(None, catalog, proof, library_data=[section])
        self.assertEqual(r['reproduced_bytes'], 4)
        self.assertEqual(r['library_data_bytes'], 8)
        self.assertEqual(r['library_data_placed_bytes'], 12)
        self.assertEqual(r['kinds']['tables']['library'], 8)
        self.assertEqual(r['kinds']['tables']['rest'], 4)
        self.assertIn('Placed from pinned libraries', D.table_markdown(r))


class ReceiptTest(unittest.TestCase):
    def test_progress_columns_from_newest_exact_receipt(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            self.assertEqual(D.progress_columns(root), dict(data_reproduced_bytes='', data_reproduced_share='',
                                                            data_with_generated_bytes='', data_with_generated_share='',
                                                            data_measured_bytes='', data_excluded_bytes='',
                                                            data_stamped_bytes=''))
            for name, exact, value, age in (('wfo1', True, 100, 20), ('wfo2', False, 300, 10), ('wfo3', True, 200, 0)):
                path = root / 'build' / 'r' / name / 'build-receipt.json'
                path.parent.mkdir(parents=True)
                path.write_text(json.dumps(dict(whole_file_exact=exact, data_reproduced_bytes=value,
                                                data_file_backed_bytes=400)))
                stamp = time.time() - age
                os.utime(path, (stamp, stamp))
            self.assertEqual(D.progress_columns(root), dict(data_reproduced_bytes=200, data_reproduced_share='50.000%',
                                                            data_with_generated_bytes='', data_with_generated_share='',
                                                            data_measured_bytes=400, data_excluded_bytes=0,
                                                            data_stamped_bytes=''))
            path = root / 'build' / 'r' / 'wfo4' / 'build-receipt.json'
            path.parent.mkdir(parents=True)
            path.write_text(json.dumps(dict(whole_file_exact=True, data_reproduced_bytes=200, data_file_backed_bytes=400,
                                            data_with_generated_bytes=300)))
            self.assertEqual(D.progress_columns(root), dict(data_reproduced_bytes=200, data_reproduced_share='50.000%',
                                                            data_with_generated_bytes=300,
                                                            data_with_generated_share='75.000%',
                                                            data_measured_bytes=400, data_excluded_bytes=0,
                                                            data_stamped_bytes=''))
            # A receipt after lane O221 names its denominator; one before it on the real image is restated.
            path = root / 'build' / 'r' / 'wfo5' / 'build-receipt.json'
            path.parent.mkdir(parents=True)
            path.write_text(json.dumps(dict(whole_file_exact=True, data_reproduced_bytes=100, data_file_backed_bytes=500,
                                            data_measured_bytes=400, data_excluded_bytes=100)))
            self.assertEqual(D.progress_columns(root)['data_reproduced_share'], '25.000%')
            path.write_text(json.dumps(dict(whole_file_exact=True, data_reproduced_bytes=374313,
                                            data_file_backed_bytes=D.FILE_BACKED_BYTES)))
            columns = D.progress_columns(root)
            self.assertEqual((columns['data_measured_bytes'], columns['data_excluded_bytes'],
                              columns['data_reproduced_share']), (607960, 103702, '61.569%'))


class HelpersTest(unittest.TestCase):
    def test_ranges_and_union(self):
        self.assertEqual(D.ranges_of(bytearray(b'\0\1\1\0\1'), BASE), ['00400001-00400003', '00400004-00400005'])
        self.assertEqual(D.union([(5, 8), (0, 2), (1, 4), (8, 9)]), [[0, 4], [5, 9]])

    def test_data_sections(self):
        self.assertTrue(D.is_data_section(dict(size=4, flags=0x40, name='.rdata')))
        self.assertTrue(D.is_data_section(dict(size=4, flags=0x80, name='.bss')))
        self.assertFalse(D.is_data_section(dict(size=4, flags=0x60000020, name='.text')))
        self.assertFalse(D.is_data_section(dict(size=4, flags=0x42000040, name='.debug$S')))
        self.assertFalse(D.is_data_section(dict(size=0, flags=0x40, name='.rdata')))


if __name__ == '__main__':
    unittest.main()
