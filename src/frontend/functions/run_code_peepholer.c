#include "compiler_abi.h"
extern FILE *asm_output;
extern FILE *final_output;
extern char ccm1q_output_pending;
extern int __cdecl flush_stream(FILE *Stream);
extern FILE *ccm1q_active_stream;
extern int __cdecl lib_fseek(FILE *Stream, int Offset, int Origin);
extern int __cdecl peep(FILE *File);
extern int __cdecl stream_close_checked(FILE *Stream);
extern char keep_output_flag;
extern char *__cdecl ccm1q_make_output_name(const char *);
extern char source_temporary_tag[];
extern int __cdecl lib_unlink(const char *filename);
int run_code_peepholer();

int run_code_peepholer()
{
  int result;
  char *scratch_filename;
  FILE *scratch_stream;

  asm_output = final_output;
  if ( ccm1q_active_stream )
  {
    if ( ccm1q_output_pending )
    {
      ccm1q_output_pending = 0;
      flush_stream(ccm1q_active_stream);
      lib_fseek(ccm1q_active_stream, 0, 0);
      peep(ccm1q_active_stream);
    }
    scratch_stream = ccm1q_active_stream;
    ccm1q_active_stream = 0;
    stream_close_checked(scratch_stream);
  }
  result = keep_output_flag;
  if ( !keep_output_flag )
  {
    scratch_filename = ccm1q_make_output_name(source_temporary_tag);
    return lib_unlink(scratch_filename);
  }
  return result;
}
