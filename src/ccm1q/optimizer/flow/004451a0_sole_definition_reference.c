/* 004451a0 sole_definition_reference (READ: an item's only definition reference of a register-candidate variable whose tree has no side effects (opt_2f)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl item_tree(int) __asm__("FUN_004452d4");
extern int __cdecl has_side_effects(int a1) __asm__("FUN_0040b7cf");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern char opt_2f __asm__("DAT_004be66f");
int *__cdecl sole_definition_reference(int definition_item) __asm__("FUN_004451a0");

int *__cdecl sole_definition_reference(int definition_item)
{
  int assignment_node; // [esp+Ch] [ebp-10h]
  int *reference; // [esp+14h] [ebp-8h]
  int *only_definition; // [esp+18h] [ebp-4h]

  only_definition = nullptr;
  for ( reference = *(int **)(definition_item + 28); reference; reference = (int *)*reference )
  {
    if ( reference[3] && *((_BYTE *)reference + 38) )
      return nullptr;
    if ( !reference[3] && *((unsigned __int8 *)reference + 33) > (int)*((unsigned __int8 *)reference + 35) && !*((_BYTE *)reference + 32) )
    {
      if ( only_definition )
        return nullptr;
      if ( (*(_BYTE *)(reference[4] + 20) & 6) == 6 )
      {
        assignment_node = item_tree(definition_item);
        if ( !assignment_node
          || has_side_effects(*(_DWORD *)(assignment_node + 32))
          || ccm_qualifier_test(*(SdsTypeHeaderCandidate **)(assignment_node + 28), 0x80u, 2u)
          || !opt_2f )
        {
          return nullptr;
        }
        only_definition = reference;
      }
    }
  }
  return only_definition;
}
