/* 004065e7 get_ian_asn_entry (READ: the 8-byte entry (minimum, flags) of the record's index (+0x18) in the index chunks DAT_004bd668 (string get_ian_asn)) */
#include "ccm1q_raw.h"
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_ian_asn_004a16fc[] __asm__("s_get_ian_asn_004a16fc");
__int64 __cdecl get_ian_asn_entry(int assignment_context) __asm__("FUN_004065e7");

__int64 __cdecl get_ian_asn_entry(int assignment_context)
{
  unsigned int remaining_index; // [esp+Ch] [ebp-8h]
  int chunk; // [esp+10h] [ebp-4h]

  remaining_index = *(_DWORD *)(assignment_context + 24);
  for ( chunk = ccm1q_index_chunks; chunk && *(unsigned __int16 *)(chunk + 4) <= remaining_index; chunk = *(_DWORD *)chunk )
    remaining_index -= *(unsigned __int16 *)(chunk + 4);
  if ( !chunk )
    ccm_template_error(str_get_ian_asn_004a16fc);
  return *(_QWORD *)(chunk + 8 * remaining_index + 120);
}
