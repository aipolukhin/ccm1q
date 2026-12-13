#include "compiler_abi.h"
extern int __cdecl put_label(char *Buffer);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
extern FILE *asm_output;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern char block_alignment_flush_digits[];
extern char block_alignment_digits[];
extern char *ds_b_directive;
extern int __cdecl put_number(unsigned int);
extern int __cdecl check_output_stream(int);
int __cdecl emit_labelled_block(char *block_name, int alignment, unsigned int block_size);

int __cdecl emit_labelled_block(char *block_name, int alignment, unsigned int block_size)
{
  put_label(block_name);
  if ( alignment != 1 )
  {
    lib_fputs(align_directive_text, asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(block_alignment_flush_digits[alignment], asm_output);
    else
      *asm_output->_ptr++ = block_alignment_digits[alignment];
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
