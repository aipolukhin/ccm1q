/* Recognizes the indirection of a symbol named this with a matching type. */
#include "compiler_abi.h"
#include "compiler_operators.h"

int lib_strcmp(const char *Str1, const char *Str2);
extern char implicit_object_indirection_name[];
int types_assignable(SdsTypeHeader *, SdsTypeHeader *, int);
int cxx_is_this_indirection(int expression)
{
  const SdsExpression *node = (const SdsExpression *)expression;
  if (!node || node->opcode != EXPR_INDIRECTION)
    return 0;

  SdsTypeHeader dereferenced_type = node->type_header;
  const SdsExpression *address = (const SdsExpression *)node->value_or_left;
  if (address->opcode != EXPR_VARIABLE)
    return 0;

  SdsSymbol *symbol = (SdsSymbol *)address->value_or_left;
  return !lib_strcmp(symbol->name, implicit_object_indirection_name) &&
         types_assignable(&dereferenced_type, &symbol->type_header, 0);
}
