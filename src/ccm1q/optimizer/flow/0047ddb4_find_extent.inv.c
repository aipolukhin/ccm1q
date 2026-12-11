/* Inverse of find_extent (0047ddb4), from its code: two blocks' common tail, eight words
   (word 0 never written: the stack's; words 2..7 only once the exits pass): exit kinds
   (+0x24) 1/2 with 1/2, or both 4 or both 6; then the blocks, their +0x38 words and
   their tail actions (+0x14); kind 6, or kind 4 with the same tree (+0x30,
   ccm_same_expression), counts 1 from their merges (an_merge); kind 4 with trees of
   opcode 20 over an indirection (19) of a VARIABLE (9) each of the same type class
   (same_type_class), the entries flagged 0x400000 (+8) both, each tail's expression action
   (an_exp) an assignment (51) of that indirection, the two right sides the same: counts 2
   from those actions' merges; then back along expression actions (an_exp): a pair of
   kind 27 enters a save stack once (the extent kept, DAT_004b9cd0 set), 26 leaves it, a
   same tree pair counts one more from their merges, anything else ends; inside an
   unclosed save stack the kept extent is the result.  The state is not changed but the
   flag.  So the result is read by the same rule (the walks an_exp and an_merge by their
   code, held by their inverses; the trees by inv_ccm_same_expression_holds, the classes by
   inv_same_type_class): 1 when its written words are the call's (the flag 1 when it was
   set), 0 not, -1 for the template error's exits. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int tail_match_svstk_extent __asm__("DAT_004b9cd0");

static const unsigned int *exp_of(const unsigned int *action)
{
  const unsigned int *at, *value = 0;
  for ( at = (const unsigned int *)action[1]; at; at = (const unsigned int *)at[1] )
  {
    int k = ((const unsigned char *)at)[21];
    if ( (k >= 1 && k <= 3) || k == 0x1a || k == 0x1b )
    {
      value = at;
      break;
    }
    if ( k == 4 || (k >= 0xa && k <= 0x13) || k == 0x15 || k == 0x1e )
      break;
  }
  return inv_an_exp_holds(action, value) == 1 ? value : (const unsigned int *)-1;
}

static const unsigned int *merge_of(const unsigned int *action)
{
  const unsigned int *v2 = action, *at;
  for ( at = (const unsigned int *)action[1]; at; at = (const unsigned int *)at[1] )
  {
    int k = ((const unsigned char *)at)[21];
    if ( (k >= 5 && k <= 9) || k == 0x14 || (k >= 0x17 && k <= 0x19) || k == 0x1c || k == 0x1d )
      v2 = at;
    else
      break;
  }
  return inv_an_merge_holds(action, v2) == 1 ? v2 : (const unsigned int *)-1;
}

static int same(const void *a, const void *b)
{
  return inv_ccm_same_expression_holds((const InvNode *)a, 1, (const InvNode *)b) == 1;
}

static int same_class(void *a, void *b)
{
  InvSameTypeClass s;
  return inv_same_type_class(a, 1, &s) && inv_same_type_class_holds(&s, b) == 1;
}

int inv_find_extent_holds(const unsigned int *result, const unsigned char *first_block, const unsigned char *second_block)
{
  unsigned int extent[8], saved[8], written = 2, written_saved = 0;   /* (bit k: word k written) */
  int first_exit = first_block[36], second_exit = second_block[36], in_svstk = 0, flag_set = 0, k;
  const unsigned int *first_action, *second_action;
  memset(extent, 0, sizeof(extent)), memset(saved, 0, sizeof(saved));
#define BAD(p) ((p) == (const unsigned int *)-1)
  extent[1] = 0;
  if ( first_exit > 7 || second_exit > 7 )
    return -1;
  if ( first_exit == 0 || first_exit == 3 || first_exit == 5 || first_exit == 7 || ((first_exit == 4 || first_exit == 6) && second_exit != first_exit) )
    goto done;
  if ( second_exit == 0 || second_exit == 3 || second_exit == 5 || second_exit == 7 || ((second_exit == 4 || second_exit == 6) && second_exit != first_exit) )
    goto done;
  extent[2] = (unsigned int)first_block, extent[4] = *(const unsigned int *)(first_block + 56), extent[5] = (unsigned int)second_block, extent[7] = *(const unsigned int *)(second_block + 56);
  written |= 1u << 2 | 1u << 4 | 1u << 5 | 1u << 7;
  first_action = *(const unsigned int *const *)(first_block + 20), second_action = *(const unsigned int *const *)(second_block + 20);
  if ( first_exit == 6 || (first_exit == 4 && same(*(const void *const *)(first_block + 48), *(const void *const *)(second_block + 48))) )
  {
    extent[1] = 1;
    first_action = merge_of(first_action), second_action = merge_of(second_action);
    if ( BAD(first_action) || BAD(second_action) )
      return -1;
    extent[3] = (unsigned int)first_action, extent[6] = (unsigned int)second_action, written |= 1u << 3 | 1u << 6;
  }
  else if ( first_exit == 4 )
  {
    const InvNode *first = *(const InvNode *const *)(first_block + 48), *second = *(const InvNode *const *)(second_block + 48);
    const InvNode *d1, *d2, *v1, *v2;
    const unsigned int *e1, *e2;
    if ( first->opcode_0a != 20 || second->opcode_0a != 20 || !same_class((void *)first, (void *)second) )
      goto done;
    d1 = (const InvNode *)first->left_1c, d2 = (const InvNode *)second->left_1c;
    if ( d1->opcode_0a != 19 || d2->opcode_0a != 19 || !same_class((void *)d1, (void *)d2) )
      goto done;
    v1 = (const InvNode *)d1->left_1c, v2 = (const InvNode *)d2->left_1c;
    if ( v1->opcode_0a != 9 || v2->opcode_0a != 9 || !same_class((void *)v1, (void *)v2)
         || !(((const unsigned int *)v1->left_1c)[2] & ((const unsigned int *)v2->left_1c)[2] & 0x400000) )
      goto done;
    e1 = exp_of(first_action), e2 = exp_of(second_action);
    if ( BAD(e1) || BAD(e2) )
      return -1;
    if ( !e1 || !e2 )
      goto done;
    {
      const InvNode *a1 = (const InvNode *)e1[6], *a2 = (const InvNode *)e2[6];
      if ( a1->opcode_0a != 51 || a2->opcode_0a != 51 || !same((const void *)a1->left_1c, d1) || !same((const void *)a2->left_1c, d2)
           || !same((const void *)a1->right_20, (const void *)a2->right_20) )
        goto done;
    }
    extent[1] = 2;
    first_action = merge_of(e1), second_action = merge_of(e2);
    if ( BAD(first_action) || BAD(second_action) )
      return -1;
    extent[3] = (unsigned int)first_action, extent[6] = (unsigned int)second_action, written |= 1u << 3 | 1u << 6;
  }
  /* back along the expression actions */
  first_action = exp_of(first_action), second_action = exp_of(second_action);
  for ( k = 0; first_action && second_action; ++k )
  {
    int fk, sk;
    if ( BAD(first_action) || BAD(second_action) || k > 1 << 20 )
      return -1;
    fk = ((const unsigned char *)first_action)[21], sk = ((const unsigned char *)second_action)[21];
    if ( fk == 27 || fk == 26 || sk == 27 || sk == 26 )
    {
      if ( sk != fk || (fk == 27 && in_svstk) || (fk == 26 && !in_svstk) )
        break;
      if ( fk == 27 )
        memcpy(saved, extent, sizeof(saved)), written_saved = written, in_svstk = 1, flag_set = 1;
      else
        in_svstk = 0;
    }
    else if ( !same((const void *)first_action[6], (const void *)second_action[6]) )
      break;
    ++extent[1];
    extent[3] = (unsigned int)merge_of(first_action), extent[6] = (unsigned int)merge_of(second_action), written |= 1u << 3 | 1u << 6;
    if ( BAD((const unsigned int *)extent[3]) || BAD((const unsigned int *)extent[6]) )
      return -1;
    first_action = exp_of((const unsigned int *)extent[3]), second_action = exp_of((const unsigned int *)extent[6]);
  }
  if ( in_svstk )
    memcpy(extent, saved, sizeof(extent)), written = written_saved;
done:
  for ( k = 1; k < 8; ++k )
    if ( (written >> k & 1) && result[k] != extent[k] )
      return 0;
  return !flag_set || tail_match_svstk_extent == 1;
#undef BAD
}
