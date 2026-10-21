#!/usr/bin/env python3
"""Turn a frozen Ghidra export into a compilable scratch candidate.

The seed is a starting point for iteration with diff_candidate.py, never
recovered source: Ghidra types, conventions, noreturn guesses and control flow
are hypotheses. The tool adds VC6-compatible Ghidra type names, declares each
FUN_/DAT_ reference with an address-bearing name (so diff_candidate.py binds it
automatically), turns __thiscall owners and callees into member functions with
the correct ECX ABI, and notes callees that already have accepted canonical
source.
"""
import argparse
import json
from pathlib import Path
import re
import sys

REPOSITORY = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

PRELUDE = r'''// ---- Ghidra type names (seed scaffolding; replace with real types) ----
typedef unsigned char undefined, undefined1, byte, uchar;
typedef signed char sbyte;
typedef unsigned short undefined2, ushort, word, wchar16;
typedef unsigned int undefined3, undefined4, uint, uint3, dword, ulong;
typedef int int3;
typedef unsigned __int64 undefined8, ulonglong, qword;
typedef __int64 longlong;
typedef long double float10;
typedef int code(...);
typedef unsigned int UINT, DWORD, WPARAM, LPARAM, LRESULT;
typedef int BOOL;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef void *HWND, *HANDLE, *HINSTANCE, *HMODULE, *LPVOID, *HDC, *HKEY;
typedef char *LPSTR;
typedef const char *LPCSTR;
#define CONCAT11(a, b) ((ushort)(((uint)(uchar)(a) << 8) | (uchar)(b)))
#define CONCAT22(a, b) (((uint)(ushort)(a) << 16) | (ushort)(b))
#define CONCAT31(a, b) (((uint)(a) << 8) | (uchar)(b))
#define CONCAT13(a, b) (((uint)(uchar)(a) << 24) | ((uint)(b) & 0xffffff))
#define CONCAT44(a, b) (((ulonglong)(uint)(a) << 32) | (uint)(b))
#define SUB41(x, n) ((uchar)((uint)(x) >> (8 * (n))))
#define SUB42(x, n) ((ushort)((uint)(x) >> (8 * (n))))
#define SUB84(x, n) ((uint)((ulonglong)(x) >> (8 * (n))))
#define CARRY4(a, b) ((uint)(a) + (uint)(b) < (uint)(a))
#define ZEXT14(x) ((uint)(uchar)(x))
#define ZEXT24(x) ((uint)(ushort)(x))
#define SEXT14(x) ((int)(signed char)(x))
#define SEXT24(x) ((int)(short)(x))
// ----------------------------------------------------------------------
'''
HEADER = re.compile(r'^\s*(?P<ret>[\w\s\*]+?)\s*(?P<conv>__thiscall|__fastcall|__stdcall|__cdecl)?\s*'
                    r'(?P<name>FUN_[0-9a-f]{8}|\w+)\s*\((?P<params>[^)]*)\)\s*$', re.M)
CALLEE = re.compile(r'\b(FUN_[0-9a-f]{8})\b')
DATA = re.compile(r'\b(_?(?:DAT|PTR)_[0-9a-f]{8})\b')
STRING = re.compile(r'\b([su]_\w*_[0-9a-f]{8})\b')
LOCAL = re.compile(r'^\s+([\w ]+?\s*\**)\s*(\w+)(\s*\[\w+\])?;\s*$', re.M)
ASSIGN = re.compile(r'^(\s*)(\w+) = (.+);\s*$', re.M)
PARTIAL = re.compile(r'\b(\w+)\._(\d+)_(\d+)_')
PARTIAL_TYPES = {'1': 'uchar', '2': 'ushort', '4': 'uint'}


def split_params(text):
    text = text.strip()
    if not text or text == 'void':
        return []
    return [p.strip() for p in text.split(',')]


def parse_header(text):
    """Return (ret, conv, name, params, header span) for a Ghidra export."""
    for match in HEADER.finditer(text):
        if match.group('name').startswith('FUN_') or match.group('conv'):
            return (match.group('ret').strip(), match.group('conv') or '', match.group('name'),
                    split_params(match.group('params')), match.span())
    raise ValueError('No Ghidra function header found')


def param_parts(param):
    """'undefined4 *param_2' -> ('undefined4 *', 'param_2')."""
    match = re.match(r'^(.*?)(\w+)$', param.strip())
    if not match or param.strip() == '...':
        return param, ''
    return match.group(1).strip(), match.group(2)


def matching_paren(text, start):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == '(':
            depth += 1
        elif text[index] == ')':
            depth -= 1
            if depth == 0:
                return index
    raise ValueError('Unbalanced call at %d' % start)


def split_args(text):
    args, depth, current = [], 0, ''
    for char in text:
        if char == ',' and depth == 0:
            args.append(current); current = ''; continue
        depth += char in '([' ; depth -= char in ')]'
        current += char
    if current.strip():
        args.append(current)
    return [a.strip() for a in args]


def call_sites(body, name):
    """Yield (start, end, args, value_used) for each call of name."""
    for match in re.finditer(r'\b' + name + r'\s*\(', body):
        open_at = match.end() - 1; close_at = matching_paren(body, open_at)
        before = body[:match.start()].rstrip()
        used = bool(before) and before[-1] in '=(),!&|+-*<>?:' or before.endswith('return')
        yield match.start(), close_at + 1, split_args(body[open_at + 1:close_at]), used


def declare_callee(body, name, prototype):
    """Return (body, declarations) shaped by Ghidra's call sites.

    Caller-side arity often differs from the callee export (an implicit ECX
    owner, dropped stack arguments); each distinct arity becomes an overload,
    which keeps the address in every mangled name.
    """
    c_ret, c_conv, c_params = prototype
    sites = list(call_sites(body, name))
    # Ghidra callers treat 32-bit results as whatever they need; a uint return
    # keeps EAX semantics and converts with the caller's own casts.
    wide = re.search(r'float|double|longlong|undefined8|qword', c_ret)
    if c_ret.strip() != 'void' and not wide or any(site[3] for site in sites) and not wide:
        c_ret = 'undefined4'
    members = c_conv == '__thiscall'
    expected = c_params[1:] if members else c_params
    signatures, output, cursor = {}, '', 0
    for start, end, args, _ in sites:
        if start < cursor:
            continue
        if members:
            owner_known = len(args) == len(c_params)
            owner = args[0] if owner_known else '0 /* TODO: implicit ECX owner */'
            rest = args[1:] if owner_known else args
            call = '((Callee_%s*)(%s))->%s(%s)' % (name[4:], owner, name, ', '.join(rest))
        else:
            rest = args
        params = expected if len(rest) == len(expected) else ['int'] * len(rest)
        signatures[len(rest)] = params
        # C-style casts to the declared parameter types keep 32-bit values
        # unchanged while satisfying C++ pointer conversion rules.
        rest = ['(%s)(%s)' % (param_parts(p)[0] or p, a) for p, a in zip(params, rest)]
        if members:
            call = '((Callee_%s*)(%s))->%s(%s)' % (name[4:], owner, name, ', '.join(rest))
        else:
            call = '%s(%s)' % (name, ', '.join(rest))
        output += body[cursor:start] + call; cursor = end
    body = output + body[cursor:]
    if members:
        methods = ' '.join('%s %s(%s);' % (c_ret, name, ', '.join(p)) for p in signatures.values())
        return body, ['struct Callee_%s { %s };' % (name[4:], methods)]
    return body, ['extern %s %s %s(%s);' % (c_ret, c_conv, name, ', '.join(p) or 'void')
                  for p in signatures.values()]


def cast_assignments(body, params):
    """Make Ghidra's C-style implicit pointer/integer assignments explicit.

    `local = rhs;` becomes `local = (T)(rhs);` for declared locals/params. The
    conversion is the one C would apply implicitly, so 32-bit values and
    arithmetic conversions are unchanged; C++ merely requires it spelled out.
    """
    types = {}
    for param in params:
        kind, name = param_parts(param)
        if name: types[name] = kind
    for kind, name, array in LOCAL.findall(body):
        if not array and kind.strip() not in ('return', 'goto'):
            types[name] = kind.strip()
    def repl(match):
        indent, name, rhs = match.groups()
        kind = types.get(name)
        if not kind or rhs.startswith('(' + kind + ')'):
            return match.group(0)
        return '%s%s = (%s)(%s);' % (indent, name, kind, rhs)
    return ASSIGN.sub(repl, body)


KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do'}


def named_calls(body, inventory):
    """Non-FUN_ callees Ghidra named (operator_new, _strcmp...) -> address."""
    names = {}
    for directory in inventory.passes:
        for entry, row in inventory.rows(directory).items():
            if not row['name'].startswith('FUN_') and re.match(r'^[A-Za-z_]\w*$', row['name']):
                names.setdefault(row['name'], entry)
    return {n: names[n] for n in set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', body))
            if n in names and n not in KEYWORDS}


def accepted_sources(catalog):
    return {r['entry']: r['source'] for r in catalog.get('regions', [])}


def seed(entry, inventory, accepted):
    text = inventory.decompiled(entry)
    if text is None:
        raise ValueError('No Ghidra export for %08x' % entry)
    ret, conv, name, params, (start, end) = parse_header(text)
    body = text[end:].strip()
    body = PARTIAL.sub(lambda m: '(*(%s*)((char*)&%s + %s))' % (PARTIAL_TYPES.get(m.group(3), 'uint'),
                                                               m.group(1), m.group(2)), body)
    declarations, notes = [], []
    for callee in sorted(set(CALLEE.findall(body)) - {name}):
        address = int(callee[4:], 16)
        if address in accepted:
            notes.append('// %s has accepted canonical source: %s' % (callee, accepted[address]))
        callee_text = inventory.decompiled(address)
        try:
            c_ret, c_conv, _, c_params, _ = parse_header(callee_text or '')
        except ValueError:
            declarations.append('extern void %s(...);  // no Ghidra prototype' % callee); continue
        body, lines = declare_callee(body, callee, (c_ret, c_conv, c_params))
        declarations.extend(lines)
    for library, address in sorted(named_calls(body, inventory).items()):
        declarations.append('extern "C" undefined4 __cdecl %s(...);  // @ref _%s=%08x' % (library, library, address))
    for symbol in sorted(set(DATA.findall(body))):
        declarations.append('extern "C" %s %s;' % ('void*' if 'PTR_' in symbol else 'undefined4', symbol))
    for symbol in sorted(set(STRING.findall(body))):
        declarations.append('extern "C" %s %s[];' % ('wchar16' if symbol.startswith('u_') else 'char', symbol))
    body = cast_assignments(body, params)
    if conv == '__thiscall' and params:
        this_type, this_name = param_parts(params[0])
        owner = 'Owner_%08x' % entry
        local = '' if this_name == 'this' else '    %s %s = (%s)this;\n' % (this_type, this_name, this_type)
        definition = ('struct %s { %s %s(%s); };\n\n%s %s::%s(%s)\n{\n%s%s' % (
            owner, ret, name, ', '.join(params[1:]), ret, owner, name, ', '.join(params[1:]),
            local, body.lstrip('{').lstrip('\n')))
    else:
        definition = '%s %s %s(%s)\n%s' % (ret, conv, name, ', '.join(params) or 'void', body)
    # A private namespace per seed lets accepted seeds share one compiler
    # translation unit without clashing declarations or cross-seed inlining;
    # every mangled name still carries the FUN_ address.
    return '\n'.join(['// Ghidra seed for 0x%08x. Scratch candidate only: not recovered source.' % entry,
                      '// Iterate with tools/original_target/diff_candidate.py, then rename, type',
                      '// and promote through the normal acceptance path.',
                      'namespace seed_%08x {' % entry,
                      PRELUDE, *notes, *declarations, '', definition.rstrip(), '', '}  // namespace', ''])


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('entries', nargs='+', help='original entry addresses (hex)')
    parser.add_argument('--output', type=Path, default=REPOSITORY / 'build/candidates')
    parser.add_argument('--force', action='store_true', help='overwrite an existing scratch seed')
    args = parser.parse_args()
    from inventory import Inventory
    inventory = Inventory()
    accepted = accepted_sources(json.loads((REPOSITORY / 'manifests/original_target.json').read_bytes()))
    for item in args.entries:
        entry = int(item, 16)
        if entry in accepted:
            print('%08x already accepted: %s' % (entry, accepted[entry])); continue
        path = args.output / ('%08x' % entry) / 'candidate.cpp'
        if path.exists() and not args.force:
            print('%08x exists: %s (use --force)' % (entry, path)); continue
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(seed(entry, inventory, accepted))
        print(path)


if __name__ == '__main__':
    main()
