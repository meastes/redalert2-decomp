"""Unit tests of the acceptance path's pure parts (lane O277, 2026-12-02): rebuild.compare (the row comparison
`rebuild.py check` runs), rebuild.include_closure, rebuild_catalog's row flags and external-omitted check, the
structure gate (rebuild_census), the shared helpers (common.py) and a few checks kept from retired tool tests
(verify_manifest.prefix_bound_values, status.manifest_local_paths, catalog_io's config and LF writer).
No compiler and no target bytes: every object, image and budget is synthetic.

Run: python -m unittest discover -s tests"""
import json
import pathlib
import random
import struct
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1] / 'tools' / 'original_target'))
import common              # noqa: E402
import rebuild as R        # noqa: E402
import rebuild_catalog     # noqa: E402
import rebuild_census      # noqa: E402

ENTRY = 0x401000
CALLEE = 0x402000
# push ebp; call rel32 (relocated); pop ebp; ret
BODY = b'\x55\xe8\x00\x00\x00\x00\x5d\xc3'


def original_call(target=CALLEE):
    return BODY[:2] + struct.pack('<i', target - (ENTRY + 6)) + BODY[6:]


class FakeCoff:
    """One function `_f` in section 1 with one REL32 relocation (kind 20) at offset 2 to symbol 1."""

    def __init__(self, data=BODY, relocs=((2, 1, 20),), callee=dict(name='_g', section=0, storage=2, value=0)):
        self.section = dict(data=data, relocs=list(relocs))
        self.symbols = {0: dict(name='_f', section=1, storage=2, value=0), 1: callee}

    def function(self, name):
        assert name == '_f'
        return self.symbols[0], self.section, 0, len(self.section['data'])


class FakeAudit:
    def __init__(self, image):
        self.image = image

    def original(self, va, size):
        return self.image[va - ENTRY:va - ENTRY + size]


class CompareTests(unittest.TestCase):
    def compare(self, image, coff=None, resolve=None, padding=0):
        resolve = resolve or (lambda name: (CALLEE, 'unit') if name == '_g' else (None, 'unbound'))
        return R.compare(FakeAudit(image), coff or FakeCoff(), '_f', ENTRY, len(BODY), padding, resolve)

    def test_resolved_call_is_exact(self):
        status, differing, size, bindings, problems = self.compare(original_call())
        self.assertEqual((status, differing, size, problems), ('exact', 0, len(BODY), []))
        self.assertEqual(bindings[0]['symbol'], '_g')
        self.assertEqual(bindings[0]['resolved'], (CALLEE - (ENTRY + 6)) & 0xffffffff)

    def test_call_to_another_address_differs(self):
        status, differing, *_ = self.compare(original_call(CALLEE + 0x10))
        self.assertEqual(status, 'differs')
        self.assertGreater(differing, 0)

    def test_unbound_name_is_a_problem_and_its_implied_address_is_inferred(self):
        status, _, _, _, problems = self.compare(original_call(), resolve=lambda name: (None, 'unbound'))
        self.assertEqual((status, problems), ('differs', ['_g (unbound)']))
        self.assertEqual(R.compare.inferred, [('_g', CALLEE)])

    def test_padding_must_be_nops_in_the_image(self):
        nop = original_call() + b'\x90\x90'
        self.assertEqual(self.compare(nop, padding=2)[0], 'exact')
        self.assertEqual(self.compare(original_call() + b'\xcc\xcc', padding=2)[0], 'differs')

    def test_object_carrying_the_padding_compares_only_the_body(self):
        coff = FakeCoff(data=BODY + b'\x90\x90')
        status, _, size, _, _ = self.compare(original_call() + b'\x90\x90', coff=coff, padding=2)
        self.assertEqual((status, size), ('exact', len(BODY)))

    def test_local_label_binds_inside_the_function(self):
        # mov eax, offset $L (dir32, kind 6) to a section-local label at offset 6 of the same function.
        data = b'\xb8\x00\x00\x00\x00\x90\xc3'
        coff = FakeCoff(data=data, relocs=((1, 1, 6),), callee=dict(name='$L1', section=1, storage=6, value=6))
        coff.symbols[0]['section'] = 1
        image = b'\xb8' + struct.pack('<I', ENTRY + 6) + b'\x90\xc3'
        status, _, _, bindings, problems = R.compare(FakeAudit(image), coff, '_f', ENTRY, len(data), 0,
                                                     lambda name: (None, 'unbound'))
        self.assertEqual((status, problems, bindings[0]['symbol']), ('exact', [], '$local'))


class IncludeClosureTests(unittest.TestCase):
    def test_closure_follows_quoted_includes_and_marks_missing_ones(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            (root / 'sub').mkdir()
            (root / 'a.h').write_text('#include "sub/b.h"\n#include <windows.h>\n')
            (root / 'sub/b.h').write_text('#include "c.h"\n#include "missing.h"\n')
            (root / 'sub/c.h').write_text('// leaf\n')
            seen = R.include_closure('#include "a.h"\n', [root])
            self.assertEqual(seen['a.h'], root / 'a.h')
            self.assertEqual(seen['sub/b.h'], root / 'sub/b.h')
            self.assertEqual(seen['sub/c.h'], root / 'sub/c.h')      # beside the including header first
            self.assertIsNone(seen['missing.h'])
            self.assertNotIn('windows.h', seen)


class CatalogFlagTests(unittest.TestCase):
    def test_binary_derived_flag_needs_the_allowlisted_symbol(self):
        allow = {'00487080': dict(symbol='?F@@YAXXZ', citations=('image 0x487080',))}
        rows = [dict(entry='00487080', symbol='?F@@YAXXZ'), dict(entry='00487080', symbol='?G@@YAXXZ'),
                dict(entry='00487080', symbol='?F@@YAXXZ', inline_asm='evidenced'), dict(entry='00401000', symbol='x')]
        with mock.patch('canonical.BINARY_DERIVED_ASM', allow):
            rebuild_catalog.binary_derived_flags(rows)
        self.assertEqual(rows[0]['inline_asm'], 'binary-derived')
        self.assertEqual(rows[0]['inline_asm_citation'], ['image 0x487080'])
        self.assertNotIn('inline_asm', rows[1])
        self.assertEqual(rows[2]['inline_asm'], 'evidenced')            # an existing flag is kept
        self.assertNotIn('inline_asm', rows[3])

    def external_coff(self, data, selection=1):
        aux = bytearray(18)
        aux[14] = selection
        return SimpleNamespace(
            _functions=[dict(name='?Ext@@YAXXZ', section=1), dict(name='?Row@@YAXXZ', section=2),
                        dict(name='??_GThing@@UAEPAXI@Z', section=3)],
            symbols={0: dict(section=1, storage=3, type=0, auxiliary=bytes(aux)),
                     1: dict(section=2, storage=3, type=0, auxiliary=bytes(aux)),
                     2: dict(section=3, storage=3, type=0, auxiliary=bytes(aux))},
            sections=[dict(data=data, relocs=[]), dict(data=b'\xc3', relocs=[]), dict(data=b'\xc3', relocs=[])])

    def omitted(self, coff, image):
        audit = SimpleNamespace(original=lambda va, size: image[:size])
        with mock.patch.object(rebuild_catalog, '_audit', lambda: audit):
            return rebuild_catalog.external_omitted(coff, {'?Row@@YAXXZ'}, lambda name: (ENTRY, 'main'))

    def test_differing_external_comdat_is_reported(self):
        self.assertEqual(self.omitted(self.external_coff(b'\x33\xc0\xc3'), b'\x90\x90\xc3'), ['?Ext@@YAXXZ'])

    def test_external_equal_to_the_image_or_select_any_is_not(self):
        self.assertEqual(self.omitted(self.external_coff(b'\x33\xc0\xc3'), b'\x33\xc0\xc3'), [])
        self.assertEqual(self.omitted(self.external_coff(b'\x33\xc0\xc3', selection=2), b'\x90\x90\xc3'), [])


class StructureGateTests(unittest.TestCase):
    def test_qualified_definitions_name_their_scopes(self):
        code = ('namespace N { struct A { int x; }; }\n'
                'class B { struct Inner { int y; }; };\n'
                'void F() { struct Local { int z; }; }\n'
                'enum class E { one };\n')
        self.assertEqual(rebuild_census.qualified_definitions(code), ['N::A', 'B', 'B::Inner', 'F()::Local'])
        # A class template's definition is not counted (its `class T>` parameter hides the match): a known gap.
        self.assertEqual(rebuild_census.qualified_definitions('template<class T> struct V { T t; };\n'), [])

    def test_structure_measures_count_duplicates_across_files(self):
        texts = {'include/a.h': 'struct Dup { int x; };\n', 'src/b.cpp': 'struct Dup { int y; };\nint g_0x401000;\n',
                 'src/c.cpp': 'struct Only { int z; };\n', 'docs/x.md': 'struct Dup { };'}
        result = dict(files_outside=dict(outside=1), member_counterparts=dict(rows=2), ref_lines=dict(lines=3),
                      externs=dict(lines=4), address_suffixed=dict(identifiers=5))
        m = rebuild_census.structure_measures(sorted(texts), texts.get, result)
        self.assertEqual((m['duplicates'], m['outside'], m['free_vs_member'], m['tool_data'], m['externs'],
                          m['address_suffixed']), (1, 1, 2, 3, 4, 5))
        self.assertEqual(m['duplicate_list'], {'Dup': ['include/a.h', 'src/b.cpp']})

    def test_placeholder_measures_count_chatter_and_placeholders(self):
        texts = {'src/u.cpp': '// see tools/rebuild.py\nint Unknown_1;\n#ifdef RA2_NON_MATCHING\n#endif\n'
                              'extern "C" int f;\n#pragma auto_inline(off)\n',
                 'include/h.h': 'int field_10; void FUN_00401000(); int vt_entry_4;\n'}
        m = rebuild_census.placeholder_measures(sorted(texts), texts.get)
        self.assertEqual((m['process_chatter'], m['unknown_names'], m['draft_guards'], m['extern_c_in_sources'],
                          m['inherited_auto_inline_off'], m['field_names_headers'], m['fun_names_headers'],
                          m['vt_entry_names']), (1, 1, 1, 1, 1, 1, 1, 1))

    def budget(self, values):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        path = pathlib.Path(folder.name) / 'structure_budget.json'
        path.write_text(json.dumps(values))
        return mock.patch.object(rebuild_census, 'BUDGET', path)

    def test_gate_reports_only_measures_over_budget(self):
        keys = ('duplicates', 'outside', 'free_vs_member', 'tool_data', 'address_suffixed_headers',
                'address_suffixed', 'unformatted_new_lines') + rebuild_census.PLACEHOLDER_KEYS
        measures = dict.fromkeys(keys, 0)
        measures.update(duplicates=2, externs=99)                 # externs are budgeted per unit, not here
        with self.budget(dict(duplicates=2)):
            self.assertEqual(rebuild_census.gate(measures), [])
        measures['duplicates'] = 3
        with self.budget(dict(duplicates=2)):
            self.assertEqual(rebuild_census.gate(measures), ['duplicates 3 over budget 2'])

    def test_unit_faults_hold_each_unit_to_its_own_budget(self):
        text = 'extern int g_a;\nextern int g_b;\nint g_b;\nvoid Fn_0x401000();\n'
        with self.budget(dict(externs_by_unit=dict(u=1), address_suffixed_by_unit=dict(u=1))):
            self.assertEqual(rebuild_census.unit_faults('u', text), [])
        with self.budget({}):
            self.assertEqual(rebuild_census.unit_faults('u', text),
                             ['1 stray externs (budget 0)', '1 address-suffixed names (budget 0)'])


class CommonTests(unittest.TestCase):
    def test_sha_and_file_sha_agree(self):
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / 'x'
            path.write_bytes(b'abc')
            self.assertEqual(common.sha256_file(path), common.sha(b'abc'))
        self.assertEqual(common.sha(b''), 'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855')

    def test_address_named(self):
        for named in ('src/Foo_00401000.cpp', 'a/bar_0x401000_2.cpp', '00401000.cpp'):
            self.assertTrue(common.address_named(named), named)
        for plain in ('src/foo.cpp', 'src/abcdef.cpp', 'src/Foo_12345.cpp', 'src/00401000x.cpp'):
            self.assertFalse(common.address_named(plain), plain)

    def test_capstone_x86(self):
        decoder = common.capstone_x86(detail=True)
        insn = next(decoder.disasm(b'\x33\xc0', 0x401000))
        self.assertEqual((insn.mnemonic, insn.op_str), ('xor', 'eax, eax'))
        self.assertTrue(decoder.detail)
        self.assertFalse(common.capstone_x86().detail)


class KeptChecksTests(unittest.TestCase):
    """Checks of live tools that lived in the retired tools' tests (apply_rename, refile_unit)."""

    def test_prefix_lookup_equals_the_full_table_scan(self):
        from verify_manifest import prefix_bound_values
        generator = random.Random(7)
        alphabet = '?@AB_'
        for _ in range(2000):
            table = {''.join(generator.choice(alphabet) for _ in range(generator.randint(0, 6))): generator.randint(0, 3)
                     for _ in range(generator.randint(0, 12))}
            name = ''.join(generator.choice(alphabet) for _ in range(generator.randint(0, 8)))
            scan = {v for n, v in table.items() if name == n or (n.startswith('?') and name.startswith(n))}
            self.assertEqual(prefix_bound_values(table, name), scan)

    def test_a_local_path_in_a_manifest_is_found(self):
        import status
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            (root / 'manifests/modules').mkdir(parents=True)
            (root / 'manifests/clean.json').write_text(json.dumps(dict(cause='src/recovered/a.cpp; /O2 /Ob2; and/or')))
            (root / 'manifests/modules/home.json').write_text(json.dumps(dict(cause='in /Users/someone/repo/build/a.obj')))
            (root / 'manifests/modules/tree.json').write_text(json.dumps(dict(cause='x .claude/worktrees/agent-1/y')))
            (root / 'manifests/modules/win.json').write_text(json.dumps(dict(cause='Z:\\Users\\someone\\a.hpp(2)')))
            self.assertEqual([name for name, _ in status.manifest_local_paths(root)],
                             ['manifests/modules/home.json', 'manifests/modules/tree.json', 'manifests/modules/win.json'])

    def test_the_tracked_manifests_carry_no_absolute_local_path(self):
        import status
        self.assertEqual(status.manifest_local_paths(), [])

    def test_config_default_honours_RA2_CONFIG(self):
        import catalog_io
        root = pathlib.Path('/repo')
        self.assertEqual(catalog_io.config_path(root, {}), root / 'private/original-target.local.json')
        self.assertEqual(catalog_io.config_path(root, {'RA2_CONFIG': ''}), root / 'private/original-target.local.json')
        self.assertEqual(catalog_io.config_path(root, {'RA2_CONFIG': 'C:/ra2/private/original-target.win.json'}),
                         pathlib.Path('C:/ra2/private/original-target.win.json'))

    def test_generated_files_are_written_with_lf_on_every_platform(self):
        import catalog_io
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / 'm.cpp'
            catalog_io.write_text_lf(path, 'int a;\nint b;\n')
            self.assertEqual(path.read_bytes(), b'int a;\nint b;\n')
            with mock.patch('builtins.open', mock.mock_open()) as opened:
                catalog_io.write_text_lf(path, 'x\n')
            self.assertEqual(opened.call_args.kwargs.get('newline'), '\n')


if __name__ == '__main__':
    unittest.main()
