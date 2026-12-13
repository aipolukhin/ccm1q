#include "compiler_abi.h"
extern int pred_chunk_free_list;
extern unsigned int *__cdecl allocate_block28_3c(unsigned int *);
int new_pred_chunk();

int new_pred_chunk()
{
  int chunk_address;
  unsigned int *chunk;

  if ( pred_chunk_free_list )
  {
    chunk_address = pred_chunk_free_list;
    pred_chunk_free_list = *(unsigned int *)pred_chunk_free_list;
  }
  else
  {
    allocate_block28_3c(&chunk_address);
  }
  chunk = (unsigned int *)chunk_address;
  *(unsigned short *)(chunk_address + 4) = 0;
  *chunk = 0;
  return chunk_address;
}
