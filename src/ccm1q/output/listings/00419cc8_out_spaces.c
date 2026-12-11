/* 00419cc8 out_spaces (READ: IDA. Native output diagnostic for out_spaces. The call at 0048e300 reports internal error 0x229 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
void __cdecl out_spaces(void) __asm__("FUN_00419cc8");

void __cdecl out_spaces(void)
{
    ccm_template_error("out_spaces");
}
