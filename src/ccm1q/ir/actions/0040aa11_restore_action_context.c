/* 0040aa11 restore_action_context (READ: init_block_tail under options byte 0x56, after save_action_context: the saved block must be the block (else the internal error "restore_action_context"); its tail the saved one (its next cleared and last_action_kind its kind; none: the head cleared and last_action_kind 0); last_listing_line_number the saved one, the value it. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_restore_action_context[] __asm__("s_restore_action_context_004a1978");
extern int last_action_kind __asm__("DAT_004b70b8");
extern int last_listing_line_number __asm__("DAT_004b70bc");
int __cdecl restore_action_context(int block, int *saved_context) __asm__("FUN_0040aa11");

int __cdecl restore_action_context(int block, int *saved_context)
{
  int line_number; // eax
  int saved_tail; // [esp+Ch] [ebp-4h]

  if ( saved_context[1] != block )
    ccm_template_error(str_restore_action_context);
  saved_tail = saved_context[2];
  *(_DWORD *)(block + 20) = saved_tail;
  if ( saved_tail )
  {
    *(_DWORD *)saved_tail = 0;
    last_action_kind = *(unsigned __int8 *)(saved_tail + 21);
  }
  else
  {
    *(_DWORD *)(block + 16) = 0;
    last_action_kind = 0;
  }
  line_number = *saved_context;
  last_listing_line_number = *saved_context;
  return line_number;
}
