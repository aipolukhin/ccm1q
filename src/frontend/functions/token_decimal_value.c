#include "compiler_abi.h"
extern int lib_mb_cur_max;
extern char *lib_pctype;
extern int __cdecl lib_isctype(int C, int Type);
extern char ccm_digit_values[256];
unsigned int __cdecl token_decimal_value(int token_address, unsigned int limit);

unsigned int __cdecl token_decimal_value(int token_address, unsigned int limit)
{
  int digit;
  unsigned int *continuation;
  unsigned int *next_continuation;
  unsigned char *text;
  unsigned int value;

  text = (unsigned char *)(token_address + 16);
  value = 0;
  next_continuation = *(unsigned int **)(token_address + 12);
  while ( 1 )
  {
    if ( !*text && !next_continuation )
      return value;
    if ( !*text )
    {
      continuation = next_continuation;
      next_continuation = (unsigned int *)*next_continuation;
      text = continuation + 1;
    }
    if ( (unsigned int)(char)*text >= 0x80 )
      break;
    if ( !(lib_mb_cur_max <= 1 ? *((unsigned short *)lib_pctype + (char)*text) & 4 : lib_isctype((char)*text, 4)) )
      break;
    digit = (unsigned int)(char)*text < 0xFF ? (unsigned char)ccm_digit_values[(char)*text] : 100;
    value = digit + 10 * value;
    if ( value > limit )
      break;
    ++text;
  }
  return 0;
}
