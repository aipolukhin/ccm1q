/* Emit a generated virtual-cast thunk body, rebinding the queued expression and accounting for calls. */
#include "compiler_abi.h"
extern SdsTypeHeader function_type;
extern int cxx_active_thunk_kind;
extern SdsSymbol *cxx_active_thunk_original_method;
extern int function_call_count;
extern SdsAction *add_scope_begin(void);
extern SdsExpression *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeader *type_header, int thunk_kind, int original_method);
extern void __cdecl cxx_rebind_initializer_symbols(SdsExpression *expression);
extern int __cdecl cxx_tree_has_function_call(SdsExpression *expression);
extern SdsAction *__cdecl add_statement_expression(int statement_tree);
extern SdsAction *add_scope_end(void);
int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags);

int __cdecl cxx_emit_virtual_cast_thunk(int parse_flags)
{
    (void)parse_flags;
    add_scope_begin();
    SdsExpression *expression = cxx_build_virtual_cast_thunk_body(&function_type, cxx_active_thunk_kind, (int)cxx_active_thunk_original_method);
    cxx_rebind_initializer_symbols(expression);
    function_call_count = cxx_tree_has_function_call(expression);
    add_statement_expression((int)expression);
    add_scope_end();
    return 0;
}
