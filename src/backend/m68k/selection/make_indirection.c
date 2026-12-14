#include "compiler_abi.h"
#include "expression_operands.h"
#include "options_file.h"
#include "type_queries.h"

void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int ccm_raw_template_message(char *message);
extern char str_cannot_access_zero_sized_object[];
int make_int_constant(int value);
int sizeof_units(SdsTypeHeader *type_header);
extern char str_need_pointer_operand_for_o_3[];

SdsExpression *make_indirection(void *record)
{
  SdsExpression *pointer = decay_operand(record);
  if (!header_is_pointer(&pointer->type_header)) {
    ccm_raw_template_message(str_need_pointer_operand_for_o_3);
    return (SdsExpression *)make_int_constant(0);
  }

  SdsTypeHeader pointee_type;
  ccm_header_base_step(&pointer->type_header, &pointee_type);
  if (ccm_derivation_kind(&pointee_type) ||
      (compiler_options.dialect && is_struct_or_union_type(&pointee_type)) ||
      sizeof_units(&pointee_type))
    return make_unary_node(EXPR_INDIRECTION, pointer, &pointee_type);

  ccm_raw_template_message(str_cannot_access_zero_sized_object);
  return (SdsExpression *)make_int_constant(0);
}
