#include "compiler_abi.h"
#include "options_file.h"
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_unary_plus[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
SdsExpression *__cdecl make_unary_plus(SdsExpression *node);

SdsExpression *__cdecl make_unary_plus(SdsExpression *node)
{
  SdsTypeHeader target_type;
  SdsTypeHeader *type_header;
  SdsExpression *decayed_node;

  decayed_node = decay_operand(node);
  type_header = &decayed_node->type_header;
  target_type.kind_qualifiers = arithmetic_conversion_code(&decayed_node->type_header, &decayed_node->type_header);
  if ( target_type.kind_qualifiers )
  {
    target_type.derivation_count = 0;
    return backend_convert_expression_type(decayed_node, &target_type);
  }
  else if ( !compiler_options.dialect || !header_is_pointer(type_header) )
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_unary_plus);
    return make_int_constant(0);
  }
  return decayed_node;
}
