/* Advance the scope stack top by one four-byte slot. */
#include "ccm1q_types.h"

extern ccm1q_u32 scope_stack_top;
void __stdcall advance_counter(void);

void __stdcall advance_counter(void)
{
    scope_stack_top += 4u;
}
