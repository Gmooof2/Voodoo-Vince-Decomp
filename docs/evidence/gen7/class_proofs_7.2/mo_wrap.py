"""7.2 T3.c3 scratch: run tools/match_one.py with gate.SYMTABS' pin table replaced by a scratch pin copy (the
tables match_one and byte_compare resolve reloc names through); nothing else changed.
CLI: mo_wrap.py <pin copy> <match_one args...>"""
import sys
from pathlib import Path

import common  # noqa: F401  (tools on sys.path)
import gate
import match_one

gate.SYMTABS = [gate.SYMTABS[0], Path(sys.argv[1]).resolve()]
print(f"mo_wrap: SYMTABS = symbols.txt + {Path(sys.argv[1]).name}")
sys.exit(match_one.main(sys.argv[2:]))
