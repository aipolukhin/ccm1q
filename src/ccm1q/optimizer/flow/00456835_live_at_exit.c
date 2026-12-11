/* 00456835 live_at_exit (BINARY_TAG: string live_at_exit) */
#include "ccm1q_raw.h"
extern int *__cdecl first_live_use(_DWORD *a1) __asm__("FUN_00456636");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_live_at_exit[] __asm__("s_live_at_exit_004a7c80");
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
extern BOOL __cdecl successor_has_bit(int, unsigned int) __asm__("FUN_0045694e");
int __cdecl live_at_exit(_DWORD *live_record) __asm__("FUN_00456835");

int __cdecl live_at_exit(_DWORD *live_record)
{
  int exit_index; // [esp+Ch] [ebp-1Ch]
  _DWORD *exit_chunk; // [esp+10h] [ebp-18h]
  int loop_record; // [esp+18h] [ebp-10h]
  int *live_use; // [esp+1Ch] [ebp-Ch]
  int live; // [esp+20h] [ebp-8h]
  unsigned int membership_bit; // [esp+24h] [ebp-4h]

  live_use = first_live_use(live_record);
  if ( !live_use )
    ccm_template_error(str_live_at_exit);
  membership_bit = *(_DWORD *)(live_use[4] + 32);
  if ( membership_bit == -1 )
    return 1;
  live = 0;
  loop_record = ccm1q_ref_004b86a8;
  if ( (*(_BYTE *)(ccm1q_ref_004b86a8 + 24) & 2) != 0 )
    live = successor_has_bit(*(_DWORD *)(ccm1q_ref_004b86a8 + 12), membership_bit);
  for ( exit_chunk = *(_DWORD **)(loop_record + 16); !live && exit_chunk; exit_chunk = (_DWORD *)*exit_chunk )
  {
    for ( exit_index = 0; (signed __int32)exit_chunk[1] > (signed __int32)exit_index; ++exit_index )
    {
      if ( (*((_BYTE *)exit_chunk + exit_index + 104) & 2) != 0 )
        live |= successor_has_bit(exit_chunk[exit_index + 2], membership_bit);
    }
  }
  return live;
}
