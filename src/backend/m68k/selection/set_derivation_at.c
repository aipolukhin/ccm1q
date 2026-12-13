#include "compiler_abi.h"
int __cdecl set_derivation_at(int header, int entry, int kind, int payload);

int __cdecl set_derivation_at(int header, int entry, int kind, int payload)
{
  unsigned int *entry_words;

  entry_words = (unsigned int *)(8 * entry + 8 * *(short *)(header + 2) + *(unsigned int *)(header + 4));
  *entry_words = kind;
  entry_words[1] = payload;
  return payload;
}
