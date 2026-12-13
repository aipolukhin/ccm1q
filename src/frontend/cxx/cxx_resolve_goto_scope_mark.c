#include "compiler_abi.h"
#include "goto_labels.h"

int cxx_resolve_goto_scope_mark(const SdsGotoLabel *label_record, const SdsPendingGoto *pending_goto, int statement_flags)
{
    /* Resolving a forward goto leaves the statement flags as supplied. */
    (void)label_record;
    (void)pending_goto;
    return statement_flags;
}
