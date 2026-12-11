/* 00406540 get_ian_asn (BINARY_TAG: string "get_ian_asn"; allocation_size and registers_taken recorded for a statement index) */
#include "ccm1q_raw.h"
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_ian_asn_004a16f0[] __asm__("s_get_ian_asn_004a16f0");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
__int64 __cdecl get_ian_asn(void *source_context) __asm__("FUN_00406540");

__int64 __cdecl get_ian_asn(void *source_context)
{
  __int64 result; // rax
  unsigned int index; // [esp+Ch] [ebp-10h]
  int chunk; // [esp+18h] [ebp-4h]

  index = *((_DWORD *)source_context + 6);
  for ( chunk = ccm1q_index_chunks; chunk && *(unsigned __int16 *)(chunk + 4) <= index; chunk = *(_DWORD *)chunk )
    index -= *(unsigned __int16 *)(chunk + 4);
  if ( !chunk )
    ccm_template_error(str_get_ian_asn_004a16f0);
  LODWORD(result) = *(_DWORD *)(chunk + 8 * index + 120);
  HIDWORD(result) = ~scratch_registers & *(_DWORD *)(chunk + 8 * index + 124);
  return result;
}
