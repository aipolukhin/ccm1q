/* 0044988f lifetime_ordinal (READ: a binding's ordinal, or the next lifetime number with the binding appended to DAT_004b85f8) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_too_many_lifetimes[] __asm__("s_too_many_lifetimes_004a72c8");
extern int ccm1q_ref_004bd654 __asm__("DAT_004bd654");
extern int __cdecl append_index_entry(_DWORD *, int) __asm__("FUN_00449413");
extern _DWORD ccm1q_ref_004b85f8[2] __asm__("DAT_004b85f8");
unsigned int __cdecl lifetime_ordinal(SdsSourceBindingCandidate *binding) __asm__("FUN_0044988f");

unsigned int __cdecl lifetime_ordinal(SdsSourceBindingCandidate *binding)
{
  if ( binding->ordinal_index_24 != -1 )
    return binding->ordinal_index_24;
  if ( (unsigned int)(ccm1q_ref_004bd654 + 1) >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_lifetimes);
  append_index_entry(ccm1q_ref_004b85f8, (int)binding);
  return ccm1q_ref_004bd654++;
}
