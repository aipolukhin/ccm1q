/* 00414a34 cxx_prepend_call_argument (READ: IDA. Inserts an argument at the leading end of an opcode-50 argument chain.) */
#include "ccm1q_raw.h"
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_insea[] __asm__("s_insea_004a258c");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree) __asm__("FUN_00414a34");

SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree)
{
  unsigned int leading_argument;
  SdsNodeCandidate *prepended_pair;
  unsigned int leading_pair;

  if ( !argument_tree )
    return (SdsNodeCandidate *)new_argument;
  leading_argument = argument_tree;
  leading_pair = 0;
  while ( leading_argument && *(_BYTE *)(leading_argument + 10) == 50 )
  {
    leading_pair = leading_argument;
    leading_argument = *(_DWORD *)(leading_argument + 28);
  }
  if ( !leading_argument )
    ccm_template_error(str_insea);
  prepended_pair = make_node(0x32u, new_argument, leading_argument, (_DWORD *)leading_argument);
  if ( !leading_pair )
    return prepended_pair;
  *(_DWORD *)(leading_pair + 28) = prepended_pair;
  return (SdsNodeCandidate *)argument_tree;
}
