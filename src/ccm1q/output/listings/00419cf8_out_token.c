/* 00419cf8 out_token (READ: IDA. Native output diagnostic for out_token. The call at 0048e300 reports internal error 0x229 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
void __cdecl out_token(_DWORD *token) __asm__("FUN_00419cf8");

void __cdecl out_token(_DWORD *token)
{
    (void)token;
    ccm_template_error("out_token");
}
