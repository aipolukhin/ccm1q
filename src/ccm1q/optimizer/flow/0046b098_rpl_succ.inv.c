/* Inverse of rpl_succ (0046b098), from its code: a block's successor from replaced by to,
   by its branch marker (+0x24): 0 nothing, the value 0; 1 nothing, its next (+0) to (else
   the template error), 0; 2/4/6/7 its target (+0x28) from or to (else the error) made
   to, 1; 3 a target from made to, 1, else a next from made to (neither from nor to: the
   error), 0; 5 the target and every one of its table's targets (+0x34: chunks at +4, a
   count +4, targets every 8 bytes from +0xc) from made to (none from or to: the error),
   1; another nothing, 1.  (The template error does not return.)  So the slots (next,
   target, then the table's targets in order) after and the value give the slots before
   independently, by ways per slot (ways[]: 1 as now, 2 from before; 3 either), their
   number, or 0 when no state before gives them (inv_rpl_succ); a candidate's slots
   before are a member when the code run on them gives the slots now and the value
   (inv_rpl_succ_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

/* the slots of the block now (next, target, the table's targets): their number, -1 past max */
static int slots_of(const unsigned int *block, const unsigned int **slots, int max)
{
  const unsigned int *chunk;
  int n = 2, m;
  if ( max < 2 )
    return -1;
  slots[0] = block, slots[1] = block + 10;
  if ( ((const unsigned char *)block)[36] == 5 )
    for ( chunk = (const unsigned int *)((const unsigned int *)block[13])[1]; chunk; chunk = (const unsigned int *)chunk[0] )
      for ( m = 0; m < (int)chunk[1]; ++m )
        if ( n == max )
          return -1;
        else
          slots[n++] = chunk + 3 + 2 * m;
  return n;
}

static const unsigned int *slots[4096];

int inv_rpl_succ(const unsigned int *block, unsigned int from, unsigned int to, int value, int *ways, int max)
{
  int n = slots_of(block, slots, 4096), k, any = 0;
  if ( n < 0 || n > max )
    return -1;
  for ( k = 0; k < n; ++k )
    ways[k] = 1;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 0:
      return !value ? n : 0;
    case 1:
      return !value && block[0] == to ? n : 0;
    case 2: case 4: case 6: case 7:
      if ( value != 1 || block[10] != to )
        return 0;
      ways[1] = from == to ? 1 : 3;
      return n;
    case 3:
      if ( value == 1 )
      {
        if ( block[10] != to )
          return 0;
        ways[1] = 2;
        return n;
      }
      if ( value || block[10] == from || (block[0] != to && block[0] != from) || (block[0] == from && from != to) )
        return 0;
      ways[0] = from == to ? 1 : 3;
      return n;
    case 5:
      if ( value != 1 )
        return 0;
      for ( k = 1; k < n; ++k )
        if ( *slots[k] == to )
          ways[k] = from == to ? 1 : 3, any = 1;
        else if ( *slots[k] == from )
          return 0;
      return any ? n : 0;
    default:
      return value == 1 ? n : 0;
  }
}

int inv_rpl_succ_member(const unsigned int *block, unsigned int from, unsigned int to, int value, const unsigned int *before, int count)
{
  int n = slots_of(block, slots, 4096), k, v = 1, saw = 0;
  unsigned int after[2];
  if ( n != count )
    return 0;
  after[0] = before[0], after[1] = before[1];
  switch ( ((const unsigned char *)block)[36] )
  {
    case 0:
      v = 0;
      break;
    case 1:
      if ( before[0] != to )
        return 0;
      v = 0;
      break;
    case 2: case 4: case 6: case 7:
      if ( before[1] != from && before[1] != to )
        return 0;
      after[1] = to;
      break;
    case 3:
      if ( before[1] == from )
        after[1] = to;
      else if ( before[0] == from )
        after[0] = to, v = 0;
      else if ( before[0] != to )
        return 0;
      else
        v = 0;
      break;
    case 5:
      saw = before[1] == from || before[1] == to, after[1] = before[1] == from ? to : before[1];
      for ( k = 2; k < n; ++k )
      {
        unsigned int now = before[k] == from ? to : before[k];
        saw |= before[k] == from || before[k] == to;
        if ( *slots[k] != now )
          return 0;
      }
      if ( !saw )
        return 0;
      break;
  }
  if ( v != value || block[0] != after[0] || block[10] != after[1] )
    return 0;
  for ( k = 2; k < n && ((const unsigned char *)block)[36] != 5; ++k )
    if ( *slots[k] != before[k] )
      return 0;
  return 1;
}
