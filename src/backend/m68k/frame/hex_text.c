#include "hex_format.h"

char *hex_text(unsigned int number)
{
  char *digit_at;

  for ( digit_at = hex_digits(number, 8); *digit_at == '0'; ++digit_at )
    ;
  if ( !*digit_at )
    --digit_at;
  return digit_at;
}
