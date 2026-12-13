#include "compiler_abi.h"
extern int __cdecl select_section(int);
extern int ccm_new_internal_name_id();
extern int __cdecl put_internal_label(unsigned int);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
extern FILE *asm_output;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern char str_012345678_7[];
extern char str_012345678_5[];
extern int __cdecl check_output_stream(int);
extern int __cdecl new_valued_label_symbol(int, int);
int __cdecl emit_aligned_label(int section, int alignment);

int __cdecl emit_aligned_label(int section, int alignment)
{
  int result;
  int label_id;

  select_section(section);
  label_id = ccm_new_internal_name_id();
  put_internal_label(label_id);
  if ( alignment != 1 )
  {
    lib_fputs(align_directive_text, asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(str_012345678_7[alignment], asm_output);
    else
      *asm_output->_ptr++ = str_012345678_5[alignment];
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  check_output_stream((int)asm_output);
  result = new_valued_label_symbol(label_id, 8);
  *(unsigned int *)(result + 8) |= 8u;
  return result;
}
