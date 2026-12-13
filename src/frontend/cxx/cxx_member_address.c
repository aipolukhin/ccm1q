/* Builds an address expression for a class lvalue or both branches of a conditional lvalue. A temporary preserves the side effects of a shared address operand. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern void __cdecl make_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl cxx_is_class_conditional(const SdsExpression *);
extern int __cdecl make_temporary(SdsTypeHeader *);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *);
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern void __cdecl copy_words48(unsigned int *, const unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
extern int __cdecl has_side_effects(int);
extern int __cdecl cxx_note_addressed_symbol(SdsExpression *, int);
SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);

SdsExpression *__cdecl cxx_member_address(SdsExpression *expression)
{
  if ( expression->opcode == EXPR_INDIRECTION )
    return make_address_of_function((int)expression);

  SdsTypeHeader pointer_type;
  SdsExpression *address = cxx_find_indirection_operand(expression);
  if ( !address )
  {
    if ( !cxx_is_class_conditional(expression) )
      return make_address_of_function((int)expression);
    expression->high_word_or_right = (unsigned int)cxx_member_address((SdsExpression *)expression->high_word_or_right);
    expression->flags_or_third = (unsigned int)cxx_member_address((SdsExpression *)expression->flags_or_third);
    copy_words8((unsigned int *)&pointer_type, (const unsigned int *)&expression->type_header);
    make_pointer_type(&pointer_type, &expression->type_header);
    return expression;
  }

  make_pointer_type(&expression->type_header, &pointer_type);
  if ( has_side_effects((int)address) )
  {
    SdsExpression *temporary = (SdsExpression *)make_temporary(&pointer_type);
    SdsExpression *address_copy = (SdsExpression *)copy_expression_tree((unsigned int *)address);
    unsigned char *temporary_copy = (unsigned char *)copy_expression_tree((unsigned int *)temporary);
    SdsExpression *assignment = make_assignment(EXPR_ASSIGN, temporary_copy, address_copy);
    SdsExpression *sequence = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)assignment, (unsigned char *)temporary);
    /* Preserve the original node address for expressions that share it. */
    copy_words48((unsigned int *)address, (const unsigned int *)sequence);
    address = (SdsExpression *)copy_expression_tree((unsigned int *)temporary);
  }
  else
  {
    SdsExpression *address_copy = (SdsExpression *)copy_expression_tree((unsigned int *)address);
    address = backend_convert_expression_type(address_copy, &pointer_type);
  }
  if ( address->opcode == EXPR_VARIABLE || address->opcode == EXPR_SYMBOL || address->opcode == EXPR_PC_RELATIVE_SYMBOL )
    cxx_note_addressed_symbol(address, 0);
  return (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)expression, (unsigned char *)address);
}
