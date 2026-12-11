/* 00454fa5 emit_labelled_block (READ: put_label, ALIGN digit, the space directive and a size) */
#include "ccm1q_raw.h"
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *align_directive_text __asm__("PTR_s_ALIGN_004ae7ac");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char str_012345678_004a7bc8[] __asm__("s_012345678_004a7bc8");
extern char str_012345678_004a7bbc[] __asm__("s_012345678_004a7bbc");
extern char *ds_b_directive __asm__("PTR_DAT_004ae7b0");
extern int __cdecl put_number(unsigned int a1) __asm__("FUN_004546b6");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl emit_labelled_block(char *block_name, int alignment, unsigned int block_size) __asm__("FUN_00454fa5");

int __cdecl emit_labelled_block(char *block_name, int alignment, unsigned int block_size)
{
  put_label(block_name);
  if ( alignment != 1 )
  {
    lib_fputs(align_directive_text, asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(str_012345678_004a7bc8[alignment], asm_output);
    else
      *asm_output->_ptr++ = str_012345678_004a7bbc[alignment];
    if ( block_size )
    {
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(10, asm_output);
      else
        *asm_output->_ptr++ = 10;
    }
  }
  if ( block_size )
  {
    lib_fputs(ds_b_directive, asm_output);
    put_number(block_size);
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  return check_output_stream((int)asm_output);
}
