# SPDX-License-Identifier: GPL-3.0-or-later
import copy,re,unittest
from compare_original import PATCHED_EXPECTED
from compare_owned_unit_admission import command,parse,validate,SOURCES
from presentation_evidence import ROOT
from verify_owned_unit_admission import verify
class OwnedAdmissionEvidenceGuards(unittest.TestCase):
 def fixture(self):
  current={'sources':'fingerprint'};proof={'evidence_mode':'fresh-original','identities':current}
  e={'executable_sha256':PATCHED_EXPECTED,'profile':'supplied-ra2-1006','commands':[command()],'expected':[['0']],'labels':['movement'],'evidence':proof}
  return e,{**proof,'expectations_sha256':'receipt'},copy.deepcopy(current)
 def test_prepared_map_required(self):
  e,r,c=self.fixture()
  with self.assertRaisesRegex(ValueError,'prepared map'):validate(e,r,'receipt',c)
 def test_retained_route_and_raw_crusher(self):
  _,(_,route,_,crusher)=parse(command(route=(2,-1,4,5),crusher=255))
  self.assertEqual(route[:4],[2,-1,4,5]);self.assertEqual(crusher,255)
 def test_bad_commands(self):
  for cmd in ('','A 0',command()+' trailing',command(crusher=256),command(route=(2,-1,8))):
   with self.assertRaises((ValueError,AssertionError)):parse(cmd)
 def test_profile_receipt_and_source_guards(self):
  e,r,c=self.fixture()
  with self.assertRaisesRegex(ValueError,'fingerprint'):validate(e,r,'wrong',c)
  e['profile']='wrong'
  with self.assertRaisesRegex(ValueError,'engine/profile'):validate(e,r,'receipt',c)
  e,r,c=self.fixture();c['sources']='changed'
  with self.assertRaisesRegex(ValueError,'identity'):validate(e,r,'receipt',c)
 def test_native_header_closure(self):
  pending=['src/assets/PreparedUnitAdmission.cpp','src/platform/TerrainUnitContext.cpp','tests/runtime_membership_vectors.cpp'];seen=set()
  while pending:
   path=pending.pop()
   if path in seen:continue
   seen.add(path);self.assertIn(path,SOURCES)
   for name in re.findall(r'^#include "([^"]+)"',(ROOT/path).read_text(),re.M):
    candidate=ROOT/path.rsplit('/',1)[0]/name
    pending.append(str(candidate.relative_to(ROOT)) if candidate.exists() else 'src/'+name)
 def test_exact_binary(self):
  with self.assertRaises(ValueError):verify(b'unsupported')
if __name__=='__main__':unittest.main()
