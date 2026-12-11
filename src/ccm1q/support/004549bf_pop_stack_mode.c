/* 004549bf pop_stack_mode (READ: the mode stack top (mode_stack_top) replaced by the cell below it when there is one (the bottom cell, init_mode_stack's, stays); 1. Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern int mode_stack_top __asm__("DAT_004b8684");
int pop_stack_mode() __asm__("FUN_004549bf");

int pop_stack_mode()
{
  if ( *(_DWORD *)mode_stack_top )
    mode_stack_top = *(_DWORD *)mode_stack_top;
  return 1;
}
