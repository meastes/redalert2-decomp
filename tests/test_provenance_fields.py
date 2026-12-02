"""canonical.validate_provenance (lane O275): the strict audit refuses a provenance.csv row whose field count
differs from the header. Synthetic files plus the tracked manifest; no compiler."""
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools/original_target'))
import canonical

HEADER = 'unit,entry,symbol,body_bytes,class,text_source,first_try,minutes,note,judgment\n'


class ProvenanceFieldsTest(unittest.TestCase):
    def check(self, body):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'manifests/provenance.csv'
            path.parent.mkdir()
            path.write_text(HEADER + body, encoding='utf-8')
            canonical.validate_provenance(tmp)

    def test_quoted_commas_and_quotes_pass(self):
        self.check('u,00401000,?f@@YIXXZ,10,a,src,yes,,"note, with a comma",""\n'
                   'u,00401010,?g@@YIXXZ,10,a,src,edit,5,"said ""yes, land it"" here","[spelling] x, y"\n')

    def test_unquoted_comma_refused(self):
        with self.assertRaisesRegex(ValueError, 'field count differs.*line 2: 11 fields'):
            self.check('u,00401000,?f@@YIXXZ,10,a,src,yes,,note, with a comma,\n')

    def test_unescaped_quote_refused(self):
        # A quote inside a quoted field that is not doubled ends the field early: the rest splits at its commas.
        with self.assertRaisesRegex(ValueError, 'field count differs'):
            self.check('u,00401000,?f@@YIXXZ,10,a,src,yes,,n,"[k] said "land it" then (a, b), c"\n')

    def test_short_row_refused(self):
        with self.assertRaisesRegex(ValueError, 'line 2: 9 fields'):
            self.check('u,00401000,?f@@YIXXZ,10,a,src,yes,,note\n')

    def test_missing_file_passes(self):
        with tempfile.TemporaryDirectory() as tmp:
            canonical.validate_provenance(tmp)

    def test_tracked_manifest(self):
        canonical.validate_provenance(ROOT)


if __name__ == '__main__':
    unittest.main()
