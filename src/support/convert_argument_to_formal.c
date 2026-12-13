#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_evaluation.h"
#include "symbol_kinds.h"

int ccm_header_is_integer(SdsTypeHeader *type_header);
int types_assignable(unsigned int *, unsigned int *, int);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
int ccm_template_error(char *message);
extern char str_uncastenum[];
unsigned short *copy_expression_tree(unsigned int *expression);

SdsExpression *convert_argument_to_formal(const SdsExpression *formal, SdsExpression *argument)
{
  SdsTypeHeader formal_type = formal->type_header;
  SdsTypeHeader value_type = argument->type_header;
  if ( formal_type.derivation_count || (formal_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_ENUM
    || !ccm_header_is_integer(&value_type) )
    return argument;

  if ( argument->opcode == EXPR_CONVERT )
  {
    SdsExpression *original = (SdsExpression *)argument->value_or_left;
    value_type = original->type_header;
    if ( types_assignable((unsigned int *)&formal_type, (unsigned int *)&value_type, 0) )
      return original;
    return argument;
  }
  if ( argument->opcode != EXPR_CONSTANT )
    return argument;

  SdsTypeDescriptor *descriptor = struct_descriptor(&formal_type);
  int constant = (int)argument->value_or_left;
  if ( descriptor->record_class != SDS_SYMBOL_ENUM_TAG )
    ccm_template_error(str_uncastenum);
  for ( SdsSymbol *enumerator = descriptor->first_member; enumerator && enumerator->record_class == SDS_SYMBOL_MEMBER;
        enumerator = enumerator->next )
  {
    if ( enumerator->signed_payload == constant )
    {
      SdsExpression *retyped = (SdsExpression *)copy_expression_tree((unsigned int *)argument);
      retyped->type_header = formal_type;
      return retyped;
    }
  }
  return argument;
}
