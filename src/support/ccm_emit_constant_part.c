#include "compiler_abi.h"
#include "template_output.h"

char *format_number(char *destination, unsigned int number, int is_signed);
size_t lib_strlen(const char *);
char *ccm_emit_constant_part(int number_bits)
{
  *asm_template_cursor++ = '{';
  format_number(asm_template_cursor, (unsigned int)number_bits, 0);
  asm_template_cursor += lib_strlen(asm_template_cursor);
  char *closing_brace = asm_template_cursor;
  *asm_template_cursor++ = '}';
  return closing_brace;
}
