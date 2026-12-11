/* 00417fbb fatal_exit (READ: an error counted when asked, then compiler_exit) */
#include "ccm1q_raw.h"
extern int error_count __asm__("DAT_004b58c4");
extern void __cdecl __noreturn compiler_exit(_DWORD) __asm__("FUN_00417fe0");
void __cdecl __noreturn fatal_exit(int count_error) __asm__("FUN_00417fbb");

void __cdecl __noreturn fatal_exit(int count_error)
{
  if ( count_error )
    ++error_count;
  compiler_exit(0);
}
