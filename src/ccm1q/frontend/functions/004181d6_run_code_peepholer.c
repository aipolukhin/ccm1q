/* 004181d6 run_code_peepholer (READ: phase "%s() Code peepholer"; swaps to final_output, rewinds the temporary stream, peep, closes it) */
#include "ccm1q_raw.h"
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *final_output __asm__("DAT_004a26bc");
extern char ccm1q_output_pending __asm__("DAT_004a26c4");
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
extern FILE *ccm1q_active_stream __asm__("DAT_004a26b8");
extern int __cdecl lib_fseek(FILE *Stream, int Offset, int Origin) __asm__("_fseek");
extern int __cdecl peep(FILE *File) __asm__("FUN_004667cf");
extern int __cdecl stream_close_checked(FILE *Stream) __asm__("FUN_004913d0");
extern char keep_output_flag __asm__("DAT_004a26ac");
extern char *__cdecl ccm1q_make_output_name(const char *) __asm__("FUN_00491440");
extern char source_temporary_tag[] __asm__("DAT_004a27f4");
extern int __cdecl lib_unlink(const char *filename) __asm__("FUN_0049ec60");
int run_code_peepholer() __asm__("FUN_004181d6");

int run_code_peepholer()
{
  int result; // eax
  char *scratch_filename; // eax
  FILE *scratch_stream; // [esp+Ch] [ebp-4h]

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
    ccm1q_active_stream = nullptr;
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
