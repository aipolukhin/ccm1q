/* 00444e23 is_fold_inter (BINARY_TAG: string is_fold_inter) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_is_fold_inter[] __asm__("s_is_fold_inter_004a6b3c");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl is_flagged_variable_indirection(int) __asm__("FUN_004557da");
extern int __cdecl assigns_memory_result(int a1) __asm__("FUN_0043da51");
extern BOOL __cdecl bv_test(_DWORD *a1, unsigned int a2) __asm__("FUN_00410c9c");
extern int __cdecl find_single_occurrence(SdsNodeCandidate *node, int a2) __asm__("FUN_00420bbd");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
extern int __cdecl actions_between_have_kind2(int a1, int a2) __asm__("FUN_004443a5");
BOOL __cdecl is_fold_inter(int fold_block, int definition_item, int assignment_node, int *fold_target) __asm__("FUN_00444e23");

BOOL __cdecl is_fold_inter(int fold_block, int definition_item, int assignment_node, int *fold_target)
{
  _DWORD *plain_reference; // [esp+14h] [ebp-20h]
  int definition_alias_class; // [esp+1Ch] [ebp-18h]
  _DWORD *aliased_reference; // [esp+20h] [ebp-14h]
  int *definition_reference; // [esp+28h] [ebp-Ch]
  int assigned_variable; // [esp+2Ch] [ebp-8h]
  int assigned_indirection; // [esp+30h] [ebp-4h]

  if ( opt_5b_function_dump )
  {
    lib_printf(str_is_fold_inter);
    dump_expression_node(assignment_node);
  }
  if ( *(_BYTE *)(assignment_node + 10) != 51 || !is_flagged_variable_indirection(*(_DWORD *)(assignment_node + 28)) || assigns_memory_result(assignment_node) )
    return 0;
  assigned_indirection = *(_DWORD *)(assignment_node + 28);
  assigned_variable = *(_DWORD *)(*(_DWORD *)(assigned_indirection + 28) + 12);
  if ( !*(_DWORD *)(fold_block + 120) || bv_test(*(_DWORD **)(fold_block + 120), *(_DWORD *)(assigned_variable + 32)) )
    return 0;
  if ( *(_BYTE *)(fold_block + 36) != 3 && *(_BYTE *)(fold_block + 36) != 4 )
    return 0;
  *fold_target = find_single_occurrence(*(SdsNodeCandidate **)(fold_block + 48), assigned_indirection);
  if ( !*fold_target )
    return 0;
  for ( definition_reference = *(int **)(definition_item + 28); definition_reference; definition_reference = (int *)*definition_reference )
  {
    if ( definition_reference[3] && *((_BYTE *)definition_reference + 38) )
    {
      definition_alias_class = definition_reference[3];
      for ( aliased_reference = *(_DWORD **)(*(_DWORD *)(*(_DWORD *)(fold_block + 20) + 12) + 28); aliased_reference; aliased_reference = (_DWORD *)*aliased_reference )
      {
        if ( aliased_reference[3] && chkalias(aliased_reference[3], definition_alias_class) )
          return 0;
      }
    }
    else if ( !definition_reference[3] && *((_BYTE *)definition_reference + 33) && definition_reference[4] != assigned_variable )
    {
      for ( plain_reference = *(_DWORD **)(*(_DWORD *)(*(_DWORD *)(fold_block + 20) + 12) + 28); plain_reference; plain_reference = (_DWORD *)*plain_reference )
      {
        if ( !plain_reference[3] && plain_reference[4] == definition_reference[4] )
          return 0;
      }
    }
  }
  return actions_between_have_kind2(definition_item, *(_DWORD *)(*(_DWORD *)(fold_block + 20) + 12)) == 0;
}
