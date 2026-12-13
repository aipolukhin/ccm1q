#include "compiler_abi.h"
extern unsigned int *__cdecl allocate_block128(unsigned int *);
const void **__cdecl copy_block_list(unsigned int *list, int source, int copy_flag);

const void **__cdecl copy_block_list(unsigned int *list, int source, int copy_flag)
{
  const void **result;
  unsigned int *block;
  unsigned int *copy;
  const void **source_block;

  *list = 0;
  list[1] = 0;
  result = *(const void ***)(source + 4);
  for ( source_block = result; source_block; source_block = (const void **)*source_block )
  {
    allocate_block128(&block);
    copy = block;
    if ( copy_flag )
      ccm_copy_bytes_forward(copy, source_block, 0x80u);
    else
      copy[1] = 0;
    *copy = 0;
    if ( list[1] )
      *(unsigned int *)list[1] = block;
    else
      *list = block;
    list[1] = block;
    result = (const void **)*source_block;
  }
  return result;
}
