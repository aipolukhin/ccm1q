#include "compiler_abi.h"

void __cdecl cxx_note_defined_goto(const void *label_record, unsigned int statement_flags);

void __cdecl cxx_note_defined_goto(const void *label_record, unsigned int statement_flags)
{
    /* The original defined-label hook returns without reading either slot. */
    (void)label_record;
    (void)statement_flags;
}
