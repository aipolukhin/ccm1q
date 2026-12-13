#include "compiler_abi.h"
extern char *__cdecl hex_digits(unsigned int, int);
char *__cdecl hex_text(unsigned int number);

char *__cdecl hex_text(unsigned int number)
{
  char *digit_at;

  for ( digit_at = hex_digits(number, 8); *digit_at == 48; ++digit_at )
    ;
  if ( !*digit_at )
    --digit_at;
  return digit_at;
}
