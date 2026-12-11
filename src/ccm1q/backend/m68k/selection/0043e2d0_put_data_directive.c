/* 0043e2d0 put_data_directive (READ: DB/DW/DL directive for sizes 1/2/4 to asm_output) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *dc_b_directive __asm__("PTR_DAT_004ae7b4");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char *dc_w_directive __asm__("PTR_DAT_004ae7b8");
extern char *dc_l_directive __asm__("PTR_DAT_004ae7bc");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl put_data_directive(int size_bytes) __asm__("FUN_0043e2d0");

int __cdecl put_data_directive(int size_bytes)
{
  switch ( size_bytes )
  {
    case 1:
      lib_fputs(dc_b_directive, asm_output);
      break;
    case 2:
      lib_fputs(dc_w_directive, asm_output);
      break;
    case 4:
      lib_fputs(dc_l_directive, asm_output);
      break;
  }
  return check_output_stream((int)asm_output);
}
