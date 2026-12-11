/* Inverse of is_mem_exit (004541a1), from its code: by the block's end kind, whether a
   successor lacks the flag 0x400 (+4: the fall-through for 1, the target for 2/4/6/7, either
   for 3, the target or a case for 5; kind 0 and no fall-through the template error).  So the
   value is read by the same rule (inv_is_mem_exit_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int open_block(const unsigned int *block)
{
  return !(((const unsigned char *)block)[5] & 4);
}

int inv_is_mem_exit_holds(const unsigned char *block, int value)
{
  const unsigned int *target = *(const unsigned int *const *)(block + 40), *next = *(const unsigned int *const *)block, *chunk;
  int in = 0, j;
  switch ( block[36] )
  {
    case 0: return -1;
    case 1: if ( !next ) return -1; in = open_block(next); break;
    case 2: case 4: case 6: case 7: in = open_block(target); break;
    case 3: in = open_block(target) || (next && open_block(next)); break;
    case 5:
      in = open_block(target);
      for ( chunk = *(const unsigned int *const *)(*(const unsigned char *const *)(block + 52) + 4); !in && chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < (int)chunk[1] && !in; ++j )
          in = open_block((const unsigned int *)chunk[2 * j + 3]);
      break;
  }
  return in == (value != 0);
}
