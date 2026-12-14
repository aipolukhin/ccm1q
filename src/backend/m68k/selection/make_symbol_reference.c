#include "expression_operands.h"
#include "options_file.h"
#include "type_queries.h"

int header_is_function(SdsTypeHeader *type_header);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
SdsExpression *backend_copy_expression_node(const void *source);
SdsExpression *make_addition_expression(SdsExpression *left, SdsExpression *right);
extern SdsExpression second_frame_base_node;
extern SdsExpression base_register_node;
extern char second_frame_used;
extern char third_frame_used;

SdsExpression *make_symbol_reference(SdsSymbol *symbol, SdsTypeHeader *type_header, int clear_const)
{
  int is_function = header_is_function(type_header);
  int is_const = ccm_qualifier_test(type_header, CCM1Q_TYPE_CONST, 1u);
  const SdsExpression *frame = 0;
  SdsExpression *reference;
  unsigned char opcode = EXPR_SYMBOL;

  if (clear_const)
    type_header->kind_qualifiers &= ~CCM1Q_TYPE_CONST;

  if (third_frame_used && !is_const && !is_function)
    frame = &base_register_node;
  else if (second_frame_used && is_const)
    frame = &second_frame_base_node;

  if (frame)
  {
    reference = make_symbol_node(symbol, type_header);
    return make_addition_expression(backend_copy_expression_node(frame), reference);
  }

  if ((compiler_options.pc_relative_functions && is_function) ||
      (compiler_options.pc_relative_constants && is_const) ||
      (compiler_options.pc_relative_writable_data && !is_const && !is_function))
    opcode = EXPR_PC_RELATIVE_SYMBOL;
  reference = make_symbol_node(symbol, type_header);
  reference->opcode = opcode;
  return reference;
}
