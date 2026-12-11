/* 00421e02 test_condition (READ: "cannot test non-scalar type"; crunch in condition mode) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl crunch(int, _DWORD, int, int, _DWORD, _DWORD) __asm__("FUN_00421eaf");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_test_non_scalar_type[] __asm__("s_cannot_test_non-scalar_type_004b4dd0");
extern int condition_never_code __asm__("DAT_004bc790");
extern _DWORD __cdecl header_is_scalar(int) __asm__("FUN_00485cd7");
int __cdecl test_condition(int node, int jump_pair) __asm__("FUN_00421e02");

int __cdecl test_condition(int node, int jump_pair)
{
  if ( header_is_scalar(node) )
  {
    crunch(node, 0, 1, jump_pair, 0, 0);
    return *(_DWORD *)(node + 28);
  }
  else
  {
    ccm_raw_template_message(str_cannot_test_non_scalar_type);
    return condition_never_code;
  }
}
