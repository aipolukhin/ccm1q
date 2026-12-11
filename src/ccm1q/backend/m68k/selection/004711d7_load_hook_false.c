/* 004711d7 load_hook_false (READ: load asks it before reusing a register value: always 0) */
#include "ccm1q_raw.h"
int load_hook_false() __asm__("FUN_004711d7");

// Microsoft VisualC 2-14/net runtime
int load_hook_false()
{
  return 0;
}
