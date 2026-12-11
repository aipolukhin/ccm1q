/* 00496a1f. Fetch the next raw byte from the CRT console reader. */
#include "ccm1q_raw.h"
extern int lib_getch(void) __asm__("FUN_00499150");
int read_console_input_byte(void) __asm__("FUN_00496a1f");

int read_console_input_byte(void)
{
    return lib_getch();
}
