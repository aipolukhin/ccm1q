/* 004541a1 is_mem_exit (BINARY_TAG: string is_mem_exit) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_is_mem_exit[] __asm__("s_is_mem_exit_004a7b50");
extern char str_is_mem_exit_2[] __asm__("s_is_mem_exit-2_004a7b5c");
BOOL __cdecl is_mem_exit(int block) __asm__("FUN_004541a1");

BOOL __cdecl is_mem_exit(int block)
{
  int target_index; // [esp+18h] [ebp-10h]
  _DWORD *target_chunk; // [esp+20h] [ebp-8h]

  switch ( *(_BYTE *)(block + 36) )
  {
    case 0:
      ccm_template_error(str_is_mem_exit);
      return 0;
    case 1:
      if ( !*(_DWORD *)block )
      {
        ccm_template_error(str_is_mem_exit_2);
        return 0;
      }
      return (*(_BYTE *)(*(_DWORD *)block + 5) & 4) == 0;
    case 2:
    case 4:
    case 6:
    case 7:
      return (*(_BYTE *)(*(_DWORD *)(block + 40) + 5) & 4) == 0;
    case 3:
      return (*(_BYTE *)(*(_DWORD *)(block + 40) + 5) & 4) == 0
          || *(_DWORD *)block && (*(_BYTE *)(*(_DWORD *)block + 5) & 4) == 0;
    case 5:
      if ( (*(_BYTE *)(*(_DWORD *)(block + 40) + 5) & 4) == 0 )
        return 1;
      target_chunk = *(_DWORD **)(*(_DWORD *)(block + 52) + 4);
      break;
    default:
      return 0;
  }
  while ( target_chunk )
  {
    for ( target_index = 0; (signed __int32)target_chunk[1] > (signed __int32)target_index; ++target_index )
    {
      if ( (*(_BYTE *)(target_chunk[2 * target_index + 3] + 5) & 4) == 0 )
        return 1;
    }
    target_chunk = (_DWORD *)*target_chunk;
  }
  return 0;
}
