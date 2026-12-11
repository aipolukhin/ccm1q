/* 00420edd ccm_walk_temporary_register_nodes (READ: crunch spec) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int registers_taken __asm__("DAT_004bdc24");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl ccm_walk_temporary_register_nodes(int expression, void (__cdecl *visit_register)(int, int), int assignment_destination) __asm__("FUN_00420edd");

void __cdecl ccm_walk_temporary_register_nodes(int expression, void (__cdecl *visit_register)(int, int), int assignment_destination)
{
  int opcode; // [esp+Ch] [ebp-8h]
  int register_index; // [esp+10h] [ebp-4h]

  if ( expression )
  {
    opcode = *(char *)(expression + 10);
    if ( opcode == 10 )
    {
      register_index = *(_DWORD *)(expression + 28);
      if ( register_index != -1 && (register_masks[register_index] & registers_taken) == 0 )
        visit_register(expression, assignment_destination);
    }
    if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
    {
      ccm_walk_temporary_register_nodes(*(_DWORD *)(expression + 28), visit_register, opcode == 51);
      if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
        ccm_walk_temporary_register_nodes(*(_DWORD *)(expression + 32), visit_register, 0);
      if ( opcode == 96 || opcode == 97 )
        ccm_walk_temporary_register_nodes(*(_DWORD *)(expression + 36), visit_register, 0);
    }
  }
}
