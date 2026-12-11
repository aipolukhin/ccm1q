/* 00466f95 peep_flush_pending_text (READ: prints DAT_004b88a8 (never written)) */
#include "ccm1q_raw.h"
extern char peep_pending_text __asm__("DAT_004b88a8");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int peep_flush_pending_text() __asm__("FUN_00466f95");

int peep_flush_pending_text()
{
  int result; // eax

  result = peep_pending_text;
  if ( peep_pending_text )
  {
    lib_fputs(&peep_pending_text, asm_output);
    result = check_output_stream((int)asm_output);
    peep_pending_text = 0;
  }
  return result;
}
