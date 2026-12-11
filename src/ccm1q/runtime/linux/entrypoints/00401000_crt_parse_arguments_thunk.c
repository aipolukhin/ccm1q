/* 00401000. Forward CRT startup to the command-line argument parser. */
#include "ccm1q_raw.h"
extern int lib_setargv(void) __asm__("___setargv__at_00496b10");
int crt_parse_arguments_thunk(void) __asm__("___setargv__at_00401000");

int crt_parse_arguments_thunk(void)
{
  return lib_setargv();
}
