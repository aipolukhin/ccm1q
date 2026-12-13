/* Push the scope number and lookup floor onto the lexical scope stack. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

extern char __cdecl report_fatal_error(char *Source);
extern char str_blocks_nested_too_deep[];
extern SdsScopeEntry *scope_stack_top;
extern SdsScopeEntry scope_stack_limit;
short __cdecl push_scope_entry(short scope_number, short lookup_floor);

short __cdecl push_scope_entry(short scope_number, short lookup_floor)
{
    if (scope_stack_top == &scope_stack_limit)
        report_fatal_error(str_blocks_nested_too_deep);
    --scope_stack_top;
    scope_stack_top->scope_number = scope_number;
    scope_stack_top->lookup_floor = lookup_floor;
    return lookup_floor;
}
