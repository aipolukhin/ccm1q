/* 00418d64 error_resync (READ: above 128 errors (unless opt_3f) the compile aborts once ("compile aborted", longjmp); with flag 0x1000 the tokens are skipped up to ';', '}' or the end) */
#include "ccm1q_raw.h"
extern char opt_3f __asm__("DAT_004be67f");
extern char compile_abort_reported __asm__("DAT_004a2954");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_compile_aborted[] __asm__("s_compile_aborted_004a2958");
extern void __cdecl __noreturn lib_longjmp(jmp_buf Buf, int Value) __asm__("_longjmp");
extern jmp_buf compile_abort_jump __asm__("DAT_004be6c0");
extern int error_count __asm__("DAT_004b58c4");
extern int next_token() __asm__("FUN_0041a750");
int __cdecl error_resync(__int16 resync_flags) __asm__("FUN_00418d64");

int __cdecl error_resync(__int16 resync_flags)
{
  int result; // eax

  result = opt_3f;
  if ( !opt_3f && error_count > 128 )
  {
    result = compile_abort_reported;
    if ( !compile_abort_reported )
    {
      compile_abort_reported = 1;
      ccm_raw_template_message(str_compile_aborted);
      lib_longjmp(compile_abort_jump, 1);
    }
  }
  if ( (resync_flags & 0x1000) != 0 )
  {
    do
      result = next_token();
    while ( result != 63 && result != 32 && result != 40 );
  }
  return result;
}
