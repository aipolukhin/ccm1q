/* 00419ce0 out_char (READ: IDA. Native output diagnostic for out_char. The call at 0048e300 reports internal error 0x229 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
void __cdecl out_char(int character) __asm__("FUN_00419ce0");

void __cdecl out_char(int character)
{
    (void)character;
    ccm_template_error("out_char");
}
