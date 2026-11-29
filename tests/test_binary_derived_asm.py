"""Binary-derived inline assembly (user, 2026-11-29): `__asm` inside C++ only on allowlisted rows, each block cited to
its image range and the instructions VC6 does not emit from C; its own STATUS category, never C/C++ credit."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools/original_target'))
import canonical
from canonical import (validate_inline_asm, BINARY_DERIVED_ASM, binary_derived_header_blocks, inline_asm_blocks,
                       header_asm_specializations, header_asm_rows)
import status

CELL = 0x00474260
BLIT = 0x00487080

CELL_SOURCE = '''static int const ShroudTransparent = 0xFE;
void CellClass::Draw_Shroud_Or_Fog_Shape(Point2D const & drawpoint, Rect const & cliprect, int shapenum)
{
	int height = 1, width = 2;
	__asm {
		mov	edx, [height]
	rowloop:
		mov	ecx, [width]
	colloop:
		xor	eax, eax
		cmp	eax, [ShroudTransparent]
		dec	ecx
		jg	colloop
		dec	edx
		jg	rowloop
	}
}
'''

BLIT_HEADER = '''template<class T>
class BlitTransLucent50 : public Blitter {
	public:
		virtual void BlitForward(void * dest, void const * source, int len, int z_min, void *z_buff, void *a_buff, int alpha_level, int warp_offset) const;
};

template <>
inline void BlitTransLucent50<unsigned short>::BlitForward(void * dest, void const * source, int len, int z_min, void *z_buff, void *a_buff, int alpha_level, int warp_offset) const
{
	int count = len;
	__asm {
again:
		xor	eax,eax
		mov	ax,[edx+eax*2]
		shr	eax,1
		dec	[count]
		jg		again
	}
}

template <>
inline void BlitTransLucent50<unsigned char>::BlitForward(void * dest, void const * source, int len, int z_min, void *z_buff, void *a_buff, int alpha_level, int warp_offset) const
{
	__asm {
		dec	ecx
	}
}
'''


def row(entry, **extra):
    allowed = BINARY_DERIVED_ASM[entry]
    out = dict(entry=entry, body_bytes=675 if entry == CELL else 90, symbol=allowed['symbol'],
               source=allowed.get('source', 'src/convert.cpp'), inline_asm='binary-derived',
               inline_asm_citation=list(allowed['citations']))
    out.update(extra)
    return out


class BinaryDerivedAuditTests(unittest.TestCase):
    def check(self, source, region, blocks=None):
        return validate_inline_asm(source.encode(), region, None, blocks=blocks)

    def test_allowlisted_row_with_its_citation_is_accepted(self):
        self.assertEqual(self.check(CELL_SOURCE, row(CELL)), 1)

    def test_asm_without_a_flag_is_refused(self):
        region = row(CELL)
        del region['inline_asm'], region['inline_asm_citation']
        with self.assertRaises(ValueError):
            self.check(CELL_SOURCE, region)

    def test_row_off_the_allowlist_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'allowlist'):
            region = row(CELL)
            region['entry'] = 0x00474510
            self.check(CELL_SOURCE, region)

    def test_other_symbol_or_source_is_refused(self):
        with self.assertRaises(ValueError):
            self.check(CELL_SOURCE, row(CELL, symbol='?Draw_Fog_Shape@CellClass@@QAEXABVPoint2D@@ABV?$TRect@H@@H@Z'))
        with self.assertRaises(ValueError):
            self.check(CELL_SOURCE, row(CELL, source='src/display.cpp'))

    def test_citation_must_equal_the_allowlist(self):
        with self.assertRaisesRegex(ValueError, 'differs from the allowlist'):
            self.check(CELL_SOURCE, row(CELL, inline_asm_citation=['image 0x004744CB-0x004744FA: dec ecx']))

    def test_named_instruction_must_be_in_the_block(self):
        source = CELL_SOURCE.replace('\t\tdec\tecx\n', '\t\tsub\tecx, 1\n')
        with self.assertRaisesRegex(ValueError, 'names an instruction its block lacks'):
            self.check(source, row(CELL))

    def test_cited_range_must_lie_in_the_body(self):
        with self.assertRaisesRegex(ValueError, 'outside the row body'):
            self.check(CELL_SOURCE, row(CELL, body_bytes=0x100))

    def test_one_citation_per_block(self):
        source = CELL_SOURCE.replace('\t}\n}\n', '\t}\n\t__asm { dec ecx }\n}\n')
        with self.assertRaisesRegex(ValueError, 'One inline_asm_citation per __asm block'):
            self.check(source, row(CELL))

    def test_evidenced_flag_still_needs_a_tibsun_citation(self):
        with self.assertRaises(ValueError):
            self.check(CELL_SOURCE, row(CELL, inline_asm='evidenced'))

    def test_specialization_row_takes_the_header_block(self):
        specializations = header_asm_specializations({'blitblit.h': BLIT_HEADER.encode()})
        region = row(BLIT, symbol_prefix=BINARY_DERIVED_ASM[BLIT]['symbol'])
        special = header_asm_rows(region, specializations)
        self.assertEqual(len(special), 1)
        self.assertEqual(self.check('void convert() {}\n', region, blocks=special), 1)
        # A block of the row's own source is not the allowlisted specialization.
        with self.assertRaisesRegex(ValueError, 'outside the allowlisted specialization'):
            self.check(CELL_SOURCE, region, blocks=inline_asm_blocks(CELL_SOURCE))

    def test_header_allows_only_the_allowlisted_specialization_blocks(self):
        allowed = binary_derived_header_blocks('blitblit.h', BLIT_HEADER)
        blocks = [o for o, _ in inline_asm_blocks(BLIT_HEADER)]
        self.assertEqual(len(blocks), 2)
        self.assertEqual(allowed, {blocks[0]})
        self.assertEqual(binary_derived_header_blocks('other.h', BLIT_HEADER), set())


class BinaryDerivedStatusTests(unittest.TestCase):
    def test_category_is_left_out_of_c_body(self):
        regions = [dict(entry=0x401000, body_bytes=100, padding_bytes=4),
                   dict(entry=0x402000, body_bytes=40, padding_bytes=0, inline_asm='evidenced'),
                   dict(entry=CELL, body_bytes=675, padding_bytes=13, inline_asm='binary-derived')]
        c = status.coverage(dict(regions=regions))
        self.assertEqual((c['body'], c['evidenced_inline_asm'], c['binary_derived_inline_asm'], c['padding']),
                         (100, 40, 675, 17))
        self.assertTrue(status.inline_asm_region(regions[2]) and status.binary_derived_inline_asm(regions[2]))
        self.assertFalse(status.evidenced_inline_asm(regions[2]))

    def test_ledger_counts_the_rows_as_assembly(self):
        regions = [dict(entry=0x401000, body_bytes=100, padding_bytes=4),
                   dict(entry=0x600000, body_bytes=50, padding_bytes=2, inline_asm='binary-derived')]
        saved = status.HANDWRITTEN
        status.HANDWRITTEN = ()
        try:
            ledger = status.ledger(dict(regions=regions), 0x300000)
        finally:
            status.HANDWRITTEN = saved
        self.assertEqual(ledger['in_scope_matched'], 100)
        self.assertEqual(ledger['asm'], 50)

    def test_allowlisted_rows_keep_their_handwritten_ranges(self):
        for entry in BINARY_DERIVED_ASM:
            self.assertTrue(status.inside(entry, [(a, b) for a, b, _ in status.HANDWRITTEN]))


if __name__ == '__main__':
    unittest.main()
