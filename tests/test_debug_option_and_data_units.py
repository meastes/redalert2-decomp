"""/Z7 per unit and data-only units (lane O281): the option rule and the data-only catalog entry checks."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/original_target'))
from canonical import DATA_UNIT_FIELDS, recorded_options, validate_data_units  # noqa: E402


class DebugOption(unittest.TestCase):
    def test_z7_follows_a_recorded_set_only(self):
        self.assertTrue(recorded_options(['/O2', '/Ob2', '/G5', '/Gy', '/Gr', '/GR']))
        self.assertTrue(recorded_options(['/O2', '/Ob2', '/G5', '/Gy', '/Gr', '/GR', '/Z7']))
        self.assertFalse(recorded_options(['/O2', '/Ob2', '/G5', '/Gy', '/Z7', '/GR']))
        self.assertFalse(recorded_options(['/O2', '/Ob2', '/G5', '/Gy', '/Gr', '/GR', '/Zi']))
        self.assertFalse(recorded_options(['/Z7']))


class DataUnits(unittest.TestCase):
    def unit(self, **changes):
        unit = dict(unit='_source', source='src/_source.cpp', source_sha256='0' * 64,
                    options=['/O2', '/Ob2', '/G5', '/Gy', '/Gr', '/GR'], evidence='TibSun code/_source.cpp',
                    references={'?SourceName@@3QBQBDB': 0x79AB50})
        unit.update(changes)
        self.assertEqual(set(unit), DATA_UNIT_FIELDS)
        return unit

    def refuses(self, unit, paths=None):
        with self.assertRaises(ValueError):
            validate_data_units(Path('/nonexistent'), dict(data_units=[unit]), {}, dict(paths or {}), {})

    def test_refusals_before_reading_the_source(self):
        self.refuses(self.unit(options=['/O2', '/Z7']))
        self.refuses(self.unit(evidence=''))
        self.refuses(self.unit(references={'x': '0079ab50'}))
        self.refuses(self.unit(), paths={'src/_source.cpp': 'rebuild-conquer'})
        unit = self.unit()
        del unit['evidence']
        self.refuses(unit)


if __name__ == '__main__':
    unittest.main()
