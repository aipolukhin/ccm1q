/* 0046b098 rpl_succ (BINARY_TAG: strings rpl_succ, rpl_succ2..4) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_rpl_succ[] __asm__("s_rpl_succ_004aca3c");
extern char str_rpl_succ2[] __asm__("s_rpl_succ2_004aca48");
extern char str_rpl_succ3[] __asm__("s_rpl_succ3_004aca54");
extern char str_rpl_succ4[] __asm__("s_rpl_succ4_004aca60");
int __cdecl rpl_succ(int block, int old_successor, int new_successor) __asm__("FUN_0046b098");

int __cdecl rpl_succ(int block, int old_successor, int new_successor)
{
  int entry_count; // [esp+10h] [ebp-18h]
  int entry_index; // [esp+14h] [ebp-14h]
  bool replaced; // [esp+1Ch] [ebp-Ch]
  _DWORD *chunk; // [esp+20h] [ebp-8h]
  int old_target; // [esp+24h] [ebp-4h]
  int switch_target; // [esp+24h] [ebp-4h]
  int entry; // [esp+24h] [ebp-4h]

  switch ( *(_BYTE *)(block + 36) )
  {
    case 0:
      return 0;
    case 1:
      if ( *(_DWORD *)block != new_successor )
        ccm_template_error(str_rpl_succ);
      return 0;
    case 2:
    case 4:
    case 6:
    case 7:
      old_target = *(_DWORD *)(block + 40);
      if ( old_target != old_successor && old_target != new_successor )
        ccm_template_error(str_rpl_succ2);
      *(_DWORD *)(block + 40) = new_successor;
      return 1;
    case 3:
      if ( *(_DWORD *)(block + 40) == old_successor )
      {
        *(_DWORD *)(block + 40) = new_successor;
        return 1;
      }
      else
      {
        if ( *(_DWORD *)block == old_successor )
        {
          *(_DWORD *)block = new_successor;
        }
        else if ( *(_DWORD *)block != new_successor )
        {
          ccm_template_error(str_rpl_succ3);
        }
        return 0;
      }
    case 5:
      switch_target = *(_DWORD *)(block + 40);
      if ( switch_target == old_successor )
      {
        *(_DWORD *)(block + 40) = new_successor;
        replaced = 1;
      }
      else
      {
        replaced = switch_target == new_successor;
      }
      for ( chunk = *(_DWORD **)(*(_DWORD *)(block + 52) + 4); chunk; chunk = (_DWORD *)*chunk )
      {
        entry_count = chunk[1];
        for ( entry_index = 0; entry_count > entry_index; ++entry_index )
        {
          entry = chunk[2 * entry_index + 3];
          if ( entry == old_successor )
          {
            chunk[2 * entry_index + 3] = new_successor;
            replaced = 1;
          }
          else if ( entry == new_successor )
          {
            replaced = 1;
          }
        }
      }
      if ( !replaced )
        ccm_template_error(str_rpl_succ4);
      return 1;
    default:
      return 1;
  }
}
