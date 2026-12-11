/* 0042157d ccm_is_temporary_register_node (READ: crunch spec) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int registers_taken __asm__("DAT_004bdc24");
BOOL __cdecl ccm_is_temporary_register_node(int node) __asm__("FUN_0042157d");

BOOL __cdecl ccm_is_temporary_register_node(int node)
{
  return *(_BYTE *)(node + 10) == 10
      && (*(_DWORD *)(node + 28) == -1
       || (register_masks[*(_DWORD *)(node + 28)] & registers_taken) == 0);
}
