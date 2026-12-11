/* 00485c6a isfcncd (BINARY_PREFIX: strings isfcncd - ...) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_isfcncd_no_barg[] __asm__("s_isfcncd_-_no_barg_004b4ba0");
int __cdecl isfcncd(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c6a");

int __cdecl isfcncd(SdsTypeHeaderCandidate *type_header)
{
  unsigned int descriptor; // [esp+Ch] [ebp-4h]

  if ( !header_is_function(type_header) )
    return 0;
  descriptor = ccm_function_descriptor(type_header);
  if ( !descriptor )
    ccm_template_error(str_isfcncd_no_barg);
  return (*(_BYTE *)(descriptor + 4) & 2) != 0;
}
