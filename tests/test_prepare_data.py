"""Preparation safety checks with synthetic input, no proprietary fixtures."""
import importlib.util
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
TOOL=Path(__file__).resolve().parents[1]/'tools/prepare_direction_data.py'
spec=importlib.util.spec_from_file_location('prepare_direction_data',TOOL)
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
class PreparationTests(unittest.TestCase):
    def test_unknown_executable_refused(self):
        with self.assertRaisesRegex(ValueError,'Unsupported executable hash'):
            module.extract(bytes(512))
    def test_source_tree_is_read_only(self):
        with tempfile.TemporaryDirectory() as folder:
            source=Path(folder)/'game.exe';original=b'MZ synthetic';source.write_bytes(original)
            output=Path(folder)/'cache'/'directions.bin'
            result=subprocess.run([sys.executable,str(TOOL),'--exe',str(source),'--output',str(output)],capture_output=True,text=True)
            self.assertNotEqual(result.returncode,0)
            self.assertIn('outside the source installation',result.stderr)
            self.assertFalse(output.exists())
            self.assertEqual(source.read_bytes(),original)
if __name__=='__main__':unittest.main()
