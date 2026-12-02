"""Small helpers the tools share (lane O277, 2026-12-02): one definition each instead of a copy per tool.

sha(data)              sha256 hex digest of bytes
sha256_file(path)      sha256 hex digest of a file's bytes
capstone_x86(detail)   a 32-bit x86 capstone decoder (capstone is imported on first use)
ADDRESS_TOKEN          a 6-8 digit hex address token in a name (`Foo_0x00401000`, `bar_401000_2`)
address_named(path)    whether a file's stem carries an address token
"""
import hashlib
import re
from pathlib import Path

ADDRESS_TOKEN = re.compile(r'(?:^|_)(?:0x)?(?=[0-9a-fA-F]*\d)[0-9a-fA-F]{6,8}(?=_|$)')


def sha(data):
    return hashlib.sha256(data).hexdigest()


def sha256_file(path):
    return sha(Path(path).read_bytes())


def capstone_x86(detail=False):
    import capstone
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = detail
    return decoder


def address_named(path):
    return bool(ADDRESS_TOKEN.search(Path(path).stem))
