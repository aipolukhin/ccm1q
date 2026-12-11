/* Inverse of copy_orefs (004764a7), from its code: each cell of the source record's (+8)
   +0x1c list, in order, pushed on the record's +0x1c list (push_oref_pair: a new cell of
   its word), the value 0.  So the record's list now starts with one cell per source cell,
   their words the source's reversed, then the list before (*head_before);
   inv_copy_orefs: 1, 0 when the cells are not so, -1 past the buffer.  The cells' own
   shape is push_oref_pair's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
#define WORDS 65536
static unsigned int words[WORDS];
int inv_copy_orefs(const unsigned int *record, const unsigned int *source, int value, const unsigned int **head_before)
{
  const unsigned int *cell;
  int n = 0;
  if ( value )
    return 0;
  for ( cell = (const unsigned int *)((const unsigned int *)source[2])[7]; cell; cell = (const unsigned int *)cell[0] )
  {
    if ( n == WORDS )
      return -1;
    words[n++] = cell[1];
  }
  for ( cell = (const unsigned int *)record[7]; n; cell = (const unsigned int *)cell[0] )
    if ( !cell || cell[1] != words[--n] )
      return 0;
  *head_before = cell;
  return 1;
}
