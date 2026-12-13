#include "compiler_abi.h"
extern int __cdecl put_data_directive(int);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char ccm1q_ref_a0_3[];
extern FILE *asm_output;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern int __cdecl put_number(signed int);
extern char ccm1q_ref_a0_4[];
extern int __cdecl check_output_stream(int);
int __cdecl emit_bit_field_fill(signed int fill_count);

int __cdecl emit_bit_field_fill(signed int fill_count)
{
  if ( fill_count )
  {
    if ( fill_count == 1 )
    {
      put_data_directive(1);
      lib_fputs(ccm1q_ref_a0_3, asm_output);
    }
    else
    {
      put_data_directive(1);
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(91, asm_output);
      else
        *asm_output->_ptr++ = 91;
      put_number(fill_count);
      lib_fputs(ccm1q_ref_a0_4, asm_output);
    }
  }
  return check_output_stream((int)asm_output);
}
