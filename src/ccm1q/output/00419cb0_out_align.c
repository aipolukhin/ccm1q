/* 00419cb0 out_align (READ: IDA. Native output diagnostic for out_align. The call at 0048e300 reports internal error 0x229 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
void __cdecl out_align(int alignment) __asm__("FUN_00419cb0");

void __cdecl out_align(int alignment)
{
    (void)alignment;
    ccm_template_error("out_align");
}
