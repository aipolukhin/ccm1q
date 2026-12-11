"""Verify that a missing registered inverse fails the audit's CLI."""

from pathlib import Path
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[2]
MISSING = ROOT / 'src/ccm1q/driver/options/00418554_read_options_file.inv.c'
SCRIPT = Path(__file__).with_name('check_pairs.py').resolve()

# Hide just one source from inventory discovery in a separate process.
result = subprocess.run(
    [sys.executable, '-c', '''
from pathlib import Path
import runpy
import sys
from unittest.mock import patch

script = Path(sys.argv[1])
missing = Path(sys.argv[2])
discover = Path.rglob

def without_inverse(directory, pattern):
    return (path for path in discover(directory, pattern) if path != missing)

sys.path.insert(0, str(script.parent))
sys.argv = [str(script), '--strict']
with patch.object(Path, 'rglob', without_inverse):
    runpy.run_path(str(script), run_name='__main__')
''', SCRIPT, MISSING],
    capture_output=True, text=True, timeout=30,
)
if result.returncode != 1 or f'missing source: {MISSING.relative_to(ROOT)}' not in result.stdout:
    raise SystemExit(f'Missing-inverse self-test failed ({result.returncode})\n{result.stdout}{result.stderr}')
print('Pair audit self-test passed')
