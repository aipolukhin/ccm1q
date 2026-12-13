#include "compiler_abi.h"

extern char *ccm_output_cursor;
char *format_number(char *destination, unsigned int number, int is_signed);
size_t lib_strlen(const char *);
char *ccm_emit_constant_part(int number_bits)
{
  *ccm_output_cursor++ = '{';
  format_number(ccm_output_cursor, (unsigned int)number_bits, 0);
  ccm_output_cursor += lib_strlen(ccm_output_cursor);
  char *closing_brace = ccm_output_cursor;
  *ccm_output_cursor++ = '}';
  return closing_brace;
}
