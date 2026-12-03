"""Tests for the placement of tracked assembly modules' data sections (assembly_build.prove_data, owner ruling
2026-12-01, lane O223) and their count in the data measure (data_measure.measure): a section is placed whole only
when accepted evidence binds every named symbol of it to one original address and every byte equals the original
there; otherwise it is refused with the reason and its first differing byte.

Run: python -m unittest discover -s tests"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools' / 'original_target'))
import assembly_build as AB     # noqa: E402
import data_measure as D        # noqa: E402

DATA_AT = 0x801000
RAW = [(0x800000, 0x802000)]


class FakeCoff:
    """Section 1: code (a procedure referencing the data); section 2: .data with the given bytes and symbols."""

    def __init__(self, data, names, code_relocs, code=b'\0' * 16, data_relocs=(), flags=0xC0300040):
        self.sections = [dict(name='.text', size=len(code), flags=0x60500020, data=code, relocs=list(code_relocs)),
                         dict(name='.data', size=len(data), flags=flags, data=data, relocs=list(data_relocs))]
        self.symbols = {0: dict(name='.data', value=0, section=2, storage=3)}
        for i, (name, value, storage) in enumerate(names, 1):
            self.symbols[i] = dict(name=name, value=value, section=2, storage=storage)


def code_with_addends(*addends):
    code = bytearray(16)
    for i, a in enumerate(addends):
        struct.pack_into('<I', code, 4 * i, a)
    return bytes(code)


def row(*resolved):
    return dict(source='asm/m.asm', symbol='_Proc', section_index=0, section_offset=0,
                relocations=[dict(offset=4 * i, type=6, resolved=r) for i, r in enumerate(resolved)])


class ProveDataTest(unittest.TestCase):
    def setUp(self):
        self.table = bytes(range(1, 33))
        self.image = {DATA_AT + i: b for i, b in enumerate(self.table)}

    def original(self, va, n):
        return bytes(self.image.get(va + i, 0) for i in range(n))

    def prove(self, coff, rows, references=None, taken=()):
        return AB.prove_data('asm/m.asm', coff, rows, references or {}, self.original, RAW, taken)

    def test_placed_when_bound_and_exact(self):
        # A static label at 0 and a public at 16, each referenced by the procedure (symbol-relative addends 0, 4).
        coff = FakeCoff(self.table, [('tabA', 0, 3), ('_tabB', 16, 2)], [(0, 1, 6), (4, 2, 6)], code_with_addends(0, 4))
        placed, refused = self.prove(coff, [row(DATA_AT, DATA_AT + 20)])
        self.assertEqual(refused, [])
        self.assertEqual(placed[0]['range'], ['%08x' % DATA_AT, '%08x' % (DATA_AT + 32)])
        self.assertEqual(placed[0]['data'], self.table)
        self.assertEqual(placed[0]['bound_symbols'], ['_tabB', 'tabA'])

    def test_section_symbol_binds_the_base(self):
        # MASM refers to an unnamed offset through the section symbol plus addend.
        coff = FakeCoff(self.table, [], [(0, 0, 6)], code_with_addends(8))
        placed, refused = self.prove(coff, [row(DATA_AT + 8)])
        self.assertEqual(len(placed), 1)

    def test_accepted_reference_binds_by_its_own_name(self):
        coff = FakeCoff(self.table, [('_tabA', 0, 2), ('_tabB', 16, 2)], [(0, 1, 6)], code_with_addends(0))
        placed, refused = self.prove(coff, [row(DATA_AT)])
        self.assertIn('_tabB', refused[0]['reason'])          # no reference names _tabB
        placed, refused = self.prove(coff, [row(DATA_AT)], {'_tabB': {DATA_AT + 16}})
        self.assertEqual(len(placed), 1)
        # A C++ name for the same address is another symbol: it binds nothing.
        placed, refused = self.prove(coff, [row(DATA_AT)], {'?tabB@@3HA': {DATA_AT + 16}})
        self.assertEqual(placed, [])

    def test_refused_when_a_byte_differs(self):
        self.image[DATA_AT + 9] = 0xEE
        coff = FakeCoff(self.table, [('tabA', 0, 3)], [(0, 1, 6)], code_with_addends(0))
        placed, refused = self.prove(coff, [row(DATA_AT)])
        self.assertEqual(placed, [])
        self.assertIn('bytes differ', refused[0]['reason'])
        self.assertEqual(refused[0]['first_difference'], {'%08x' % DATA_AT: '%08x' % (DATA_AT + 9)})

    def test_refused_when_bound_at_several_addresses(self):
        # The image has 4 more bytes before the second label (winasm's LineBuffer case).
        coff = FakeCoff(bytes(32), [('top', 0, 3), ('line', 16, 3)], [(0, 1, 6), (4, 2, 6)], code_with_addends(0, 0))
        placed, refused = self.prove(coff, [row(DATA_AT, DATA_AT + 20)])
        self.assertEqual(placed, [])
        self.assertIn('several addresses', refused[0]['reason'])
        self.assertEqual(sorted(refused[0]['bindings']), ['%08x' % DATA_AT, '%08x' % (DATA_AT + 4)])

    def test_refused_with_relocations_outside_raw_or_overlapping(self):
        coff = FakeCoff(self.table, [('tabA', 0, 3)], [(0, 1, 6)], code_with_addends(0), data_relocs=[(0, 1, 6)])
        self.assertIn('relocations', self.prove(coff, [row(DATA_AT)])[1][0]['reason'])
        coff = FakeCoff(self.table, [('tabA', 0, 3)], [(0, 1, 6)], code_with_addends(0))
        self.assertIn('outside the raw part', self.prove(coff, [row(0x802000 - 16)])[1][0]['reason'])
        self.assertIn('overlaps', self.prove(coff, [row(DATA_AT)], taken=[(DATA_AT + 30, DATA_AT + 40)])[1][0]['reason'])

    def test_no_binding_no_placement(self):
        coff = FakeCoff(self.table, [('tabA', 0, 3)], [], code_with_addends(0))
        placed, refused = self.prove(coff, [])
        self.assertEqual(placed, [])
        self.assertIn('no accepted reference', refused[0]['reason'])

    def test_uninitialised_section_refused(self):
        coff = FakeCoff(b'', [('buf', 0, 3)], [(0, 1, 6)], code_with_addends(0), flags=0xC0300080)
        coff.sections[1]['size'] = 64
        self.assertIn('uninitialised', self.prove(coff, [row(DATA_AT)])[1][0]['reason'])

    def test_revised_sources_never_place_data(self):
        # place_data walks the archive sources only.
        self.assertIn("for source in assembly['sources']:", Path(AB.__file__).read_text())


BASE = 0x400000


class FakeImage:
    def __init__(self):
        self.base = BASE
        self.kind = bytearray([D.CODE['tables']] * 16 + [D.CODE['globals']] * 8 + [D.CODE['zero_runs']] * 8)
        self.backed = [(BASE, BASE + 32)]

    def kind_at(self, va):
        offset = va - self.base
        return self.kind[offset] if 0 <= offset < len(self.kind) else 0


class MeasureTest(unittest.TestCase):
    def setUp(self):
        self.saved = D.classify, D.item_starts
        D.classify = lambda pe, catalog, repository=None, library_data=(): FakeImage()
        D.item_starts = lambda image, repository=None, extra=(): sorted(set(extra))

    def tearDown(self):
        D.classify, D.item_starts = self.saved

    def test_assembly_data_counts_in_the_authored_figure(self):
        proof = dict(copies=[(BASE, 20, 'x', '.rdata')], placeholders=[], bss=[], refused=[])
        section = dict(source='asm/m.asm', section='.data', range=['%08x' % (BASE + 16), '%08x' % (BASE + 32)],
                       bytes=16, sha256='')
        r = D.measure(None, dict(regions=[]), proof, assembly_data=[section])
        self.assertEqual(r['reproduced_bytes'], 32)                  # 20 compiled + 12 only assembly; once each
        self.assertEqual(r['assembly_data_bytes'], 12)
        self.assertEqual(r['with_generated_bytes'], 32)
        self.assertEqual(r['assembly_data_sections'][0]['kinds'], dict(globals=8, zero_runs=8))
        self.assertEqual(r['assembly_data_sections'][0]['counted_bytes'], 16)
        without = D.measure(None, dict(regions=[]), proof)
        self.assertEqual(without['reproduced_bytes'], 20)
        self.assertEqual(without['assembly_data_bytes'], 0)


if __name__ == '__main__':
    unittest.main()
