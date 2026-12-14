/* Empty the free list of expression rewrite-use records. */
#include "ccm1q_types.h"
#include "object_uses.h"

void __stdcall reset_state(void)
{
    rewrite_use_free_list = 0;
}
