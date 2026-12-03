"""link_objects_only.parse: VC6 LINK diagnostics counted per decorated symbol."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/original_target'))
import link_objects_only as L  # noqa: E402

LOG = '''\
house.obj : error LNK2001: unresolved external symbol "bool AllowDisableableSupers" (?AllowDisableableSupers@@3_NA)
wonline.obj : error LNK2001: unresolved external symbol "bool AllowDisableableSupers" (?AllowDisableableSupers@@3_NA)
getcpu.obj : error LNK2019: unresolved external symbol _CPUModel referenced in function _Get_CPU_Type
mpsiegeteam.obj : error LNK2005: "class Coord const COORD_NONE" (?COORD_NONE@@3VCoord@@B) already defined in keyboard.obj
winstub.obj : error LNK2005: "class Coord const COORD_NONE" (?COORD_NONE@@3VCoord@@B) already defined in keyboard.obj
objects-only.exe : fatal error LNK1120: 2 unresolved externals
'''


class Parse(unittest.TestCase):
    def test_counts(self):
        unresolved, duplicates = L.parse(LOG)
        self.assertEqual(sorted(unresolved), ['?AllowDisableableSupers@@3_NA', '_CPUModel'])
        self.assertEqual(sorted(unresolved['?AllowDisableableSupers@@3_NA']), ['house.obj', 'wonline.obj'])
        self.assertEqual(sorted(duplicates['?COORD_NONE@@3VCoord@@B']), ['keyboard.obj', 'mpsiegeteam.obj', 'winstub.obj'])


if __name__ == '__main__':
    unittest.main()
