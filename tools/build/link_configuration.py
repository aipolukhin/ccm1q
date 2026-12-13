"""Link the compiler using the standalone source configuration."""

import json
import subprocess
from functools import cache
from pathlib import Path

import toolchain


@cache
def settings():
    return json.loads((toolchain.CONFIG / 'link-config.json').read_text())


def source_label(label):
    return label


def section_script():
    return settings()['sections'], settings()['link_flags']


def order(built):
    before_data = toolchain.link_list('link-order.txt')
    after_data = settings()['after_data']
    order = (*before_data, *after_data)
    if len(order) != len(built) or set(order) != set(built):
        raise ValueError('Link order does not match registered translation units')
    return before_data, after_data


def runtime_aliases(*objects):
    provided = toolchain.defined_symbols(objects)
    return {name: target for name, target in settings()['runtime_bindings'].items()
            if target in provided}


def aliases():
    return toolchain.link_list('link-symbols.txt')


def compatibility_object(out, _remaining, _supplied):
    source = Path(__file__).with_name('link') / 'runtime_imports.s'
    obj = out / 'runtime-imports.o'
    subprocess.run([toolchain.binary('clang'), '-m32', '-c', source, '-o', obj], check=True)
    return obj


def extra_objects(_out):
    return []
