/* 0048e4fb changes when record_break_signal calls the pending hook. */
#include "ccm1q_raw.h"

extern char poll_hook_immediate __asm__("DAT_004bb908");
int __cdecl set_immediate_break_polling(int enabled) __asm__("FUN_0048e4fb");

int __cdecl set_immediate_break_polling(int enabled)
{
    int previous = poll_hook_immediate;
    poll_hook_immediate = enabled != 0;
    return previous;
}
