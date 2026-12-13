#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
typedef struct SdsTailCallArgument SdsTailCallArgument;
#pragma pack(push, 4)
struct SdsTailCallArgument
{
  unsigned int formal_record;
  unsigned int formal_variable;
  unsigned int argument;
  unsigned int formal_read;
  unsigned int target;
  unsigned char through_temporary;
  unsigned char pad[3];
};
#pragma pack(pop)
extern char has_inline_asm;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern int current_function_symbol;
extern int __cdecl ccm_same_expression(int, int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
extern int __cdecl ccm_template_error(char *Source);
extern char str_opt_recur_no_barg[];
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsExpression *__cdecl make_variable_node(int);
extern int __cdecl count_expression_occurrences(SdsExpression *node, int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl convert_argument_to_formal(unsigned int *, int);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsAction *__cdecl add_svstk_push(int, int);
extern void __cdecl reset_expression_rewrite_state(int);
extern SdsAction *__cdecl bb_iexp_an(int, int, int);
extern SdsAction *__cdecl add_svstk_pop(int, int);
int __cdecl opt_recur(int flow_block, int flow_statement, int call_node);

int __cdecl opt_recur(int flow_block, int flow_statement, int call_node)
{
  SdsExpression *formal_variable_node;
  SdsExpression *formal_read_node;
  SdsExpression *argument_temporary;
  unsigned int effect_tree;
  SdsExpression *saved_assignment_value;
  SdsExpression *saved_assignment;
  SdsExpression *argument_target;
  SdsExpression *argument_assignment;
  SdsExpression *argument_value;
  SdsTypeHeader formal_type;
  int k;
  int j;
  SdsSymbol *formal_parameter_record;
  SdsSymbol *function_descriptor;
  SdsSymbol *cursor;
  SdsExpression *argument_effects;
  SdsTailCallArgument recursion_slots[16];
  int formal_count;
  unsigned int argument_list;
  SdsTypeHeader callee_type;
  unsigned int *callee_node;
  SdsExpression *own_function_value;

  if ( !compiler_options.eliminate_tail_recursion || has_inline_asm )
    return 0;
  if ( *(unsigned char *)(call_node + 10) == 31 )
  {
    callee_node = *(unsigned int **)(call_node + 28);
    argument_list = 0;
  }
  else
  {
    callee_node = *(unsigned int **)(call_node + 32);
    argument_list = *(unsigned int *)(call_node + 28);
  }
  copy_words8(&callee_type, callee_node);
  own_function_value = make_symbol_value((SdsDerivationEntry *)current_function_symbol, &callee_type, 0);
  if ( !ccm_same_expression((int)callee_node, (int)own_function_value) )
    return 0;
  if ( !argument_list )
    return 1;
  if ( *(unsigned char *)(argument_list + 10) == 49 )
  {
    argument_effects = *(SdsExpression **)(argument_list + 32);
    argument_list = *(unsigned int *)(argument_list + 28);
  }
  else
  {
    argument_effects = 0;
  }
  if ( *(unsigned char *)(argument_list + 10) != 50 && *(unsigned char *)(argument_list + 10) != 33 )
    return 0;
  function_descriptor = (SdsSymbol *)ccm_function_descriptor(&function_type);
  if ( !function_descriptor )
    ccm_template_error(str_opt_recur_no_barg);
  cursor = function_descriptor;
  for ( formal_count = 0; ; ++formal_count )
  {
    formal_parameter_record = *next_parameter_record(&cursor, &cursor);
    if ( formal_parameter_record->record_class == SDS_SYMBOL_FORMAL_END || (formal_parameter_record->flags & 0x400) != 0 || formal_count >= 16 )
      break;
    recursion_slots[formal_count].formal_record = (unsigned int)cursor;
  }
  if ( formal_parameter_record->record_class != SDS_SYMBOL_FORMAL_END || (formal_parameter_record->formal_parameter_flags & 1) != 0 )
    return 0;
  for ( j = formal_count - 1; j >= 0; --j )
  {
    if ( j )
    {
      if ( *(unsigned char *)(argument_list + 10) != 50 )
        return 0;
      recursion_slots[j].argument = *(unsigned int *)(argument_list + 28);
      argument_list = *(unsigned int *)(argument_list + 32);
    }
    else
    {
      recursion_slots[0].argument = argument_list;
    }
    if ( *(unsigned char *)(recursion_slots[j].argument + 10) != 33 )
      return 0;
  }
  for ( j = 0; formal_count > j; ++j )
  {
    formal_variable_node = make_variable_node(recursion_slots[j].formal_record);
    recursion_slots[j].formal_variable = (unsigned int)formal_variable_node;
    for ( k = 0; j > k && !count_expression_occurrences((SdsExpression *)recursion_slots[k].argument, recursion_slots[j].formal_variable); ++k )
      ;
    formal_read_node = make_indirection((SdsExpression *)recursion_slots[j].formal_variable);
    recursion_slots[j].formal_read = (unsigned int)formal_read_node;
    if ( j == k && argument_effects && count_expression_occurrences(argument_effects, recursion_slots[j].formal_variable) )
      k = j + 1;
    if ( j == k )
    {
      recursion_slots[j].through_temporary = 0;
      recursion_slots[j].target = recursion_slots[j].formal_read;
    }
    else
    {
      copy_words8(&formal_type, (unsigned int *)recursion_slots[j].formal_read);
      recursion_slots[j].through_temporary = 1;
      argument_temporary = make_temporary(&formal_type);
      recursion_slots[j].target = (unsigned int)argument_temporary;
    }
  }
  for ( j = formal_count - 1; j >= 0; --j )
  {
    if ( recursion_slots[j].through_temporary )
      argument_target = copy_expression_tree((unsigned int *)recursion_slots[j].target);
    else
      argument_target = (SdsExpression *)recursion_slots[j].target;
    argument_value = convert_argument_to_formal(argument_target, *(unsigned int *)(recursion_slots[j].argument + 28));
    argument_assignment = make_assignment(EXPR_ASSIGN, argument_target, argument_value);
    add_svstk_push(flow_block, flow_statement);
    reset_expression_rewrite_state((int)argument_assignment);
    bb_iexp_an(flow_block, flow_statement, (int)argument_assignment);
    add_svstk_pop(flow_block, flow_statement);
  }
  for ( j = formal_count - 1; j >= 0; --j )
  {
    if ( recursion_slots[j].through_temporary )
    {
      saved_assignment_value = convert_argument_to_formal((unsigned int *)recursion_slots[j].formal_read, recursion_slots[j].target);
      saved_assignment = make_assignment(EXPR_ASSIGN, (SdsExpression *)recursion_slots[j].formal_read, saved_assignment_value);
      add_svstk_push(flow_block, flow_statement);
      reset_expression_rewrite_state((int)saved_assignment);
      bb_iexp_an(flow_block, flow_statement, (int)saved_assignment);
      add_svstk_pop(flow_block, flow_statement);
    }
  }
  if ( argument_effects )
  {
    add_svstk_push(flow_block, flow_statement);
    while ( argument_effects->opcode == EXPR_COMMA )
    {
      effect_tree = argument_effects->value_or_left;
      argument_effects = (SdsExpression *)argument_effects->high_word_or_right;
      reset_expression_rewrite_state(effect_tree);
      bb_iexp_an(flow_block, flow_statement, effect_tree);
    }
    reset_expression_rewrite_state((int)argument_effects);
    bb_iexp_an(flow_block, flow_statement, (int)argument_effects);
    add_svstk_pop(flow_block, flow_statement);
  }
  return 1;
}
