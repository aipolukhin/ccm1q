/* 0040a9e7 save_action_context (READ: init_block_tail under options byte 0x56: the block, its tail action (+0x14) and last_listing_line_number into the three words given (+4, +8, +0); the value the line number. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int last_listing_line_number __asm__("DAT_004b70bc");
int __cdecl save_action_context(int block, _DWORD *saved_context) __asm__("FUN_0040a9e7");

int __cdecl save_action_context(int block, _DWORD *saved_context)
{
  int line_number; // eax

  saved_context[1] = block;
  saved_context[2] = *(_DWORD *)(block + 20);
  line_number = last_listing_line_number;
  *saved_context = last_listing_line_number;
  return line_number;
}
