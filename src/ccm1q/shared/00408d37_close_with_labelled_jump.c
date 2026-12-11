/* 00408d37 close_with_labelled_jump (READ: record_existing (a jump) and, with opt_32 and not opt_34, the label symbol on the jump's label list (+0x2c): break, continue, goto) */
#include "ccm1q_raw.h"
extern int __cdecl ccm1q_record_existing(int jump_block) __asm__("FUN_00408c84");
extern char opt_32 __asm__("DAT_004be672");
extern char opt_34 __asm__("DAT_004be674");
extern _DWORD __cdecl alloc_pool_2b30_8(int) __asm__("FUN_004299f6");
int __cdecl close_with_labelled_jump(int jump_block, int label_symbol) __asm__("FUN_00408d37");

int __cdecl close_with_labelled_jump(int jump_block, int label_symbol)
{
  int result; // eax
  _DWORD *label_entry; // [esp+10h] [ebp-4h]

  ccm1q_record_existing(jump_block);
  result = opt_32;
  if ( opt_32 )
  {
    result = opt_34;
    if ( !opt_34 )
    {
      label_entry = *(_DWORD **)alloc_pool_2b30_8(jump_block + 44);
      *label_entry = 0;
      label_entry[1] = label_symbol;
      return label_symbol;
    }
  }
  return result;
}
