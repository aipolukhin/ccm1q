"""Run the repository's inverse tests with their public fixtures."""

import argparse
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[1]
TESTS = ROOT / 'src/ccm1q/tests/inverse'
RUNNER = ROOT / 'analysis/ccm1q-linux-sources-v1/inverse_test.py'
OPTIONS = TESTS / 'options-nolist.bin'
# None marks tests that supply their own compiler state.
CASES = {
    'test_assignment_literal': None,
    'test_clean_pointer_trace': ('synthetic-argument-member.i',),
    'test_codexp': ('2',),
    'test_edit': ('256',),
    'test_fold_stack': None,
    'test_inst': ('4',),
    'test_inverse_literals': (),
    'test_layer_frame': ('S',),
    'test_layer_inst': ('S',),
    'test_layer_peep': ('256',),
    'test_live_inst': ('synthetic-statement.i',),
    'test_peep_capture': ('synthetic-conditional.i', '{capture}'),
    'test_peep_lattice': ('S', '256'),
    'test_real_allocfreq_order': ('synthetic-allocfreq-order.i',),
    'test_real_asm': ('synthetic-asm-jmp-absolute.i',),
    'test_real_block_copy': ('synthetic-block-copy.i',),
    'test_real_block_entry': ('synthetic-block-entry.i',),
    'test_real_codexp': ('synthetic-cse.i',),
    'test_real_conditional': ('synthetic-assigned-conditional.i',),
    'test_real_declared_split': ('synthetic-declared-split.i',),
    'test_real_float_kinds': ('synthetic-float-kinds.i',),
    'test_real_fold_last': ('synthetic-fold-last.i',),
    'test_real_frame_mode': ('synthetic-declared-frame-mode.i',),
    'test_real_frame_read_kind': ('synthetic-frame-reads.i',),
    'test_real_genblk': ('synthetic-genblk.i',),
    'test_real_hidden_result': ('synthetic-hidden-result.i',),
    'test_real_home_notes': ('synthetic-home-notes.i',),
    'test_real_if': ('synthetic-if.i',),
    'test_real_indexed_halves': ('synthetic-indexed-halves.i',),
    'test_real_initializer': ('synthetic-initializer.i', 'check'),
    'test_real_memory_return': ('synthetic-memory-return.i',),
    'test_real_opt_tail': ('synthetic-join-tail.i',),
    'test_real_owners': ('synthetic-owners-narrow.i',),
    'test_real_read_kinds': ('synthetic-string-literal.i',),
    'test_real_remove_sides': ('synthetic-common-subexpressions.i',),
    'test_real_reuse_busy': ('synthetic-reuse-busy.i',),
    'test_real_stack_pop': ('synthetic-call.i',),
    'test_real_switch': ('synthetic-switch-width.i',),
    'test_real_while': ('synthetic-while.i',),
    'test_subexpression_cost': None,
    'test_type_cleanliness_trace': ('synthetic-pointer-cast-value.i',),
}
GATE = (
    'test_assignment_literal',
    'test_codexp',
    'test_edit',
    'test_fold_stack',
    'test_inverse_literals',
    'test_live_inst',
    'test_real_asm',
    'test_real_block_copy',
    'test_real_declared_split',
    'test_real_frame_mode',
    'test_real_switch',
    'test_subexpression_cost',
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('tests', nargs='*', metavar='TEST', help='test source stems, or the gate by default')
    parser.add_argument('--all', action='store_true', help='also run the diagnostic and exploratory tests')
    args = parser.parse_args()
    discovered = {source.stem for source in TESTS.glob('test_*.c')}
    if discovered != CASES.keys():
        parser.error(f'test catalog differs from source inventory: {sorted(discovered ^ CASES.keys())}')
    if args.all and args.tests:
        parser.error('choose --all or individual test names')
    selected = args.tests or (list(CASES) if args.all else GATE)
    if unknown := set(selected) - CASES.keys():
        parser.error(f'unknown tests: {sorted(unknown)}')

    failed = []
    with TemporaryDirectory(prefix='ccm1q-inverse-') as capture:
        memory_options = Path(capture) / 'memory-options.bin'
        memory_options.write_bytes(OPTIONS.read_bytes()[:-1] + b'M1\0\0')
        for name in selected:
            command = [sys.executable, RUNNER, TESTS / (name + '.c')]
            if CASES[name] is not None:
                focused_options = name == 'test_live_inst' and not args.all
                command.append(memory_options if focused_options else OPTIONS)
                for arg in CASES[name]:
                    if arg.endswith('.i'):
                        fixture = (TESTS / arg).resolve(strict=True)
                        command.append(fixture)
                    else:
                        command.append(arg.format(capture=capture))
                if focused_options:
                    command.append('check-memory-option')
            print(f'Running {name}', flush=True)
            env = dict(os.environ, LC_ALL='C', TZ='UTC')
            env.pop('INV_BUILD_ONLY', None)
            env.setdefault('CCM1Q_INVERSE_TIMEOUT', '60')
            run = subprocess.run(command, env=env)
            if run.returncode:
                failed.append(name)
                print(f'{name} failed with status {run.returncode}', file=sys.stderr, flush=True)
    print(f'Inverse tests: {len(selected) - len(failed)}/{len(selected)} passed')
    if failed:
        print('Failed: ' + ', '.join(failed), file=sys.stderr)
    return bool(failed)


if __name__ == '__main__':
    sys.exit(main())
