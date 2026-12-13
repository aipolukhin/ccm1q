#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_gensym_0_label_index[];
extern char gensym_text_end;
unsigned char *__cdecl gensym(unsigned int number);

unsigned char *__cdecl gensym(unsigned int number)
{
  unsigned int rest;
  unsigned char *digit_at;

  rest = number;
  if ( !number )
    ccm_template_error(str_gensym_0_label_index);
  digit_at = (char *)&gensym_text_end - 1;
  *((unsigned char *)&gensym_text_end - 1) = 0;
  while ( rest )
  {
    *--digit_at = (rest & 7) + 48;
    rest >>= 3;
  }
  if ( !*digit_at )
    *--digit_at = 48;
  return digit_at;
}
