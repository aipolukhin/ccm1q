/* Inverse of merge_record_binding (00451317), from its code: the owner's first-list binding
   (+0x58, by +4) not redirected (+0x20) and either holding the statement (+0x2c) or with
   a related bitmap (+0x1c) meeting the incoming records (bv_is_and_null); found: its
   related bitmap (made when missing) or-ed with the incoming, each later binding not
   redirected whose related bitmap meets them merged into it (statements and related or-ed
   in, ties added, redirected to it, flag 1); none: a new one (new_binding_at on the first
   list) with a new statement bitmap, tie 0 and the incoming records copied; then the
   statement set, the tie one more when it was not.  So a candidate before (the list's
   bindings: redirects, ties, flags, bitmaps' words) is a member when the code run on it
   leaves the state now (inv_merge_record_binding_member): 1, or 0 (-1 past the model). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_merge_record[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int statements[WORDS], related[WORDS], incoming_words[WORDS];

static unsigned int words_of(const unsigned int *vector)
{
  unsigned int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    n += vector[1];
  return n;
}

static void flatten(const unsigned int *vector, unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    memcpy(flat, vector + 2, 4 * vector[1]);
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

static int meets(const unsigned int *a, const unsigned int *b, int count)
{
  int k;
  for ( k = 0; k < count; ++k )
    if ( a[k] & b[k] )
      return 1;
  return 0;
}

static int bit_of(const unsigned int *words, int count, unsigned int bit)
{
  return (int)(bit >> 5) < count && (words[bit >> 5] & bit_masks_merge_record[bit & 31]);
}

int inv_merge_record_binding_member(const unsigned char *owner, unsigned int index, const unsigned int *incoming, const unsigned int *value, const InvBindingBefore *before, int count,
                                    const unsigned int *pool)
{
  int k, f = -1, n_in = (int)words_of(incoming), n_st, n_rel, j, w;
  unsigned int tie;
  if ( n_in > WORDS )
    return -1;
  flatten(incoming, incoming_words);
  for ( k = 0; k < count && f < 0; ++k )
  {
    const InvBindingBefore *b = &before[k];
    int has = b->statement_at >= 0 && bit_of(pool + b->statement_at, b->statement_words, index);
    int meet = b->related_at >= 0 && b->related_words == n_in && meets(pool + b->related_at, incoming_words, n_in);
    if ( b->redirect || (!meet && !has) )
      continue;
    f = k;
  }
  if ( f < 0 )
  {
    /* a new one: the statement alone, the incoming copied, tie 1 */
    if ( !value || !inv_new_binding_at_rewritten(owner, index, 1, value) || value[10] != 1 || (const unsigned int *)value[1] != (count ? before[0].binding : 0) )
      return 0;
    n_st = (int)words_of((const unsigned int *)value[11]);
    if ( n_st > WORDS )
      return -1;
    memset(statements, 0, 4u * (unsigned int)n_st);
    if ( (int)(index >> 5) < n_st )
      statements[index >> 5] |= bit_masks_merge_record[index & 31];
    return equal((const unsigned int *)value[11], statements, n_st) && equal((const unsigned int *)value[7], incoming_words, n_in);
  }
  if ( value != before[f].binding || before[f].statement_at < 0 )
    return 0;
  n_st = before[f].statement_words, n_rel = before[f].related_at >= 0 ? before[f].related_words : n_in;
  if ( n_st > WORDS || n_rel > WORDS || n_rel != n_in )
    return -1;
  memcpy(statements, pool + before[f].statement_at, 4u * (unsigned int)n_st);
  if ( before[f].related_at >= 0 )
    memcpy(related, pool + before[f].related_at, 4u * (unsigned int)n_rel);
  else
    memset(related, 0, 4u * (unsigned int)n_rel);
  for ( w = 0; w < n_rel; ++w )
    related[w] |= incoming_words[w];
  tie = before[f].tie;
  /* the later ones meeting the incoming merged */
  for ( j = f + 1; j < count; ++j )
  {
    const InvBindingBefore *b = &before[j];
    const unsigned int *x = b->binding;
    if ( !b->redirect && b->related_at >= 0 && b->related_words == n_in && meets(incoming_words, pool + b->related_at, n_in) )
    {
      if ( b->statement_at < 0 || b->statement_words != n_st )
        return -1;
      for ( w = 0; w < n_st; ++w )
        statements[w] |= pool[b->statement_at + w];
      for ( w = 0; w < n_rel; ++w )
        related[w] |= pool[b->related_at + w];
      tie += b->tie;
      if ( (const unsigned int *)x[8] != value || !(((const unsigned char *)x)[0x30] & 1) )
        return 0;
    }
    else if ( x[8] != b->redirect || x[10] != b->tie )
      return 0;
  }
  if ( !bit_of(statements, n_st, index) )
    statements[index >> 5] |= bit_masks_merge_record[index & 31], ++tie;
  return value[10] == tie && equal((const unsigned int *)value[11], statements, n_st) && equal((const unsigned int *)value[7], related, n_rel);
}
