/* Counts argument entries down the right spine of the original opcode-50 list. */
#include "compiler_abi.h"
#include "compiler_operators.h"
int __cdecl cxx_argument_tree_count(const SdsExpression *arguments);

int __cdecl cxx_argument_tree_count(const SdsExpression *arguments)
{
  if ( !arguments )
    return 0;
  int count = 1;
  while ( arguments && arguments->opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    ++count;
    arguments = (const SdsExpression *)arguments->high_word_or_right;
  }
  return count;
}
