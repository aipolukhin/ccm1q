"""Translate recovered symbol spellings for the ELF link."""

import json
import re


def symbol(name):
    return 'ccm_' + name.encode().hex()


def bindings(code):
    def replace(m):
        value=json.loads(m[1])
        if '\n' in value or ' ' in value:return m[0]
        return '__asm__("'+symbol(value)+'")'
    return re.sub(r'\b__asm(?:__)?\s*\(\s*("(?:\\.|[^"\\])*?")\s*\)',replace,code)
