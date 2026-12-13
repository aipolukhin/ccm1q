/* Empty the free list of expression rewrite-use records. */
#include "ccm1q_types.h"

extern ccm1q_u32 rewrite_use_free_list;
void __stdcall reset_state(void);

void __stdcall reset_state(void)
{
    rewrite_use_free_list = 0u;
}
