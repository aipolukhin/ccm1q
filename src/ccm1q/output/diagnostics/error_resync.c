#include "compiler_abi.h"
#include "options_file.h"
extern char compile_abort_reported;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_compile_aborted[];
extern void __cdecl __noreturn lib_longjmp(jmp_buf Buf, int Value);
extern jmp_buf compile_abort_jump;
extern int error_count;
extern int next_token();
int __cdecl error_resync(short resync_flags);

int __cdecl error_resync(short resync_flags)
{
  int result;

  result = compiler_options.continue_after_error_limit;
  if ( !compiler_options.continue_after_error_limit && error_count > 128 )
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
