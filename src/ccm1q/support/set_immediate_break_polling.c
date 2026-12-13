#include "compiler_abi.h"

extern char poll_hook_immediate;
int __cdecl set_immediate_break_polling(int enabled);

int __cdecl set_immediate_break_polling(int enabled)
{
    int previous = poll_hook_immediate;
    poll_hook_immediate = enabled != 0;
    return previous;
}
