#include "compiler_abi.h"
extern char *format_number(char *Destination, unsigned int, int);
extern int lib_fputs(const char *Buffer, FILE *Stream);
extern FILE *asm_output;
extern int check_output_stream(int);
int put_signed_number(unsigned int number)
{
  char number_text[20];

  format_number(number_text, number, 1);
  lib_fputs(number_text, asm_output);
  return check_output_stream((int)asm_output);
}
