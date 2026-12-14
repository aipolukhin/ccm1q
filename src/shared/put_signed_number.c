#include "compiler_abi.h"
#include "assembly_output.h"
#include "driver_streams.h"

char *format_number(char *Destination, unsigned int, int);
int lib_fputs(const char *Buffer, FILE *Stream);
void put_signed_number(int number)
{
  char number_text[20];

  format_number(number_text, (unsigned int)number, 1);
  lib_fputs(number_text, asm_output);
  check_stream_error(asm_output);
}
