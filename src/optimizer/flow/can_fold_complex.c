#include "compiler_abi.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"
extern int __cdecl has_side_effects(int expression_address);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl statements_alias(int, unsigned int);
extern int __cdecl actions_between_have_kind2(int start_handle_address, int end_handle_address);
extern int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern int __cdecl count_flagged_nodes(SdsExpression *node, short);
extern int __cdecl ccm_same_expression(int, int);
extern int __cdecl count_expression_occurrences(int, int);
int __cdecl can_fold_complex(int exit_block_address, int definition_handle, int assignment_address, SdsTypeHeader **operand_out);

int __cdecl can_fold_complex(int exit_block_address, int definition_handle, int assignment_address, SdsTypeHeader **operand_out)
{
  const SdsBasicBlock *exit_block = (const SdsBasicBlock *)exit_block_address;
  SdsExpression *assignment = (SdsExpression *)assignment_address;
  SdsTypeHeader assignment_type;

  if ( has_side_effects(assignment->value_or_left) )
    return 0;
  copy_words8(&assignment_type, &assignment->type_header);
  /* A conditional exit must test the logical negation of the candidate operand. */
  if ( exit_block->branch_kind == SDS_BRANCH_CONDITIONAL )
  {
    *operand_out = *(SdsTypeHeader **)(exit_block_address + 48);
    if ( ((const SdsExpression *)*operand_out)->opcode == EXPR_LOGICAL_NOT )
    {
      *operand_out = (SdsTypeHeader *)((const SdsExpression *)*operand_out)->value_or_left;
      if ( ccm_same_expression((int)*operand_out, assignment->value_or_left) )
      {
        if ( same_type_class(*operand_out, &assignment_type) && !count_flagged_nodes((SdsExpression *)*operand_out, 48) )
          return !statements_alias(definition_handle, (int)exit_block->source_context) && !actions_between_have_kind2(definition_handle, (int)exit_block->source_context);
      }
      if ( assignment->opcode == EXPR_ASSIGN
        && ccm_same_expression((int)*operand_out, assignment->high_word_or_right)
        && !count_expression_occurrences(assignment->high_word_or_right, assignment->value_or_left)
        && same_type_class(*operand_out, &assignment_type) )
      {
        return !statements_alias(definition_handle, (int)exit_block->source_context) && !actions_between_have_kind2(definition_handle, (int)exit_block->source_context);
      }
    }
    return 0;
  }
  if ( exit_block->branch_kind != SDS_BRANCH_RETURN_VALUE )
    return 0;
  *operand_out = *(SdsTypeHeader **)(exit_block_address + 48);
  if ( (!ccm_same_expression((int)*operand_out, assignment->value_or_left)
     || !same_type_class(*operand_out, &assignment_type)
     || count_flagged_nodes((SdsExpression *)*operand_out, 48))
    && (assignment->opcode != EXPR_ASSIGN
     || !ccm_same_expression((int)*operand_out, assignment->high_word_or_right)
     || count_expression_occurrences(assignment->high_word_or_right, assignment->value_or_left)
     || !same_type_class(*operand_out, &assignment_type)) )
  {
    return 0;
  }
  return !statements_alias(definition_handle, (int)exit_block->source_context) && !actions_between_have_kind2(definition_handle, (int)exit_block->source_context);
}
