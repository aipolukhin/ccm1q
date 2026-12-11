/* Inverse of add_acts (00450ddb), from its code: the owner's second-list head binding
   (+0x5c; none: a new one, new_binding_at on the second list) with its statement bitmap
   (+0x2c; none: bv_new of DAT_004bd648) given each statement's index (+0x18) from the
   first to the last (inclusive; none: to the end, by +4), its tie (+0x28) one more each,
   each statement's use of the owner (find_rewrite_use, not made) given it as its invariant
   binding (+0x18; one set: the template error).  So a candidate before (the head's tie and
   statement words, the uses' slots) is a member when the code run on it leaves the state
   now (inv_add_acts_member: the bitmap the words before with those indices, the tie, the
   uses' slots the binding): 1, or 0 (-1 past the model). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_add_acts[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int statements[WORDS];

static unsigned int words_of(const unsigned int *vector)
{
  unsigned int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    n += vector[1];
  return n;
}

static int equal(const unsigned int *vector, const unsigned int *flat, int count)
{
  const unsigned int *chunk;
  int k = 0;
  unsigned int w;
  for ( chunk = vector; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( w = 0; w < chunk[1]; ++w, ++k )
      if ( k >= count || chunk[2 + w] != flat[k] )
        return 0;
  return k == count;
}

int inv_add_acts_member(const unsigned char *owner, const unsigned int *first, const unsigned int *last, const InvBindingBefore *head_before, const unsigned int *pool,
                        const unsigned int *const *use_slots_before, int use_count)
{
  const unsigned int *binding = *(const unsigned int *const *)(owner + 0x5c), *statement, *end = last ? (const unsigned int *)last[1] : 0;
  unsigned int tie;
  int n, k = 0, u = 0;
  if ( !first )
    return !use_count;
  if ( !binding )
    return 0;
  if ( !head_before )
  {
    if ( !inv_new_binding_at_rewritten(owner, first[6], 0, binding) )
      return 0;
    tie = 0;
  }
  else if ( head_before->binding != binding )
    return 0;
  else
    tie = head_before->tie;
  if ( (n = (int)words_of((const unsigned int *)binding[11])) > WORDS )
    return -1;
  if ( head_before && head_before->statement_at >= 0 )
  {
    if ( head_before->statement_words != n )
      return 0;
    memcpy(statements, pool + head_before->statement_at, 4u * (unsigned int)n);
  }
  else
    memset(statements, 0, 4u * (unsigned int)n);
  for ( statement = first; statement && statement != end; statement = (const unsigned int *)statement[1], ++k )
  {
    const unsigned int *use;
    if ( (int)(statement[6] >> 5) >= n )
      return 0;
    statements[statement[6] >> 5] |= bit_masks_add_acts[statement[6] & 31], ++tie;
    for ( use = (const unsigned int *)statement[7]; use && (use[3] || (const unsigned char *)use[4] != owner); use = (const unsigned int *)use[0] )
      ;
    if ( use )
    {
      if ( u >= use_count || use_slots_before[u++] || (const unsigned int *)use[6] != binding )
        return 0;
    }
  }
  return u == use_count && binding[10] == tie && equal((const unsigned int *)binding[11], statements, n);
}
