#include "compiler_abi.h"
int __cdecl add_type_base_word(int header, int words, short bits, int base_word);

int __cdecl add_type_base_word(int header, int words, short bits, int base_word)
{
  int low_words;
  int high_words;
  int high_mode;
  int low_mode;

  *(unsigned short *)(header + 10) |= bits;
  if ( (bits & 0xFu) >= 9 && (bits & 0xFu) <= 0xC || (*(unsigned short *)(header + 10) & 0x4000) != 0 )
  {
    if ( *(unsigned char *)(header + 2) >= 0x40u )
      return 0;
    if ( base_word || (*(unsigned short *)(header + 10) & 0x4000) != 0 )
      *(unsigned int *)(words + 4 * (unsigned char)(*(unsigned char *)(header + 2))++) = base_word;
  }
  else
  {
    low_mode = CCM1Q_HIGH_U8(*(unsigned short *)(header + 10)) & 7;
    high_mode = (*(unsigned short *)(header + 10) >> 11) & 7;
    if ( high_mode == 2 || high_mode == 3 )
    {
      high_words = 1;
    }
    else if ( high_mode == 1 )
    {
      high_words = 2;
    }
    else
    {
      high_words = 0;
    }
    if ( high_words )
    {
      if ( !*(unsigned int *)(words + 4 * *(unsigned char *)(header + 2) - 4) )
      {
        --*(unsigned char *)(header + 2);
        high_mode = 0;
      }
    }
    else
    {
      high_mode = 0;
    }
    if ( !high_mode )
    {
      if ( low_mode == 2 || low_mode == 3 )
      {
        low_words = 1;
      }
      else if ( low_mode == 1 )
      {
        low_words = 2;
      }
      else
      {
        low_words = 0;
      }
      if ( low_words && !*(unsigned int *)(words + 4 * *(unsigned char *)(header + 2) - 4) )
        --*(unsigned char *)(header + 2);
    }
  }
  return 1;
}
