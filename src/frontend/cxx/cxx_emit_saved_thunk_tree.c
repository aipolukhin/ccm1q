/* Emits the saved adjustment expression in the synthesized function context. */
#include "compiler_abi.h"

SdsAction *add_scope_begin(void);
extern int function_call_count;
int cxx_tree_has_function_call(SdsExpression *);
extern SdsExpression *cxx_saved_adjustment_expression;
SdsAction *add_statement_expression(int);
SdsAction *add_scope_end(void);
int cxx_emit_saved_thunk_tree(int mode)
{
  (void)mode;
  add_scope_begin();
  function_call_count = cxx_tree_has_function_call(cxx_saved_adjustment_expression);
  add_statement_expression((int)cxx_saved_adjustment_expression);
  add_scope_end();
  return 0;
}
