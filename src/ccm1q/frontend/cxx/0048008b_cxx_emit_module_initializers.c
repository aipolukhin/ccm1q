/* 0048008b cxx_emit_module_initializers (READ: IDA. Emits the queued static initialization expressions and marks the function as containing a call when needed.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsCompilerActionCandidate *add_scope_begin() __asm__("FUN_00409bb3");
extern unsigned int __cdecl place_new_label(int) __asm__("FUN_00454de0");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern void __cdecl cxx_rebind_initializer_symbols(SdsNodeCandidate *) __asm__("FUN_004805d8");
extern int function_call_count __asm__("DAT_004bd674");
extern BOOL __cdecl cxx_tree_has_function_call(SdsNodeCandidate *) __asm__("FUN_004804f1");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern SdsCompilerActionCandidate *add_scope_end() __asm__("FUN_00409bf6");
int __cdecl cxx_emit_module_initializers(int mode) __asm__("FUN_0048008b");

int __cdecl cxx_emit_module_initializers(int mode)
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
      cxx_rebind_initializer_symbols((SdsNodeCandidate *)initializer_expression);
      if ( !function_call_count )
        function_call_count = cxx_tree_has_function_call((SdsNodeCandidate *)initializer_expression) != 0;
      add_statement_expression(initializer_expression);
    }
    initializer_block = initializer_block->next;
  }
  while ( previous_block->next );
  add_scope_end();
  place_new_label(19);
  return 0;
}
