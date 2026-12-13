#include "compiler_abi.h"
#include "options_file.h"
#include "fold_analysis.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

int lib_printf(const char *const Format, ...);
extern char str_is_fold_inter[];
int dump_expression_node(int);
int is_flagged_variable_indirection(int);
int assigns_memory_result(int);
int bv_test(unsigned int *, unsigned int);
int find_single_occurrence(SdsExpression *node, int);
int chkalias(int, int);
int actions_between_have_kind2(int, int);
int is_fold_inter(SdsSourceFlowBlock *fold_block, SdsSourceStatement *definition_item,
                  SdsExpression *assignment, SdsExpression **fold_target)
{
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_is_fold_inter);
    dump_expression_node((int)assignment);
  }
  if ( assignment->opcode != EXPR_ASSIGN
    || !is_flagged_variable_indirection(assignment->value_or_left)
    || assigns_memory_result((int)assignment) )
    return 0;

  SdsExpression *indirection = (SdsExpression *)assignment->value_or_left;
  SdsExpression *variable = (SdsExpression *)indirection->value_or_left;
  const SdsSourceScopeOwner *owner = (const SdsSourceScopeOwner *)variable->rewrite_owner;
  if ( !fold_block->live_in || bv_test((unsigned int *)fold_block->live_in, owner->membership_index) )
    return 0;
  if ( fold_block->branch_kind != SDS_BRANCH_CONDITIONAL && fold_block->branch_kind != SDS_BRANCH_RETURN_VALUE )
    return 0;
  *fold_target = (SdsExpression *)find_single_occurrence(fold_block->branch_expression, (int)indirection);
  if ( !*fold_target )
    return 0;

  SdsSourceStatement *branch = fold_block->last_action->source_statement;
  for ( SdsSourceUseRecord *definition = definition_item->first_use; definition; definition = definition->next )
  {
    if ( definition->alias_class && definition->alias_definition_count )
    {
      for ( SdsSourceUseRecord *use = branch->first_use; use; use = use->next )
      {
        if ( use->alias_class && chkalias(use->alias_class, definition->alias_class) )
          return 0;
      }
    }
    else if ( !definition->alias_class && definition->definition_count && definition->owner_identity != owner )
    {
      for ( SdsSourceUseRecord *use = branch->first_use; use; use = use->next )
      {
        if ( !use->alias_class && use->owner_identity == definition->owner_identity )
          return 0;
      }
    }
  }
  return !actions_between_have_kind2((int)definition_item, (int)branch);
}
