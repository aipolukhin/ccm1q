/* 00421b71 register_class_fits (READ: named in 00489c3c_backend_convert_expression_type.inv.c) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl backend_type_class(int) __asm__("FUN_00486135");
extern int parent_rules_for_opcode_30 __asm__("DAT_004bd2d8");
extern _DWORD __cdecl backend_match_operand_rule_list(_DWORD, int, _DWORD, int, _DWORD) __asm__("FUN_0045e840");
extern _DWORD __cdecl register_class_conversion(int, int) __asm__("FUN_00470029");
BOOL __cdecl register_class_fits(int target_type, int register_node) __asm__("FUN_00421b71");

BOOL __cdecl register_class_fits(int target_type, int register_node)
{
  int register_class; // eax
  int target_class; // [esp+Ch] [ebp-14h]
  int *rule_cursor; // [esp+10h] [ebp-10h]
  int rule; // [esp+18h] [ebp-8h]

  if ( *(_BYTE *)(register_node + 10) == 10 )
  {
    target_class = backend_type_class(target_type);
    register_class = backend_type_class(register_node);
    if ( !register_class_conversion(register_class, target_class) )
    {
      rule_cursor = (int *)parent_rules_for_opcode_30;
      if ( parent_rules_for_opcode_30 )
      {
        while ( 1 )
        {
          rule = *rule_cursor;
          if ( !*rule_cursor )
            break;
          if ( (*(_DWORD *)rule & (1 << target_class)) != 0
            && backend_match_operand_rule_list(*(_DWORD *)(rule + 8), register_node, 0, -1, 0) )
          {
            return **(_BYTE **)(rule + 16) == 0;
          }
          ++rule_cursor;
        }
      }
    }
  }
  return 0;
}
