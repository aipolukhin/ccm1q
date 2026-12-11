/* 00480203 cxx_emit_virtual_cast_thunk (READ: IDA. Emit a generated virtual-cast thunk body, rebinding the queued expression and accounting for calls.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern int cxx_active_thunk_kind __asm__("DAT_004b9d1c");
extern SdsNominalRecordCandidate *cxx_active_thunk_original_method __asm__("DAT_004b9d14");
extern int function_call_count __asm__("DAT_004bd674");
extern SdsCompilerActionCandidate *add_scope_begin(void) __asm__("FUN_00409bb3");
extern SdsNodeCandidate *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeaderCandidate *type_header, int thunk_kind, int original_method) __asm__("FUN_0047f76e");
extern void __cdecl cxx_rebind_initializer_symbols(SdsNodeCandidate *expression) __asm__("FUN_004805d8");
extern BOOL __cdecl cxx_tree_has_function_call(SdsNodeCandidate *expression) __asm__("FUN_004804f1");
extern SdsCompilerActionCandidate *__cdecl add_statement_expression(int statement_tree) __asm__("FUN_00407ddb");
extern SdsCompilerActionCandidate *add_scope_end(void) __asm__("FUN_00409bf6");
int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags) __asm__("FUN_00480203");

int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags)
{
    (void)parse_flags;
    add_scope_begin();
    SdsNodeCandidate *expression = cxx_build_virtual_cast_thunk_body(&function_type, cxx_active_thunk_kind, (int)cxx_active_thunk_original_method);
    cxx_rebind_initializer_symbols(expression);
    function_call_count = cxx_tree_has_function_call(expression);
    add_statement_expression((int)expression);
    add_scope_end();
    return 0;
}
