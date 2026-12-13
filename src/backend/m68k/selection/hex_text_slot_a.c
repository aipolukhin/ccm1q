#include "compiler_abi.h"
extern char *hex_byte_text(char *Buffer, int);
extern char first_hex_text_buffer[24];
char *hex_text_slot_a(int number)
{
  return hex_byte_text(first_hex_text_buffer, number);
}
