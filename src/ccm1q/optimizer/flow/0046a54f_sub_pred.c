/* 0046a54f sub_pred (BINARY_PREFIX: strings sub_pred - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_sub_pred[] __asm__("s_sub_pred_004ac998");
extern char str_sub_pred_not_found[] __asm__("s_sub_pred_-_not_found_004ac9a4");
void __cdecl sub_pred(int block_address, int predecessor_address) __asm__("FUN_0046a54f");

void __cdecl sub_pred(int block_address, int predecessor_address)
{
  int entry_index; // [esp+10h] [ebp-Ch]
  int *chunk; // [esp+14h] [ebp-8h]

  if ( block_address )
  {
    if ( !*(_DWORD *)(block_address + 96) )
      ccm_template_error(str_sub_pred);
    for ( chunk = *(int **)(block_address + 96); chunk; chunk = (int *)*chunk )
    {
      for ( entry_index = 0; *((unsigned __int16 *)chunk + 2) > entry_index; ++entry_index )
      {
        if ( predecessor_address == chunk[entry_index + 2] )
        {
          chunk[entry_index + 2] = chunk[(unsigned __int16)(*((_WORD *)chunk + 2))-- + 1];
          return;
        }
      }
    }
    ccm_template_error(str_sub_pred_not_found);
  }
}
