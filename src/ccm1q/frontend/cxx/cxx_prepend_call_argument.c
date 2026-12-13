/* Inserts an argument at the leading end of an opcode-50 argument chain. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_insea[];
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree);

SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree)
{
  unsigned int leading_argument;
  SdsExpression *prepended_pair;
  unsigned int leading_pair;

  if ( !argument_tree )
    return (SdsExpression *)new_argument;
  leading_argument = argument_tree;
  leading_pair = 0;
  while ( leading_argument && *(unsigned char *)(leading_argument + 10) == 50 )
  {
    leading_pair = leading_argument;
    leading_argument = *(unsigned int *)(leading_argument + 28);
  }
  if ( !leading_argument )
    ccm_template_error(str_insea);
  prepended_pair = make_node(EXPR_COMMA_KEEP_OPERANDS, new_argument, leading_argument, (unsigned int *)leading_argument);
  if ( !leading_pair )
    return prepended_pair;
  *(unsigned int *)(leading_pair + 28) = prepended_pair;
  return (SdsExpression *)argument_tree;
}
