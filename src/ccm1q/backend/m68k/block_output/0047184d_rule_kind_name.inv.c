/* Inverse of rule_kind_name (0047184d), from its code: the kinds '3'..'8', 'C'..'[' have
   names (DAT_004ad0fc.. strings; 'J', 'L' and 'M' one), another kind its hex_byte_text.  So
   a name gives the kinds whose name it is (strcmp), or a hex text's number (not a named
   kind).  Their number in kinds[]. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char kind_name_3[] __asm__("DAT_004ad0fc");
extern char kind_name_4[] __asm__("DAT_004ad100");
extern char kind_name_5[] __asm__("DAT_004ad104");
extern char kind_name_6[] __asm__("DAT_004ad108");
extern char kind_name_7[] __asm__("DAT_004ad10c");
extern char kind_name_8[] __asm__("DAT_004ad110");
extern char kind_name_C[] __asm__("DAT_004ad114");
extern char kind_name_D[] __asm__("DAT_004ad118");
extern char kind_name_E[] __asm__("DAT_004ad11c");
extern char kind_name_F[] __asm__("DAT_004ad120");
extern char kind_name_G[] __asm__("DAT_004ad124");
extern char kind_name_H[] __asm__("DAT_004ad154");
extern char kind_name_I[] __asm__("DAT_004ad158");
extern char kind_name_JLM[] __asm__("DAT_004ad15c");
extern char kind_name_K[] __asm__("DAT_004ad160");
extern char kind_name_P[] __asm__("DAT_004ad164");
extern char kind_name_Q[] __asm__("DAT_004ad150");
extern char kind_name_R[] __asm__("DAT_004ad14c");
extern char kind_name_S[] __asm__("DAT_004ad130");
extern char kind_name_T[] __asm__("DAT_004ad12c");
extern char kind_name_U[] __asm__("DAT_004ad128");
extern char kind_name_V[] __asm__("DAT_004ad134");
extern char kind_name_W[] __asm__("DAT_004ad138");
extern char kind_name_X[] __asm__("DAT_004ad13c");
extern char kind_name_Y[] __asm__("DAT_004ad140");
extern char kind_name_Z[] __asm__("DAT_004ad144");
extern char kind_name_bracket[] __asm__("DAT_004ad148");

int inv_rule_kind_name(const char *text, int *kinds, int max)
{
  const char *names[29] = {kind_name_3, kind_name_4, kind_name_5, kind_name_6, kind_name_7, kind_name_8, kind_name_C, kind_name_D, kind_name_E, kind_name_F,
                           kind_name_G, kind_name_H, kind_name_I, kind_name_JLM, kind_name_JLM, kind_name_JLM, kind_name_K, kind_name_P, kind_name_Q, kind_name_R,
                           kind_name_S, kind_name_T, kind_name_U, kind_name_V, kind_name_W, kind_name_X, kind_name_Y, kind_name_Z, kind_name_bracket};
  static const char codes[29] = "345678CDEFGHIJLMKPQRSTUVWXYZ[";
  int k, n = 0;
  unsigned int number;
  for ( k = 0; k < 29; ++k )
    if ( !strcmp(text, names[k]) && n < max )
      kinds[n++] = codes[k];
  if ( inv_hex_byte_text(text, &number) == (int)strlen(text) && !memchr(codes, (int)number, 29) && n < max )
    kinds[n++] = (int)number;
  return n;
}
