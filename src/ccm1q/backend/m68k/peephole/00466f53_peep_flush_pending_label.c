/* 00466f53 peep_flush_pending_label (READ: prints the pending label buffer) */
#include "ccm1q_raw.h"
extern char peep_pending_label __asm__("DAT_004b89a8");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int peep_flush_pending_label() __asm__("FUN_00466f53");

int peep_flush_pending_label()
{
  int result; // eax

  result = peep_pending_label;
  if ( peep_pending_label )
  {
    lib_fputs(&peep_pending_label, asm_output);
    result = check_output_stream((int)asm_output);
    peep_pending_label = 0;
  }
  return result;
}
