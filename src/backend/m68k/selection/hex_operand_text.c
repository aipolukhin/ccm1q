/* Format hexadecimal operands in their assigned output buffers. */
#include "compiler_abi.h"
#include "listing_text.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_0x[];
extern char first_hex_text_buffer[24];
extern char second_hex_text_buffer[24];
extern char third_hex_text_buffer[24];

char *hex_byte_text(char *text, int number)
{
  lib_sprintf(text, str_0x, number);
  return text;
}

char *hex_text_slot_a(int number)
{
  return hex_byte_text(first_hex_text_buffer, number);
}

char *hex_text_slot_b(int number)
{
  return hex_byte_text(second_hex_text_buffer, number);
}

char *hex_text_slot_c(int number)
{
  return hex_byte_text(third_hex_text_buffer, number);
}
