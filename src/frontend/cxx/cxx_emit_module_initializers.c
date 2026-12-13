/* Emits the queued static initialization expressions and marks the function as containing a call when needed. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

SdsAction *add_scope_begin(void);
unsigned int place_new_label(int);
extern SdsNameListBlock *cxx_static_constructor_list;
void cxx_rebind_initializer_symbols(SdsExpression *);
extern int function_call_count;
int cxx_tree_has_function_call(SdsExpression *);
SdsAction *add_statement_expression(int);
SdsAction *add_scope_end(void);
int cxx_emit_module_initializers(int mode)
{
  (void)mode;
  SdsNameListBlock *initializer_block;
  int i;
  int initializer_expression;
  SdsNameListBlock *previous_block;

  add_scope_begin();
  place_new_label(18);
  initializer_block = cxx_static_constructor_list;
  do
  {
    previous_block = initializer_block;
    for ( i = 0; initializer_block->count > i; ++i )
    {
      initializer_expression = (int)initializer_block->records[i];
      cxx_rebind_initializer_symbols((SdsExpression *)initializer_expression);
      if ( !function_call_count )
        function_call_count = cxx_tree_has_function_call((SdsExpression *)initializer_expression) != 0;
      add_statement_expression(initializer_expression);
    }
    initializer_block = initializer_block->next;
  }
  while ( previous_block->next );
  add_scope_end();
  place_new_label(19);
  return 0;
}
