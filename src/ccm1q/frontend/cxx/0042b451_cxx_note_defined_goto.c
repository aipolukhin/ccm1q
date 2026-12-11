/* 0042b451 cxx_note_defined_goto (READ: IDA. The goto branch at 00413feb passes a label record and statement flags. The body preserves machine state, and the sole caller discards EAX.) */
#include "ccm1q_raw.h"

void __cdecl cxx_note_defined_goto(const void *label_record, unsigned int statement_flags) __asm__("FUN_0042b451");

void __cdecl cxx_note_defined_goto(const void *label_record, unsigned int statement_flags)
{
    /* The original defined-label hook returns without reading either slot. */
    (void)label_record;
    (void)statement_flags;
}
