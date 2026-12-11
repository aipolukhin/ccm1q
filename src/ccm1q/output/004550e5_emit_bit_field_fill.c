/* 004550e5 emit_bit_field_fill (READ: a fill of bytes: DAT_004a7bd4 for 1, "[" count DAT_004a7bd8) */
#include "ccm1q_raw.h"
extern int __cdecl put_data_directive(int) __asm__("FUN_0043e2d0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char ccm1q_ref_004a7bd4[] __asm__("DAT_004a7bd4");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern int __cdecl put_number(signed int) __asm__("FUN_004546b6");
extern char ccm1q_ref_004a7bd8[] __asm__("DAT_004a7bd8");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl emit_bit_field_fill(signed int fill_count) __asm__("FUN_004550e5");

int __cdecl emit_bit_field_fill(signed int fill_count)
{
  if ( fill_count )
  {
    if ( fill_count == 1 )
    {
      put_data_directive(1);
      lib_fputs(ccm1q_ref_004a7bd4, asm_output);
    }
    else
    {
      put_data_directive(1);
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(91, asm_output);
      else
        *asm_output->_ptr++ = 91;
      put_number(fill_count);
      lib_fputs(ccm1q_ref_004a7bd8, asm_output);
    }
  }
  return check_output_stream((int)asm_output);
}
