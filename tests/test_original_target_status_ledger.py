"""status.py ledger split: CRT/library and handwritten assembly booked apart, in-scope percentage beside .text."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools/original_target'))
import status

START = status.TEXT_START
# A .text that reaches 0x100 bytes past CRT_START, so the CRT span is 0x100 bytes.
TEXT = status.CRT_START + 0x100 - START


def region(entry, body, padding=0, **extra):
    return dict(entry=entry, body_bytes=body, padding_bytes=padding, population='p1', **extra)


class LedgerSplitTests(unittest.TestCase):
    def setUp(self):
        self.saved = status.HANDWRITTEN
        status.HANDWRITTEN = ((0x500000, 0x500040, 'codec'), (status.CRT_START - 0x10, status.CRT_START + 0x10, 'tail'))

    def tearDown(self):
        status.HANDWRITTEN = self.saved

    def test_categories_are_disjoint(self):
        catalog = dict(regions=[region(0x401000, 100, 4), region(status.CRT_START + 0x20, 16, 0)])
        split = status.ledger(catalog, TEXT)
        self.assertEqual(split['asm'], 0x40 + 0x20)
        self.assertEqual(split['crt'], 0x100 - 0x10)          # the handwritten tail wins the overlap
        self.assertEqual(split['crt_matched'], 16)
        self.assertEqual(split['in_scope_matched'], 100)
        self.assertEqual(split['in_scope_total'], TEXT - (0x100 - 0x10) - 0x60 - 4)

    def test_evidenced_region_joins_handwritten_once(self):
        overlapping = region(0x500020, 0x40, inline_asm='evidenced', inline_asm_citation='TibSun lcw.cpp:1')
        separate = region(0x600000, 0x30, inline_asm='evidenced', inline_asm_citation='TibSun conquer.cpp:346')
        split = status.ledger(dict(regions=[overlapping, separate]), TEXT)
        self.assertEqual(split['asm'], 0x60 + 0x20 + 0x30)   # union 0x500000-0x500060, tail, separate
        self.assertEqual(split['in_scope_matched'], 0)

    def test_matched_bytes_inside_a_handwritten_range_are_not_in_scope(self):
        split = status.ledger(dict(regions=[region(0x500000, 0x40, 0)]), TEXT)
        self.assertEqual((split['asm_matched'], split['in_scope_matched']), (0x40, 0))

    def test_regions_without_entry_and_short_text_count_as_in_scope(self):
        split = status.ledger(dict(regions=[dict(body_bytes=100, padding_bytes=4, population='p1')]), 1000)
        self.assertEqual(split, dict(crt=0, crt_matched=0, asm=0, asm_matched=0, in_scope_matched=100,
                                     in_scope_total=996))

    def test_render_keeps_existing_rows_and_adds_the_split(self):
        catalog = dict(regions=[region(0x401000, 100, 4), region(status.CRT_START + 0x20, 16, 0)])
        text = status.render(catalog, TEXT, [])
        lines = text.splitlines()
        self.assertIn('| Matched C/C++ body bytes | 116 ({:.2f}% of .text) |'.format(11600.0 / TEXT), lines)
        self.assertIn('| Frozen padding bytes | 4 |', lines)
        self.assertIn('| Original .text scaffold bytes | {:,} |'.format(TEXT - 120), lines)
        self.assertIn('| C runtime / library bytes (.text >= 0x781000; library ledger, not source credit) '
                      '| 240 ({:.2f}% of .text; 16 matched) |'.format(24000.0 / TEXT), lines)
        total = TEXT - 240 - 0x60 - 4
        self.assertIn('| In-scope matched C/C++ bytes (of .text minus CRT, handwritten assembly and in-scope '
                      'padding) | 100 of {:,} ({:.2f}%) |'.format(total, 10000.0 / total), lines)
        self.assertLess(lines.index('| Frozen padding bytes | 4 |'),
                        [i for i, l in enumerate(lines) if l.startswith('| C runtime')][0])


class HandwrittenListTests(unittest.TestCase):
    def test_ranges_are_ordered_disjoint_and_inside_text(self):
        spans = sorted((a, b) for a, b, _ in status.HANDWRITTEN)
        self.assertTrue(all(a < b for a, b in spans))
        self.assertTrue(all(p[1] <= n[0] for p, n in zip(spans, spans[1:])))
        self.assertTrue(all(status.TEXT_START <= a for a, _ in spans))



class OwnBoundTests(unittest.TestCase):
    def test_rows_bound_by_their_own_population_are_counted_with_their_donors(self):
        catalog = dict(regions=[region(0x401000, 16), region(0x401010, 8, bound_population='p2'),
                                region(0x401020, 4, bound_population='p2'), region(0x401030, 2, bound_population='p3')])
        self.assertEqual(status.own_bound_coverage(catalog), (3, 14, 2))
        self.assertIn('| 3 rows, 14 bytes, 2 donor populations |', status.own_bound_line(catalog))

    def test_files_defining_declarations_only_are_listed_per_file(self):
        texts = {'src/recovered/a.cpp': b'#define VECTOR_DECLARATIONS_ONLY\nint F();\n', 'src/recovered/b.cpp': b'int G();\n'}
        catalog = dict(regions=[dict(region(0x401000, 16), source='src/recovered/a.cpp'),
                                dict(region(0x401010, 8), source='src/recovered/a.cpp'),
                                dict(region(0x401020, 8), source='src/recovered/b.cpp')])
        self.assertEqual(status.declarations_only_files(catalog, texts.__getitem__), ['src/recovered/a.cpp'])
        self.assertIn('| 1 (a.cpp) |', status.declarations_only_line(catalog, texts.__getitem__))

    def test_declarations_only_rows_are_judgment_calls(self):
        catalog = dict(regions=[region(0x401000, 16, declarations_only=True), region(0x401010, 8)])
        self.assertIn('declarations_only', status.JUDGMENT_FLAGS)
        self.assertEqual(status.judgment_coverage(catalog), (1, 16))

if __name__ == '__main__':
    unittest.main()


class FunctionStatsTest(unittest.TestCase):
    def test_counts_and_partial_average(self):
        import status
        treemap = [dict(entry=0x401000, bytes=100, status='exact'),
                   dict(entry=0x402000, bytes=100, status='draft'),
                   dict(entry=0x403000, bytes=100, status='remaining'),
                   dict(entry=0x404001, bytes=5, status='remaining'),      # false row
                   dict(entry=0x534D40, bytes=407, status='remaining'),    # handwritten range
                   dict(entry=0x781100, bytes=50, status='remaining')]     # CRT
        out = status.functions(treemap, {0x404001}, {0x402000: 90.0})
        self.assertEqual((out['total'], out['done'], out['open'], out['scored']), (3, 1, 2, 1))
        self.assertAlmostEqual(out['fuzzy_bytes'], 100.0 * (100 + 90) / 300)
        self.assertAlmostEqual(out['fuzzy_functions'], (100 + 90 + 0) / 3)


class StructureLinesTests(unittest.TestCase):
    RESULT = dict(
        classes=dict(defined=10, multiply_defined=2, extra_definitions=3, top=[]),
        switches=dict(count=4, files=5, guard_tests=0, by_switch={}),
        files_outside=dict(unit_files=6, outside=7, one_function=5, one_function_folders=1,
                           one_function_top_folders=1, several_functions=1, no_row=1, top_folders=[]),
        member_counterparts=dict(rows=8, bytes=900, free=5, stand_in=3, by_reference={},
                                 references={'mischa85': True, 'tibsun': False}, list=[]),
        address_suffixed=dict(identifiers=11, occurrences=1200, files=13, eight_digit=5, six_digit=6),
        ref_lines=dict(lines=0, files=0),
        externs=dict(lines=14, names=15, files=16, declared_in_a_header=1, in_several_cpp=2))

    def test_structure_rows_follow_the_drafts_row(self):
        catalog = dict(regions=[region(0x401000, 100, 4)])
        lines = status.render(catalog, TEXT, [], structure=self.RESULT).splitlines()
        rows = [l for l in lines if l.startswith('| Structure:')]
        self.assertEqual(len(rows), 7)
        self.assertIn('| 2 of 10 names (3 extra definitions) |', rows[0])
        self.assertIn('| 7 (5 one-function) beside 6 unit files |', rows[1])
        self.assertIn('8 rows, 900 bytes (free 5, stand-in 3); references absent: tibsun |', rows[2])
        self.assertIn('| 11 distinct, 1,200 occurrences in 13 files |', rows[3])
        self.assertIn('| 0 in 0 files |', rows[5])
        drafts = [i for i, l in enumerate(lines) if l.startswith('| Non-exact drafts')][0]
        self.assertEqual(lines.index(rows[0]), drafts + 1)

    def test_no_structure_rows_without_a_census(self):
        catalog = dict(regions=[region(0x401000, 100, 4)])
        self.assertNotIn('| Structure:', status.render(catalog, TEXT, []))


class RebuildCleanLineTests(unittest.TestCase):
    """The rebuild's 'exact with no judgment call' row beside its headline (user-approved process change,
    2026-11-22, lane O37), read from the last row of rebuild/manifest/progress.csv."""
    BASE = dict(time_utc='2026-11-22T20:00Z', units='2', functions_exact='10', bytes_exact='1000', a_functions='8',
                a_bytes='800', b_functions='1', b_bytes='100', c_functions='1', c_bytes='100', workers_functions='0',
                workers_bytes='0', source_share_of_text='5.000%', reproduced_text='6.000%', duplicates='0',
                externs_landed='0', externs_all='0', address_suffixed='0', parked_functions='3', parked_bytes='300',
                parked_large_functions='0', parked_large_bytes='0', judgment_rows='2', judgment_bytes='200',
                count_sensitive_rows='1', count_sensitive_bytes='64', function_level_functions='12',
                function_level_source_share_of_text='5.500%', function_level_reproduced_text='6.500%',
                tree='rebuild-trial')
    CLEAN = dict(clean_functions='8', clean_source_share_of_text='4.000%', clean_function_level_functions='9',
                 clean_function_level_source_share_of_text='4.250%', judgment_any_rows='3', judgment_any_bytes='1234',
                 header_dependent_rows='1', header_dependent_bytes='34')

    def lines(self, row):
        import csv, tempfile
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / 'rebuild/manifest/progress.csv'
            path.parent.mkdir(parents=True)
            with path.open('w', newline='') as f:
                w = csv.DictWriter(f, fieldnames=list(row)); w.writeheader(); w.writerow(row)
            return status.rebuild_lines(1000, 100, 50, 5, repository=d)

    def test_clean_row_follows_the_source_headline(self):
        lines = self.lines(dict(self.BASE, **self.CLEAN))
        headline = [i for i, l in enumerate(lines) if l.startswith('| C/C++ built from source |')][0]
        self.assertEqual(lines[headline + 1],
                         '| C/C++ built from source, exact with no judgment call | | **4.250% function-level** '
                         '(4.000% whole-unit) of .text; left out: judgment calls 3 rows / 1,234 B (of which '
                         'header-form dependents 1 / 34 B), count-sensitive 1 rows / 64 B |')

    def test_rows_before_the_clean_columns_render_without_it(self):
        self.assertFalse([l for l in self.lines(dict(self.BASE)) if 'no judgment call' in l])
