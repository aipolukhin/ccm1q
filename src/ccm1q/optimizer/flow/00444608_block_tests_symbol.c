/* 00444608 block_tests_symbol (READ: a block's condition tests the symbol (1) or the item's 51 tree does (2)) */
#include "ccm1q_raw.h"
/* The sole caller at 00443d28 leaves a comparison word below its arguments.
 * The PE reads this word at 004446e5 when the condition supplies no owner.
 * The Linux caller passes the word explicitly.
 */
extern _DWORD __cdecl item_tree(int) __asm__("FUN_004452d4");
int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word) __asm__("FUN_00444608");

int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word)
{
  int assignment_source_owner; // [esp+Ch] [ebp-10h]
  int branch_expression; // [esp+10h] [ebp-Ch]
  int definition_expression; // [esp+14h] [ebp-8h]
  int condition_owner = caller_comparison_word; // [esp+18h] [ebp-4h]

  if ( *(_BYTE *)(block + 36) == 3 )
  {
    branch_expression = *(_DWORD *)(block + 48);
    if ( *(_BYTE *)(branch_expression + 10) == 18 )
    {
      condition_owner = *(_DWORD *)(*(_DWORD *)(branch_expression + 28) + 12);
      if ( condition_owner == tested_owner )
        return 1;
    }
  }
  else
  {
    if ( *(_BYTE *)(block + 36) != 4 )
      return 0;
    condition_owner = *(_DWORD *)(*(_DWORD *)(block + 48) + 12);
    if ( condition_owner == tested_owner )
      return 1;
  }
  definition_expression = item_tree(definition);
  if ( *(_BYTE *)(definition_expression + 10) == 51 && (assignment_source_owner = *(_DWORD *)(*(_DWORD *)(definition_expression + 32) + 12)) != 0 && condition_owner == assignment_source_owner )
    return 2;
  else
    return 0;
}
