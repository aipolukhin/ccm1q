#include "compiler_abi.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_empty_38[];
int __cdecl print_hex_word(FILE *stream, int number);

int __cdecl print_hex_word(FILE *stream, int number)
{
  return lib_fprintf(stream, str_empty_38, number);
}
