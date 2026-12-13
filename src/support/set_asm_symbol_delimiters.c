#include "compiler_abi.h"
extern char default_asm_symbol_delimiters[];
extern char asm_symbol_close;
extern char asm_symbol_open;
extern char asm_symbol_escape;
extern size_t __cdecl lib_strlen(const char *Str);
int __cdecl set_asm_symbol_delimiters(char *text);

int __cdecl set_asm_symbol_delimiters(char *text)
{
  int result;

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
