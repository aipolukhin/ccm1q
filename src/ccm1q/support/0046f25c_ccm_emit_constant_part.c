/* 0046f25c BINARY: append a braced unsigned constant to the template cursor. */
#include "ccm1q_raw.h"

extern char *template_output_cursor __asm__("DAT_004b9858");
extern char *__cdecl format_number(char *destination, unsigned int number, int is_signed) __asm__("FUN_0048f510");
extern size_t __cdecl lib_strlen(const char *) __asm__("_strlen");
char *__cdecl ccm_emit_constant_part(int number_bits) __asm__("FUN_0046f25c");

char *__cdecl ccm_emit_constant_part(int number_bits)
{
  *template_output_cursor++ = '{';
  format_number(template_output_cursor, (unsigned int)number_bits, 0);
  template_output_cursor += lib_strlen(template_output_cursor);
  char *closing_brace = template_output_cursor;
  *template_output_cursor++ = '}';
  return closing_brace;
}
