/* 0041b379 release_source_stacks (READ: frees the include stack and the listing stack (00497a60), closes the listing stream, clears the source name hook) */
#include "ccm1q_raw.h"
extern int include_stack __asm__("DAT_004a2e20");
extern void __cdecl ccm1q_ref_00497a60(void *Block) __asm__("FUN_00497a60");
extern int listing_stack __asm__("DAT_004a2e24");
extern _DWORD __cdecl close_stream_slot(FILE **) __asm__("FUN_00491390");
extern FILE *source_listing_stream __asm__("DAT_004a3a4c");
extern char source_listing_open __asm__("DAT_004a3a50");
extern void clear_source_name_hook() __asm__("FUN_00418d06");
void release_source_stacks() __asm__("FUN_0041b379");

void release_source_stacks()
{
  void *listing_cell; // [esp+Ch] [ebp-8h]
  void *include_cell; // [esp+10h] [ebp-4h]

  while ( include_stack )
  {
    include_cell = (void *)include_stack;
    include_stack = *(_DWORD *)include_stack;
    ccm1q_ref_00497a60(include_cell);
  }
  while ( listing_stack )
  {
    listing_cell = (void *)listing_stack;
    listing_stack = *(_DWORD *)listing_stack;
    ccm1q_ref_00497a60(listing_cell);
  }
  close_stream_slot(&source_listing_stream);
  source_listing_open = 0;
  clear_source_name_hook();
}
