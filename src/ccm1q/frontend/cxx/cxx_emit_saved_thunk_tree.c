/* Emits the saved adjustment expression in the synthesized function context. */
#include "compiler_abi.h"
extern SdsAction *add_scope_begin();
extern int function_call_count;
extern int __cdecl cxx_tree_has_function_call(SdsExpression *);
extern SdsExpression *cxx_saved_adjustment_expression;
extern SdsAction *__cdecl add_statement_expression(int);
extern SdsAction *add_scope_end();
int __cdecl cxx_emit_saved_thunk_tree(int mode);

int __cdecl cxx_emit_saved_thunk_tree(int mode)
{
  (void)mode;
  add_scope_begin();
  function_call_count = cxx_tree_has_function_call(cxx_saved_adjustment_expression);
  add_statement_expression((int)cxx_saved_adjustment_expression);
  add_scope_end();
  return 0;
}
