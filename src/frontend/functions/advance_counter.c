/* Advance the scope stack top by one four-byte slot. */
#include "ccm1q_types.h"
#include "frontend_scope.h"

extern SdsScopeEntry *scope_stack_top;

void __stdcall advance_counter(void)
{
    ++scope_stack_top;
}
