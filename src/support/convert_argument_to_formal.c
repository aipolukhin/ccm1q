#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_uncastenum[];
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
SdsExpression *__cdecl convert_argument_to_formal(unsigned int *formal, int argument_value);

SdsExpression *__cdecl convert_argument_to_formal(unsigned int *formal, int argument_value)
{
  SdsExpression *retyped;
  SdsTypeDescriptor *enum_descriptor;
  SdsSymbol *enumerator;
  SdsExpression *argument = (SdsExpression *)argument_value;
  int constant_value;
  unsigned int *converted_inner;
  SdsTypeHeader value_type;
  SdsTypeHeader formal_type;

  copy_words8(&formal_type, formal);
  copy_words8(&value_type, (unsigned int *)argument_value);
  if ( formal_type.derivation_count || (formal_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_ENUM || !ccm_header_is_integer(&value_type) )
    return (SdsExpression *)argument_value;
  if ( argument->opcode == EXPR_CONVERT )
  {
    converted_inner = (unsigned int *)argument->value_or_left;
    copy_words8(&value_type, converted_inner);
    if ( types_assignable(&formal_type, &value_type, 0) )
      return (SdsExpression *)converted_inner;
    return (SdsExpression *)argument_value;
  }
  if ( argument->opcode != EXPR_CONSTANT )
    return (SdsExpression *)argument_value;
  enum_descriptor = struct_descriptor(&formal_type);
  constant_value = argument->value_or_left;
  if ( enum_descriptor->record_class != SDS_SYMBOL_ENUM_TAG )
    ccm_template_error(str_uncastenum);
  for ( enumerator = enum_descriptor->first_member;
        enumerator && enumerator->record_class == SDS_SYMBOL_MEMBER && enumerator->signed_payload != constant_value;
        enumerator = enumerator->next )
    ;
  if ( !enumerator || enumerator->record_class != SDS_SYMBOL_MEMBER )
    return (SdsExpression *)argument_value;
  retyped = copy_expression_tree((unsigned int *)argument_value);
  copy_words8(retyped, &formal_type);
  return retyped;
}
