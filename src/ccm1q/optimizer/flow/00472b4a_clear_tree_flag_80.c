/* 00472b4a clear_tree_flag_80 (READ: the flag 0x80 cleared over a tree) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl clear_tree_flag_80(int node_address) __asm__("FUN_00472b4a");

void __cdecl clear_tree_flag_80(int node_address)
{
  int opcode; // [esp+Ch] [ebp-4h]

  if ( node_address )
  {
    *(_WORD *)(node_address + 8) &= ~0x80u;
    clear_tree_flag_80(*(_DWORD *)(node_address + 16));
    opcode = *(char *)(node_address + 10);
    if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
    {
      clear_tree_flag_80(*(_DWORD *)(node_address + 28));
      if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
        clear_tree_flag_80(*(_DWORD *)(node_address + 32));
      if ( opcode == 96 || opcode == 97 )
        clear_tree_flag_80(*(_DWORD *)(node_address + 36));
    }
  }
}
