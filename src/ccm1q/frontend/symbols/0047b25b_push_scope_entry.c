/* 0047b25b. Push the scope number and lookup floor onto the lexical scope stack. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
extern char str_blocks_nested_too_deep[] __asm__("s_blocks_nested_too_deep_004ae478");
extern SdsScopeEntry *scope_stack_top __asm__("DAT_004bcc24");
extern SdsScopeEntry scope_stack_limit __asm__("DAT_004b9a68");
short __cdecl push_scope_entry(short scope_number, short lookup_floor) __asm__("FUN_0047b25b");

short __cdecl push_scope_entry(short scope_number, short lookup_floor)
{
    if (scope_stack_top == &scope_stack_limit)
        report_fatal_error(str_blocks_nested_too_deep);
    --scope_stack_top;
    scope_stack_top->scope_number = scope_number;
    scope_stack_top->lookup_floor = lookup_floor;
    return lookup_floor;
}
