/* 00480152 cxx_emit_module_destructors (READ: IDA. Emits the queued static destruction expressions and marks the function as containing a call when needed.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsCompilerActionCandidate *add_scope_begin() __asm__("FUN_00409bb3");
extern SdsNameListBlock *cxx_static_destructor_list __asm__("DAT_004bc464");
extern void __cdecl cxx_rebind_initializer_symbols(SdsNodeCandidate *) __asm__("FUN_004805d8");
extern int function_call_count __asm__("DAT_004bd674");
extern BOOL __cdecl cxx_tree_has_function_call(SdsNodeCandidate *) __asm__("FUN_004804f1");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern SdsCompilerActionCandidate *add_scope_end() __asm__("FUN_00409bf6");
int __cdecl cxx_emit_module_destructors(int mode) __asm__("FUN_00480152");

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
      cxx_rebind_initializer_symbols((SdsNodeCandidate *)destructor_expression);
      if ( !function_call_count )
        function_call_count = cxx_tree_has_function_call((SdsNodeCandidate *)destructor_expression) != 0;
      add_statement_expression(destructor_expression);
    }
    destructor_block = destructor_block->next;
  }
  while ( previous_block->next );
  add_scope_end();
  return 0;
}
