/* Copies missing default argument expressions into the call and recreates their saved parameter scope. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern SdsNameListBlock *cxx_default_argument_fragments;
extern int default_argument_count;
extern SdsNameListBlock *cxx_default_argument_scope_markers;
extern int __cdecl cxx_copy_saved_argument_parameters(SdsSymbol *);
extern SdsExpression *__cdecl cxx_copy_saved_argument_tree(unsigned int *, SdsSymbol *, SdsSymbol **);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
SdsExpression *__cdecl cxx_append_default_call_arguments(SdsExpression *argument_tree, int formal_index, int formal_count, SdsTypeHeader *function_type);

SdsExpression *__cdecl cxx_append_default_call_arguments(
        SdsExpression *argument_tree,
        int formal_index,
        int formal_count,
        SdsTypeHeader *function_type)
{
  SdsSymbol **active_formals;
  SdsSymbol *saved_formals;
  int default_slot;
  unsigned int *saved_expression;
  SdsExpression *default_expression;
  SdsSymbol *cursor;

  cursor = cxx_find_formal_parameter(formal_index, function_type, 8u);
  while ( formal_index < formal_count )
  {
    default_slot = cursor->default_argument_slot;
    saved_expression = (unsigned int *)get_compiler_list_entry(cxx_default_argument_fragments, default_slot, default_argument_count, 0);
    saved_formals = (SdsSymbol *)get_compiler_list_entry(
                                        cxx_default_argument_scope_markers,
                                        default_slot,
                                        default_argument_count,
                                        0);
    active_formals = (SdsSymbol **)cxx_copy_saved_argument_parameters(saved_formals);
    default_expression = cxx_copy_saved_argument_tree(saved_expression, saved_formals, active_formals);
    if ( argument_tree )
      argument_tree = make_node(EXPR_COMMA_KEEP_OPERANDS, (unsigned int)argument_tree, (unsigned int)default_expression, default_expression);
    else
      argument_tree = default_expression;
    next_parameter_record(&cursor, &cursor);
    ++formal_index;
  }
  return argument_tree;
}
