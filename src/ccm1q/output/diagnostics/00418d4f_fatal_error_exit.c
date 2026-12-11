/* 00418d4f fatal_error_exit (READ: fatal_exit(1)) */
#include "ccm1q_raw.h"
extern void __cdecl __noreturn fatal_exit(int) __asm__("FUN_00417fbb");
void __noreturn fatal_error_exit() __asm__("FUN_00418d4f");

void __noreturn fatal_error_exit()
{
  fatal_exit(1);
}
