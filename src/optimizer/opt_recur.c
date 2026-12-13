#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
#include "expression_evaluation.h"

enum { MAX_TAIL_CALL_FORMALS = 16 };

typedef struct SdsTailCallArgument {
  SdsSymbol *formal;
  SdsExpression *argument;
  SdsExpression *formal_read;
  SdsExpression *target;
  unsigned char through_temporary;
} SdsTailCallArgument;

extern char has_inline_asm;
SdsExpression *make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern int current_function_symbol;
int ccm_same_expression(int, int);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
int ccm_template_error(char *Source);
extern char str_opt_recur_no_barg[];
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
SdsExpression *make_variable_node(int);
int count_expression_occurrences(SdsExpression *node, int);
SdsExpression *make_indirection(SdsExpression *);
SdsExpression *make_temporary(SdsTypeHeader *type_header);
SdsExpression *copy_expression_tree(unsigned int *);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *node);
SdsAction *add_svstk_push(int, int);
void reset_expression_rewrite_state(int);
SdsAction *bb_iexp_an(int, int, int);
SdsAction *add_svstk_pop(int, int);
int opt_recur(SdsSourceFlowBlock *flow_block, SdsAction *before_action, SdsExpression *call)
{
  SdsExpression *formal_variable_node;
  SdsExpression *formal_read_node;
  SdsExpression *argument_temporary;
  SdsExpression *effect_tree;
  SdsExpression *saved_assignment_value;
  SdsExpression *saved_assignment;
  SdsExpression *argument_target;
  SdsExpression *argument_assignment;
  SdsExpression *argument_value;
  SdsTypeHeader formal_type;
  int earlier;
  int index;
  SdsSymbol *formal_parameter_record;
  SdsSymbol *function_descriptor;
  SdsSymbol *cursor;
  SdsExpression *argument_effects;
  SdsTailCallArgument slots[MAX_TAIL_CALL_FORMALS];
  int formal_count;
  SdsExpression *argument_list;
  SdsTypeHeader callee_type;
  SdsExpression *callee;
  SdsExpression *own_function_value;

  if ( !compiler_options.eliminate_tail_recursion || has_inline_asm )
    return 0;
  if ( call->opcode == EXPR_CALL_NO_ARGUMENTS )
  {
    callee = (SdsExpression *)call->value_or_left;
    argument_list = 0;
  }
  else
  {
    callee = (SdsExpression *)call->high_word_or_right;
    argument_list = (SdsExpression *)call->value_or_left;
  }
  callee_type = callee->type_header;
  own_function_value = make_symbol_value((SdsDerivationEntry *)current_function_symbol, &callee_type, 0);
  if ( !ccm_same_expression((int)callee, (int)own_function_value) )
    return 0;
  if ( !argument_list )
    return 1;
  if ( argument_list->opcode == EXPR_COMMA )
  {
    argument_effects = (SdsExpression *)argument_list->high_word_or_right;
    argument_list = (SdsExpression *)argument_list->value_or_left;
  }
  else
  {
    argument_effects = 0;
  }
  if ( argument_list->opcode != EXPR_COMMA_KEEP_OPERANDS && argument_list->opcode != EXPR_PUSH_ARGUMENT )
    return 0;
  function_descriptor = (SdsSymbol *)ccm_function_descriptor(&function_type);
  if ( !function_descriptor )
    ccm_template_error(str_opt_recur_no_barg);
  cursor = function_descriptor;
  for ( formal_count = 0; ; ++formal_count )
  {
    formal_parameter_record = *next_parameter_record(&cursor, &cursor);
    if ( formal_parameter_record->record_class == SDS_SYMBOL_FORMAL_END || (formal_parameter_record->flags & 0x400) != 0 || formal_count >= MAX_TAIL_CALL_FORMALS )
      break;
    slots[formal_count].formal = cursor;
  }
  if ( formal_parameter_record->record_class != SDS_SYMBOL_FORMAL_END || (formal_parameter_record->formal_parameter_flags & SDS_FORMAL_VARIADIC) != 0 )
    return 0;
  for ( index = formal_count - 1; index >= 0; --index )
  {
    if ( index )
    {
      if ( argument_list->opcode != EXPR_COMMA_KEEP_OPERANDS )
        return 0;
      slots[index].argument = (SdsExpression *)argument_list->value_or_left;
      argument_list = (SdsExpression *)argument_list->high_word_or_right;
    }
    else
    {
      slots[0].argument = argument_list;
    }
    if ( slots[index].argument->opcode != EXPR_PUSH_ARGUMENT )
      return 0;
  }
  for ( index = 0; formal_count > index; ++index )
  {
    formal_variable_node = make_variable_node((int)slots[index].formal);
    for ( earlier = 0; index > earlier && !count_expression_occurrences(slots[earlier].argument, (int)formal_variable_node); ++earlier )
      ;
    formal_read_node = make_indirection(formal_variable_node);
    slots[index].formal_read = formal_read_node;
    if ( index == earlier && argument_effects && count_expression_occurrences(argument_effects, (int)formal_variable_node) )
      earlier = index + 1;
    if ( index == earlier )
    {
      slots[index].through_temporary = 0;
      slots[index].target = slots[index].formal_read;
    }
    else
    {
      formal_type = slots[index].formal_read->type_header;
      slots[index].through_temporary = 1;
      argument_temporary = make_temporary(&formal_type);
      slots[index].target = argument_temporary;
    }
  }
  for ( index = formal_count - 1; index >= 0; --index )
  {
    if ( slots[index].through_temporary )
      argument_target = copy_expression_tree((unsigned int *)slots[index].target);
    else
      argument_target = slots[index].target;
    argument_value = convert_argument_to_formal(argument_target, (SdsExpression *)slots[index].argument->value_or_left);
    argument_assignment = make_assignment(EXPR_ASSIGN, argument_target, argument_value);
    add_svstk_push((int)flow_block, (int)before_action);
    reset_expression_rewrite_state((int)argument_assignment);
    bb_iexp_an((int)flow_block, (int)before_action, (int)argument_assignment);
    add_svstk_pop((int)flow_block, (int)before_action);
  }
  for ( index = formal_count - 1; index >= 0; --index )
  {
    if ( slots[index].through_temporary )
    {
      saved_assignment_value = convert_argument_to_formal(slots[index].formal_read, slots[index].target);
      saved_assignment = make_assignment(EXPR_ASSIGN, slots[index].formal_read, saved_assignment_value);
      add_svstk_push((int)flow_block, (int)before_action);
      reset_expression_rewrite_state((int)saved_assignment);
      bb_iexp_an((int)flow_block, (int)before_action, (int)saved_assignment);
      add_svstk_pop((int)flow_block, (int)before_action);
    }
  }
  if ( argument_effects )
  {
    add_svstk_push((int)flow_block, (int)before_action);
    while ( argument_effects->opcode == EXPR_COMMA )
    {
      effect_tree = (SdsExpression *)argument_effects->value_or_left;
      argument_effects = (SdsExpression *)argument_effects->high_word_or_right;
      reset_expression_rewrite_state((int)effect_tree);
      bb_iexp_an((int)flow_block, (int)before_action, (int)effect_tree);
    }
    reset_expression_rewrite_state((int)argument_effects);
    bb_iexp_an((int)flow_block, (int)before_action, (int)argument_effects);
    add_svstk_pop((int)flow_block, (int)before_action);
  }
  return 1;
}
