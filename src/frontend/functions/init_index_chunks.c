#include "compiler_abi.h"
extern unsigned int __cdecl allocate_definition_index_chunk(int);
extern int ccm1q_index_chunks;
int __cdecl init_index_chunks(unsigned int entry_count, int flags_word, int minimum_word);

int __cdecl init_index_chunks(unsigned int entry_count, int flags_word, int minimum_word)
{
  int result;
  unsigned int *entry_words;
  unsigned short entry_at;
  int chunk;

  allocate_definition_index_chunk(&ccm1q_index_chunks);
  result = ccm1q_index_chunks;
  chunk = ccm1q_index_chunks;
  while ( entry_count )
  {
    if ( entry_count > 0x70 )
      *(unsigned short *)(chunk + 4) = 112;
    else
      *(unsigned short *)(chunk + 4) = entry_count;
    for ( entry_at = 0; *(unsigned short *)(chunk + 4) > (int)entry_at; ++entry_at )
    {
      entry_words = (unsigned int *)(chunk + 8 * entry_at + 120);
      *entry_words = minimum_word;
      entry_words[1] = flags_word;
      *(unsigned char *)(entry_at + chunk + 6) = 0;
    }
    entry_count -= *(unsigned short *)(chunk + 4);
    if ( entry_count )
    {
      allocate_definition_index_chunk(chunk);
      result = *(unsigned int *)chunk;
      chunk = *(unsigned int *)chunk;
    }
    else
    {
      result = chunk;
      *(unsigned int *)chunk = 0;
    }
  }
  return result;
}
