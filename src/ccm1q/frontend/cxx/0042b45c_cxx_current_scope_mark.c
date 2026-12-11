/* 0042b45c cxx_current_scope_mark (READ: IDA. XOR EAX,EAX at 0042b462 supplies zero to the backpatch record at 0041403b.) */
#include "ccm1q_raw.h"

int __cdecl cxx_current_scope_mark(void) __asm__("FUN_0042b45c");

int __cdecl cxx_current_scope_mark(void)
{
    /* The unresolved goto record receives this scope mark at offset 8. */
    return 0;
}
