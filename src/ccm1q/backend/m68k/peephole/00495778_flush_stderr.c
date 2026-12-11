/* 00495778 flush_stderr (READ: fflush of the runtime's stderr, then its hook) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fflush(FILE *Stream) __asm__("_fflush");
extern FILE error_output_file __asm__("DAT_004b60c0");
extern int (*ccm1q_ref_004b5ea8)(void) __asm__("DAT_004b5ea8");
int flush_stderr() __asm__("FUN_00495778");

int flush_stderr()
{
  int result; // eax

  result = lib_fflush(&error_output_file);
  if ( ccm1q_ref_004b5ea8 )
    return ccm1q_ref_004b5ea8();
  return result;
}
