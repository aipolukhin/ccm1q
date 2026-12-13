/* Checks for an aggregate comma expression whose right operand dereferences a symbol with both temporary flags set. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *);
int __cdecl cxx_is_class_temporary(const SdsExpression *expression);

int __cdecl cxx_is_class_temporary(const SdsExpression *expression)
{
  if ( !is_struct_or_union_type(&expression->type_header) || expression->opcode != EXPR_COMMA )
    return 0;
  const SdsExpression *indirection = (const SdsExpression *)expression->high_word_or_right;
  if ( indirection->opcode != EXPR_INDIRECTION )
    return 0;
  const SdsExpression *symbol_expression = (const SdsExpression *)indirection->value_or_left;
  if ( symbol_expression->opcode != EXPR_VARIABLE )
    return 0;
  const SdsSymbol *symbol = (const SdsSymbol *)symbol_expression->value_or_left;
  return (symbol->flags & 0x108) == 0x108;
}
