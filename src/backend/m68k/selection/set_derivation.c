#include "compiler_abi.h"
int __cdecl set_derivation(int header, int entry, int kind, int payload);

int __cdecl set_derivation(int header, int entry, int kind, int payload)
{
  unsigned int *entry_words;

  if ( *(short *)(header + 2) >= 0 )
  {
    entry_words = (unsigned int *)(8 * entry + 8 * *(short *)(header + 2) + *(unsigned int *)(header + 4));
  }
  else
  {
    if ( !entry )
    {
      *(unsigned short *)(header + 2) = -(short)kind;
      return -kind;
    }
    entry_words = (unsigned int *)(8 * entry - 8 + *(unsigned int *)(header + 4));
  }
  *entry_words = kind;
  entry_words[1] = payload;
  return payload;
}
