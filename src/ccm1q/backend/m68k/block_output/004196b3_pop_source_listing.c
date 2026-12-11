/* 004196b3 pop_source_listing (READ: closes the listing stream and pops the listing stack DAT_004a2e24 (offset, line counter)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl close_stream_slot(FILE **) __asm__("FUN_00491390");
extern FILE *source_listing_stream __asm__("DAT_004a3a4c");
extern int listing_stack __asm__("DAT_004a2e24");
extern int ccm1q_ref_004b71b8 __asm__("DAT_004b71b8");
extern int listing_last_line __asm__("DAT_004a3a48");
extern void __cdecl ccm1q_ref_00497a60(void *Block) __asm__("FUN_00497a60");
void pop_source_listing() __asm__("FUN_004196b3");

void pop_source_listing()
{
  void *Block; // [esp+Ch] [ebp-4h]

  close_stream_slot(&source_listing_stream);
  Block = (void *)listing_stack;
  ccm1q_ref_004b71b8 = *(_DWORD *)(listing_stack + 4);
  listing_last_line = *(_DWORD *)(listing_stack + 8);
  listing_stack = *(_DWORD *)listing_stack;
  ccm1q_ref_00497a60(Block);
}
