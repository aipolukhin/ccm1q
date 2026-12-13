#include "compiler_abi.h"
extern char *hex_byte_text(char *Buffer, int);
extern char second_hex_text_buffer[24];
char *hex_text_slot_b(int number)
{
  return hex_byte_text(second_hex_text_buffer, number);
}
