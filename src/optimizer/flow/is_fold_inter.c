#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_is_fold_inter[];
extern int __cdecl dump_expression_node(int);
extern int __cdecl is_flagged_variable_indirection(int);
extern int __cdecl assigns_memory_result(int);
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern int __cdecl find_single_occurrence(SdsExpression *node, int);
extern int __cdecl chkalias(int, int);
extern int __cdecl actions_between_have_kind2(int, int);
int __cdecl is_fold_inter(int fold_block, int definition_item, int assignment_node, int *fold_target);

int __cdecl is_fold_inter(int fold_block, int definition_item, int assignment_node, int *fold_target)
{
  unsigned int *plain_reference;
  int definition_alias_class;
  unsigned int *aliased_reference;
  int *definition_reference;
  int assigned_variable;
  int assigned_indirection;

  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_is_fold_inter);
    dump_expression_node(assignment_node);
  }
  if ( *(unsigned char *)(assignment_node + 10) != 51 || !is_flagged_variable_indirection(*(unsigned int *)(assignment_node + 28)) || assigns_memory_result(assignment_node) )
    return 0;
  assigned_indirection = *(unsigned int *)(assignment_node + 28);
  assigned_variable = *(unsigned int *)(*(unsigned int *)(assigned_indirection + 28) + 12);
  if ( !*(unsigned int *)(fold_block + 120) || bv_test(*(unsigned int **)(fold_block + 120), *(unsigned int *)(assigned_variable + 32)) )
    return 0;
  if ( *(unsigned char *)(fold_block + 36) != 3 && *(unsigned char *)(fold_block + 36) != 4 )
    return 0;
  *fold_target = find_single_occurrence(*(SdsExpression **)(fold_block + 48), assigned_indirection);
  if ( !*fold_target )
    return 0;
  for ( definition_reference = *(int **)(definition_item + 28); definition_reference; definition_reference = (int *)*definition_reference )
  {
    if ( definition_reference[3] && *((unsigned char *)definition_reference + 38) )
    {
      definition_alias_class = definition_reference[3];
      for ( aliased_reference = *(unsigned int **)(*(unsigned int *)(*(unsigned int *)(fold_block + 20) + 12) + 28); aliased_reference; aliased_reference = (unsigned int *)*aliased_reference )
      {
        if ( aliased_reference[3] && chkalias(aliased_reference[3], definition_alias_class) )
          return 0;
      }
    }
    else if ( !definition_reference[3] && *((unsigned char *)definition_reference + 33) && definition_reference[4] != assigned_variable )
    {
      for ( plain_reference = *(unsigned int **)(*(unsigned int *)(*(unsigned int *)(fold_block + 20) + 12) + 28); plain_reference; plain_reference = (unsigned int *)*plain_reference )
      {
        if ( !plain_reference[3] && plain_reference[4] == definition_reference[4] )
          return 0;
      }
    }
  }
  return actions_between_have_kind2(definition_item, *(unsigned int *)(*(unsigned int *)(fold_block + 20) + 12)) == 0;
}
