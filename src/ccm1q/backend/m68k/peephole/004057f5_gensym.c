/* 004057f5 gensym (BINARY_PREFIX: strings gensym - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_gensym_0_label_index[] __asm__("s_gensym_-_0_label_index_004a1684");
extern _UNKNOWN gensym_text_end __asm__("DAT_004b70af");
_BYTE *__cdecl gensym(unsigned int number) __asm__("FUN_004057f5");

_BYTE *__cdecl gensym(unsigned int number)
{
  unsigned int rest; // [esp+Ch] [ebp-8h]
  _BYTE *digit_at; // [esp+10h] [ebp-4h]

  rest = number;
  if ( !number )
    ccm_template_error(str_gensym_0_label_index);
  digit_at = (char *)&gensym_text_end - 1;
  *((_BYTE *)&gensym_text_end - 1) = 0;
  while ( rest )
  {
    *--digit_at = (rest & 7) + 48;
    rest >>= 3;
  }
  if ( !*digit_at )
    *--digit_at = 48;
  return digit_at;
}
