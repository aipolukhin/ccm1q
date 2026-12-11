/* 00454a0d set_asm_symbol_delimiters (READ: the delimiters of a C symbol inside asm text (parse_asm_statement) from a text by its length: 0 the default "{}\\" again, 1 its character the open and the close, 2 the open and the close, 3 the open, the close and the escape; 1, or 0 for a longer text. Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern char default_asm_symbol_delimiters[] __asm__("DAT_004a7b90");
extern char asm_symbol_close __asm__("DAT_004a7b74");
extern char asm_symbol_open __asm__("DAT_004a7b6c");
extern char asm_symbol_escape __asm__("DAT_004a7b70");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
int __cdecl set_asm_symbol_delimiters(char *text) __asm__("FUN_00454a0d");

int __cdecl set_asm_symbol_delimiters(char *text)
{
  int result; // eax

  switch ( lib_strlen(text) )
  {
    case 0u:
      result = set_asm_symbol_delimiters(default_asm_symbol_delimiters);
      break;
    case 1u:
      asm_symbol_close = *text;
      asm_symbol_open = asm_symbol_close;
      result = 1;
      break;
    case 2u:
      asm_symbol_open = *text;
      asm_symbol_close = text[1];
      result = 1;
      break;
    case 3u:
      asm_symbol_open = *text;
      asm_symbol_close = text[1];
      asm_symbol_escape = text[2];
      result = 1;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
