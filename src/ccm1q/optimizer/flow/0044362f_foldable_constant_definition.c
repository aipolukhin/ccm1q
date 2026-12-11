/* 0044362f foldable_constant_definition (READ: an ASSIGN whose right side is a foldable constant (0043db40, not a pointer to code 8) of a register-candidate variable) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl is_foldable_leaf(int a1) __asm__("FUN_0043db40");
int __cdecl foldable_constant_definition(int definition_item, int definition_reference) __asm__("FUN_0044362f");

int __cdecl foldable_constant_definition(int definition_item, int definition_reference)
{
  int assignment_node; // [esp+10h] [ebp-Ch]
  SdsTypeHeaderCandidate *type_header; // [esp+18h] [ebp-4h]

  assignment_node = item_tree(definition_item);
  if ( *(_DWORD *)(definition_reference + 12) )
    return 0;
  if ( !ccm_source_lookup(*(SdsSourceVariableAnalysisCandidate **)(*(_DWORD *)(definition_reference + 16) + 36), 0, 1) )
    return 0;
  if ( assignment_node )
  {
    if ( *(_BYTE *)(assignment_node + 10) == 51 )
    {
      type_header = *(SdsTypeHeaderCandidate **)(assignment_node + 32);
      if ( is_foldable_leaf((int)type_header) )
      {
        if ( !header_is_pointer(type_header) || LOBYTE(type_header[1].derivation_index) != 8 )
          return 1;
      }
    }
  }
  return 0;
}
