#include "compiler_abi.h"
extern int __cdecl select_section(int);
extern int __cdecl put_data_directive(int);
extern unsigned int __cdecl put_number(int);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
FILE *__cdecl emit_data_word(int section, int data_value, int data_size);

FILE *__cdecl emit_data_word(int section, int data_value, int data_size)
{
  FILE *result;

  select_section(section);
  put_data_directive(data_size);
  if ( data_size == 1 )
    data_value = (unsigned char)data_value;
  if ( data_size == 2 )
    data_value = (unsigned short)data_value;
  put_number(data_value);
  if ( --asm_output->_cnt < 0 )
  {
    return (FILE *)lib_flsbuf(10, asm_output);
  }
  else
  {
    *asm_output->_ptr = 10;
    result = asm_output;
    ++asm_output->_ptr;
  }
  return result;
}
