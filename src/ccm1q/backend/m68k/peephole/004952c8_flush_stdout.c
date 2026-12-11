/* 004952c8 flush_stdout (READ: fflush of the runtime's stdout (DAT_004b60a0, the dumps' stream), then its hook) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fflush(FILE *Stream) __asm__("_fflush");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern int (*ccm1q_ref_004b5e90)(void) __asm__("DAT_004b5e90");
int flush_stdout() __asm__("FUN_004952c8");

int flush_stdout()
{
  int result; // eax

  result = lib_fflush(&debug_output_file);
  if ( ccm1q_ref_004b5e90 )
    return ccm1q_ref_004b5e90();
  return result;
}
