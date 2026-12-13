/* Fetch the next raw byte from the CRT console reader. */
#include "compiler_abi.h"
extern int lib_getch(void);
int read_console_input_byte(void);

int read_console_input_byte(void)
{
    return lib_getch();
}
