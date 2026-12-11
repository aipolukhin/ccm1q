/* 00449bc0 emit_data_word (READ: select_section, put_data_directive, the number (low bits by size)) */
#include "ccm1q_raw.h"
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int __cdecl put_data_directive(int a1) __asm__("FUN_0043e2d0");
extern _DWORD __cdecl put_number(int) __asm__("FUN_004546b6");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
FILE *__cdecl emit_data_word(int section, int data_value, int data_size) __asm__("FUN_00449bc0");

FILE *__cdecl emit_data_word(int section, int data_value, int data_size)
{
  FILE *result; // eax

  select_section(section);
  put_data_directive(data_size);
  if ( data_size == 1 )
    data_value = (unsigned __int8)data_value;
  if ( data_size == 2 )
    data_value = (unsigned __int16)data_value;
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
