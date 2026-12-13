#include "compiler_abi.h"
extern int pred_chunk_free_list;
unsigned int *__cdecl free_pred_chunk(unsigned int *chunk);

unsigned int *__cdecl free_pred_chunk(unsigned int *chunk)
{
  *chunk = pred_chunk_free_list;
  pred_chunk_free_list = (int)chunk;
  return chunk;
}
