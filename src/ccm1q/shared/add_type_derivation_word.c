#include "compiler_abi.h"
extern int member_pointer_index;
int __cdecl add_type_derivation_word(int header, int words, int kind, int derivation_word);

int __cdecl add_type_derivation_word(int header, int words, int kind, int derivation_word)
{
  int words_taken;
  int low_mode;

  if ( kind == 2 || kind == 3 )
  {
    words_taken = 1;
  }
  else if ( kind == 1 )
  {
    words_taken = 2;
  }
  else
  {
    words_taken = 0;
  }
  low_mode = CCM1Q_HIGH_U8(*(unsigned short *)(header + 10)) & 7;
  if ( low_mode && ((*(unsigned short *)(header + 10) >> 11) & 7) != 0 )
  {
    if ( !words_taken )
      words_taken = 1;
    if ( words_taken + *(unsigned char *)(header + 2) >= 64 )
      return 0;
    *(unsigned short *)(header + 10) |= 0x4000u;
    *(unsigned int *)(words + 4 * (unsigned char)(*(unsigned char *)(header + 2))++) = derivation_word | (kind << 28);
    if ( words_taken > 1 )
      *(unsigned int *)(words + 4 * (unsigned char)(*(unsigned char *)(header + 2))++) = member_pointer_index | (kind << 28);
    *(unsigned int *)(words + 4 * *(unsigned char *)(header + 2)) = 0;
  }
  else
  {
    *(unsigned short *)(header + 10) |= (unsigned short)kind << (3 * (low_mode != 0) + 8);
    if ( words_taken )
    {
      *(unsigned int *)(words + 4 * (unsigned char)(*(unsigned char *)(header + 2))++) = derivation_word;
      if ( words_taken > 1 )
        *(unsigned int *)(words + 4 * (unsigned char)(*(unsigned char *)(header + 2))++) = member_pointer_index;
      *(unsigned int *)(words + 4 * *(unsigned char *)(header + 2)) = 0;
    }
  }
  return 1;
}
