/* Inverse of operator_name (00471a88), from its code: opcodes 16..30's names (DAT_004ad168..
   strings; 18 by the third argument: DAT_004ad178 or DAT_004ad17c), another opcode its
   hex_byte_text.  So a name gives the opcodes (and for 18 the third argument's being): the
   table's entries equal to it (strcmp), or the number of a hex text (not a named opcode).
   Their number in opcodes[] (thirds[]: -1 any, 0, 1). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char name_16[] __asm__("DAT_004ad170");
extern char name_17[] __asm__("DAT_004ad180");
extern char name_18_third[] __asm__("DAT_004ad178");
extern char name_18[] __asm__("DAT_004ad17c");
extern char name_19[] __asm__("DAT_004ad168");
extern char name_20[] __asm__("DAT_004ad16c");
extern char name_25[] __asm__("s_ECAST_004ad188");
extern char name_28[] __asm__("DAT_004ad174");
extern char name_29[] __asm__("DAT_004ad184");
extern char name_30[] __asm__("s_ECASTEQ_004ad190");

int inv_operator_name(const char *text, int *opcodes, int *thirds, int max)
{
  const char *names[10] = {name_16, name_17, name_18_third, name_18, name_19, name_20, name_25, name_28, name_29, name_30};
  static const int codes[10] = {16, 17, 18, 18, 19, 20, 25, 28, 29, 30}, third[10] = {-1, -1, 1, 0, -1, -1, -1, -1, -1, -1};
  int k, n = 0;
  unsigned int number;
  for ( k = 0; k < 10; ++k )
    if ( !strcmp(text, names[k]) && n < max )
      opcodes[n] = codes[k], thirds[n] = third[k], ++n;
  if ( inv_hex_byte_text(text, &number) == (int)strlen(text) )
  {
    int named = 0;
    for ( k = 0; k < 10; ++k )
      named |= (int)number == codes[k];
    if ( !named && n < max )
      opcodes[n] = (int)number, thirds[n] = -1, ++n;
  }
  return n;
}
