#include "compiler_abi.h"

extern char *template_output_cursor;
extern char *format_number(char *destination, unsigned int number, int is_signed);
extern size_t lib_strlen(const char *);
char *ccm_emit_constant_part(int number_bits)
{
  *template_output_cursor++ = '{';
  format_number(template_output_cursor, (unsigned int)number_bits, 0);
  template_output_cursor += lib_strlen(template_output_cursor);
  char *closing_brace = template_output_cursor;
  *template_output_cursor++ = '}';
  return closing_brace;
}
