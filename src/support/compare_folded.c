#include "compiler_abi.h"
int __cdecl compare_folded(unsigned char *left_text, char *right_text);

int __cdecl compare_folded(unsigned char *left_text, char *right_text)
{
  int right_folded;
  int left_folded;

  while ( 1 )
  {
    left_folded = (char)*left_text > 90 || (char)*left_text < 65 ? (char)*left_text : (char)*left_text + 32;
    right_folded = *right_text > 90 || *right_text < 65 ? *right_text : *right_text + 32;
    if ( left_folded != right_folded || !*left_text )
      break;
    ++left_text;
    ++right_text;
  }
  return left_folded - right_folded;
}
