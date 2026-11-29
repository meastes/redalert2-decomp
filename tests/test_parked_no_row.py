"""Tests for rebuild_census.no_row_entries (parked_no_row's rule): a procedure of the assembly ledger is never parked,
whether archive or revised, binary-derived (lane O136: Detect_MMX_Availability and Iso_Blit_Asm1 were counted parked
after lane O73 adopted them).

Run: python -m unittest discover -s tests"""
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools' / 'original_target'))
import rebuild_census as C     # noqa: E402


def bound(entry, body, symbol=''):
    return dict(entry=entry, status='bound', body_bytes=str(body), catalog_symbol=symbol)


class NoRowEntries(unittest.TestCase):
    def test_assembly_rows_are_not_parked(self):
        bounds = [bound('0077f0f0', 4), bound('0077f14d', 194), bound('0077f2d0', 271), bound('00500000', 40)]
        found = C.no_row_entries(set(), [], bounds, {'0077f0f0', '0077f14d', '0077f2d0'})
        self.assertEqual(found, {'00500000': (40, '')})

    def test_rows_and_non_exact(self):
        fmap = [dict(address='0x00600000', size='90', symbol='?f@@YAXXZ', flags='non_exact score 0.9'),
                dict(address='0x00600100', size='12', symbol='?g@@YAXXZ', flags='')]
        bounds = [bound('00600000', 120, 'other'), bound('00700000', 8)]
        found = C.no_row_entries({'00700000'}, fmap, bounds, set())
        self.assertEqual(found, {'00600000': (120, '?f@@YAXXZ')})

    def test_assembly_entries_reads_every_ledger_row(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / 'assembly.json'
            path.write_text(json.dumps(dict(regions=[dict(entry='0077f0f0'),
                                                     dict(entry='0077f14d', revised='binary-derived')])))
            self.assertEqual(C.assembly_entries(path), {'0077f0f0', '0077f14d'})
            self.assertEqual(C.assembly_entries(Path(d) / 'absent.json'), set())


if __name__ == '__main__':
    unittest.main()
