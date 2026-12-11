/* Inverse of note_use_multiplicity (00462618), from its code: with an owner identity, the use of it on the
   current handle (DAT_004b8790: find_rewrite_use, made when missing) set as the
   expression's (set_expression_use); without the flag, its multiplicity +0x24 one more and its phase word
   (+8) the expression.  So the state after gives the use (the expression's +0x14, or for
   none the handle's use of the identity: inv_find_rewrite_use's ways in *use_ways) and,
   for the flag 0, its counts before one less.  inv_note_use_multiplicity_member reads a state before (the
   counts) against it: 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *current_handle_note_use_multiplicity __asm__("DAT_004b8790");

const unsigned char *inv_note_use_multiplicity(const unsigned int *expression, const void *identity, int *use_ways)
{
  const unsigned int *use = expression ? (const unsigned int *)expression[5] : 0, *at;
  int record_ways;
  if ( !use )
    for ( at = *(const unsigned int *const *)(current_handle_note_use_multiplicity + 0x1c); at && !use; at = (const unsigned int *)at[0] )
      if ( !at[3] && (const void *)at[4] == identity )
        use = at;
  *use_ways = use ? inv_find_rewrite_use(current_handle_note_use_multiplicity, identity, use, &record_ways) : 0;
  return (const unsigned char *)use;
}

int inv_note_use_multiplicity_member(const unsigned char *use, const unsigned int *expression, int flag, const unsigned char *before)
{
  if ( flag )
    return use[0x24] == before[0];
  return use[0x24] == (unsigned char)(before[0] + 1) && *(const unsigned int *)(use + 8) == (unsigned int)expression;
}
