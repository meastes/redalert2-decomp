# SPDX-License-Identifier: GPL-3.0-or-later
import copy,unittest
import compare_process_preparation_scatter as d
class ProcessPreparationEvidence(unittest.TestCase):
 def test_sources_and_scenarios(self):
  for path in d.SOURCES:self.assertTrue((d.ROOT/path).is_file(),path)
  cases=list(d.scenarios());self.assertGreaterEqual(len(cases),30)
  for _,cmd in cases:self.assertEqual(len(d.parse(cmd)['supplied_route']),24)
 def test_new_domain_does_not_widen_legacy_protocol(self):
  cmd=next(d.scenarios())[1]
  with self.assertRaises(ValueError):d.parent.parse(cmd)
  for changed in (cmd+' trailing',cmd.replace('R 256','R 2147483648',1),cmd.replace('R 256 -31 2','R 256 -31 9',1)):
   with self.assertRaises(ValueError):d.parse(changed)
 def test_scope_is_explicit(self):
  self.assertTrue(d.FLAGS['supplied_route_finder']);self.assertFalse(d.FLAGS['complete_Process1_verified']);self.assertFalse(d.FLAGS['production_runtime_enabled'])
 def test_binary_guard(self):
  with self.assertRaises(ValueError):d.verify(b'wrong executable')
if __name__=='__main__':unittest.main()
