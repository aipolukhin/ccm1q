/* 0046a77c rpl_pred (BINARY_PREFIX: strings rpl_pred - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_rpl_pred[] __asm__("s_rpl_pred_004ac9bc");
extern char str_rpl_pred_not_found[] __asm__("s_rpl_pred_-_not_found_004ac9c8");
void __cdecl rpl_pred(int block_address, int *old_predecessor, int *new_predecessor) __asm__("FUN_0046a77c");

void __cdecl rpl_pred(int block_address, int *old_predecessor, int *new_predecessor)
{
  int entry_index; // [esp+10h] [ebp-Ch]
  int **chunk; // [esp+14h] [ebp-8h]

  if ( block_address )
  {
    if ( !*(_DWORD *)(block_address + 96) )
      ccm_template_error(str_rpl_pred);
    for ( chunk = *(int ***)(block_address + 96); chunk; chunk = (int **)*chunk )
    {
      for ( entry_index = 0; *((unsigned __int16 *)chunk + 2) > entry_index; ++entry_index )
      {
        if ( old_predecessor == chunk[entry_index + 2] )
        {
          chunk[entry_index + 2] = new_predecessor;
          return;
        }
      }
    }
    ccm_template_error(str_rpl_pred_not_found);
  }
}
