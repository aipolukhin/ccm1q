/* Emits the queued static destruction expressions and marks the function as containing a call when needed. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsAction *add_scope_begin();
extern SdsNameListBlock *cxx_static_destructor_list;
extern void __cdecl cxx_rebind_initializer_symbols(SdsExpression *);
extern int function_call_count;
extern int __cdecl cxx_tree_has_function_call(SdsExpression *);
extern SdsAction *__cdecl add_statement_expression(int);
extern SdsAction *add_scope_end();
int __cdecl cxx_emit_module_destructors(int mode);

int __cdecl cxx_emit_module_destructors(int mode)
{
  (void)mode;
  SdsNameListBlock *destructor_block;
  int i;
  int destructor_expression;
  SdsNameListBlock *previous_block;

  add_scope_begin();
  destructor_block = cxx_static_destructor_list;
  do
  {
    previous_block = destructor_block;
    for ( i = destructor_block->count - 1; i >= 0; --i )
    {
      destructor_expression = (int)destructor_block->records[i];
      cxx_rebind_initializer_symbols((SdsExpression *)destructor_expression);
      if ( !function_call_count )
        function_call_count = cxx_tree_has_function_call((SdsExpression *)destructor_expression) != 0;
      add_statement_expression(destructor_expression);
    }
    destructor_block = destructor_block->next;
  }
  while ( previous_block->next );
  add_scope_end();
  return 0;
}
