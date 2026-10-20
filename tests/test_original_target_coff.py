"""Synthetic object-format rejection tests; fixtures contain no game payload."""
import pathlib
import struct
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1] / 'tools' / 'original_target'))
from coff import Coff


def object_fixture(payload=b'abcd', relocation=None):
    table_end = 60
    relocations = b'' if relocation is None else struct.pack('<IIH', *relocation)
    symbols_at = table_end + len(payload) + len(relocations)
    header = struct.pack('<HHIIIHH', 0x14c, 1, 0, symbols_at, 1, 0, 0)
    section = struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, len(payload), table_end,
                          table_end + len(payload) if relocations else 0, 0,
                          int(bool(relocations)), 0, 0x60100020)
    symbol = struct.pack('<8sIhHBB', b'_fixture', 0, 1, 0x20, 2, 0)
    return header + section + payload + relocations + symbol + struct.pack('<I', 4)


class CoffRejections(unittest.TestCase):
    def test_complete_symbol_extent(self):
        symbol, section, first, last = Coff(object_fixture()).function('_fixture')
        self.assertEqual((first, last, section['data']), (0, 4, b'abcd'))

    def test_all_truncated_prefixes_refuse(self):
        data = object_fixture()
        for end in range(len(data)):
            with self.subTest(end=end), self.assertRaises((ValueError, struct.error)):
                Coff(data[:end])

    def test_auxiliary_symbol_overflow_refuses(self):
        data = bytearray(object_fixture())
        data[-5] = 1
        with self.assertRaisesRegex(ValueError, 'auxiliary'):
            Coff(data)

    def test_relocation_outside_section_refuses(self):
        with self.assertRaisesRegex(ValueError, 'relocation'):
            Coff(object_fixture(relocation=(1, 0, 20)))

    def test_relocation_to_unknown_symbol_refuses(self):
        with self.assertRaisesRegex(ValueError, 'relocation'):
            Coff(object_fixture(relocation=(0, 1, 20)))

    def test_unbacked_code_refuses_without_allocating(self):
        data = bytearray(object_fixture())
        struct.pack_into('<I', data, 36, 0xffffffff)
        struct.pack_into('<I', data, 40, 0)
        with self.assertRaisesRegex(ValueError, 'no file backing'):
            Coff(data)

    def test_symbol_section_outside_table_refuses(self):
        data = bytearray(object_fixture())
        struct.pack_into('<h', data, 64 + 12, 2)
        with self.assertRaisesRegex(ValueError, 'symbol section'):
            Coff(data)


if __name__ == '__main__':
    unittest.main()
