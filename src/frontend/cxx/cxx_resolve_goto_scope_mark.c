#include "compiler_abi.h"

int __cdecl cxx_resolve_goto_scope_mark(const void *label_record, const void *pending_goto, int statement_flags);

int __cdecl cxx_resolve_goto_scope_mark(const void *label_record, const void *pending_goto, int statement_flags)
{
    /* Resolving a forward goto leaves the statement flags as supplied. */
    (void)label_record;
    (void)pending_goto;
    return statement_flags;
}
