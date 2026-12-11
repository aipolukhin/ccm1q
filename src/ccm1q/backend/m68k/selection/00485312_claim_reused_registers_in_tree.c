/* 00485312 claim_reused_registers_in_tree (READ: find_reused_register (mode 0) on the node and recursively on its operands (the left with the class flags 0x84 of the parent)) */
#include "ccm1q_raw.h"
extern int __cdecl find_reused_register(unsigned int a1, int a2, int a3, int a4, int a5) __asm__("FUN_00484db6");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl claim_reused_registers_in_tree(unsigned int subtree, int skip_search, int parent_opcode, int operand_in_place) __asm__("FUN_00485312");

void __cdecl claim_reused_registers_in_tree(unsigned int subtree, int skip_search, int parent_opcode, int operand_in_place)
{
  int subtree_opcode; // [esp+Ch] [ebp-4h]

  if ( subtree )
  {
    find_reused_register(subtree, skip_search, 0, parent_opcode, operand_in_place);
    subtree_opcode = *(char *)(subtree + 10);
    if ( (backend_opcode_class_flags[subtree_opcode] & 0x10) == 0 )
    {
      claim_reused_registers_in_tree(*(_DWORD *)(subtree + 28), backend_opcode_class_flags[subtree_opcode] & 0x84, subtree_opcode, 1);
      if ( (backend_opcode_class_flags[subtree_opcode] & 0x20) == 0 )
      {
        claim_reused_registers_in_tree(*(_DWORD *)(subtree + 32), 0, subtree_opcode, 0);
        if ( (backend_opcode_class_flags[subtree_opcode] & 0x40) == 0 )
          claim_reused_registers_in_tree(*(_DWORD *)(subtree + 36), 0, subtree_opcode, 0);
      }
    }
  }
}
