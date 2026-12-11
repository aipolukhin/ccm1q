/* 00480a68 cxx_emit_saved_thunk_tree (READ: IDA. Emits the saved adjustment expression in the synthesized function context.) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate *add_scope_begin() __asm__("FUN_00409bb3");
extern int function_call_count __asm__("DAT_004bd674");
extern BOOL __cdecl cxx_tree_has_function_call(SdsNodeCandidate *) __asm__("FUN_004804f1");
extern SdsNodeCandidate *cxx_saved_adjustment_expression __asm__("DAT_004b9ce0");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int) __asm__("FUN_00407ddb");
extern SdsCompilerActionCandidate *add_scope_end() __asm__("FUN_00409bf6");
int __cdecl cxx_emit_saved_thunk_tree(int mode) __asm__("FUN_00480a68");

int __cdecl cxx_emit_saved_thunk_tree(int mode)
{
  (void)mode;
  add_scope_begin();
  function_call_count = cxx_tree_has_function_call(cxx_saved_adjustment_expression);
  add_statement_expression((int)cxx_saved_adjustment_expression);
  add_scope_end();
  return 0;
}
