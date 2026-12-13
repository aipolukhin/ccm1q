#include "compiler_abi.h"
extern char *__cdecl hex_byte_text(char *Buffer, int);
extern char second_hex_text_buffer[24];
char *__cdecl hex_text_slot_b(int number);

char *__cdecl hex_text_slot_b(int number)
{
  return hex_byte_text(second_hex_text_buffer, number);
}
