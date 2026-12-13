#include "compiler_abi.h"
extern char *__cdecl hex_byte_text(char *Buffer, int);
extern char third_hex_text_buffer[24];
char *__cdecl hex_text_slot_c(int number);

char *__cdecl hex_text_slot_c(int number)
{
  return hex_byte_text(third_hex_text_buffer, number);
}
