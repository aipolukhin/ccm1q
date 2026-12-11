/* Inverse of statement_binding (0045154a), from its code: the owner's first-list binding
   (+0x58, by +4) neither redirected (+0x20) nor with a related bitmap (+0x1c) lacking the
   statement in its statement bitmap (+0x2c); none: a new one (new_binding_at on the first
   list) with a new statement bitmap (bv_new of DAT_004bd648), its tie (+0x28) 0 and no
   related bitmap; then the statement set in it, the tie one more when it was not.  So a
   candidate before (the list's bindings: their redirects, ties, bitmaps' words) is a
   member when the code run on it leaves the state now (inv_statement_binding_member: the
   value the found or the new one, its statement bitmap before with the statement, its tie,
   the others as they were): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_statement_binding[32] __asm__("DAT_004a1ed0");

static int bit_of(const unsigned int *words, int count, unsigned int bit)
{
  return (int)(bit >> 5) < count && (words[bit >> 5] & bit_masks_statement_binding[bit & 31]);
}

/* the vector's words: those given with the bit set (or none: only the bit) */
static int words_with(const unsigned int *vector, const unsigned int *words, int count, unsigned int bit)
{
  const unsigned int *chunk;
  int k = 0;
  unsigned int w;
  for ( chunk = vector; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( w = 0; w < chunk[1]; ++w, ++k )
    {
      unsigned int expected = words && k < count ? words[k] : 0;
      if ( (int)(bit >> 5) == k )
        expected |= bit_masks_statement_binding[bit & 31];
      if ( chunk[2 + w] != expected )
        return 0;
    }
  return !words || k == count;
}

int inv_statement_binding_member(const unsigned char *owner, unsigned int index, const unsigned int *value, const InvBindingBefore *before, int count, const unsigned int *pool)
{
  const InvBindingBefore *found = 0;
  int k;
  for ( k = 0; k < count && !found; ++k )
  {
    const InvBindingBefore *b = &before[k];
    if ( b->redirect || (b->related_at >= 0 && !(b->statement_at >= 0 && bit_of(pool + b->statement_at, b->statement_words, index))) )
      continue;
    found = b;
  }
  if ( !found )
    return value && inv_new_binding_at_rewritten(owner, index, 1, value) && !value[7] && value[10] == 1 && words_with((const unsigned int *)value[11], 0, 0, index)
           && (const unsigned int *)value[1] == (count ? before[0].binding : 0);
  if ( value != found->binding || found->statement_at < 0 )
    return 0;
  if ( bit_of(pool + found->statement_at, found->statement_words, index) )
    return value[10] == found->tie && words_with((const unsigned int *)value[11], pool + found->statement_at, found->statement_words, index);
  return value[10] == found->tie + 1 && words_with((const unsigned int *)value[11], pool + found->statement_at, found->statement_words, index);
}
