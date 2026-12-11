/* 0048f251 print_hex_word (READ: fprintf "%8.8lX") */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char str_empty_004b54a4[] __asm__("s_%8.8lX_004b54a4");
int __cdecl print_hex_word(FILE *stream, int number) __asm__("FUN_0048f251");

int __cdecl print_hex_word(FILE *stream, int number)
{
  return lib_fprintf(stream, str_empty_004b54a4, number);
}
