/* 0042b46e cxx_resolve_goto_scope_mark (READ: IDA. MOV EAX,[EBP+0x10] forwards the statement flags to 004148eb without reading the label or pending goto slots.) */
#include "ccm1q_raw.h"

int __cdecl cxx_resolve_goto_scope_mark(const void *label_record, const void *pending_goto, int statement_flags) __asm__("FUN_0042b46e");

int __cdecl cxx_resolve_goto_scope_mark(const void *label_record, const void *pending_goto, int statement_flags)
{
    /* Resolving a forward goto leaves the statement flags as supplied. */
    (void)label_record;
    (void)pending_goto;
    return statement_flags;
}
