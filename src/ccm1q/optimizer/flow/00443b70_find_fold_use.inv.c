/* Inverse of find_fold_use (00443b70), from its code: for a definition item and one of its
   uses (its owner +0x10, the owner's membership +0x20) the later item folding it: none
   (0) when the item has no live-in set (+0x30), the membership is -1 or live in it, or the
   item assigns into the frame register (DAT_004bc73c); else along the next items (+4; kinds
   28/29 of their actions skipped) the first whose handle has a use of the owner
   (find_rewrite_use, not made): flag +0x21 none (0), a count +0x20 of 1 the use (*use):
   1 when that item's live-out (+0x34) lacks the membership, else 4 for a kind-23 action
   testing the symbol (block_tests_symbol) with only skipped items between (else 0); a
   count above 1 none (0).  Then none when actions of kind 2 lie between
   (actions_between_have_kind2); with the live test (a4) the definition's other plain
   memberships each live into every item between (none without its +0x34: 0); no item
   between using what the definition's other uses alias (chkalias) or own; no item between
   or the folding one using a plain owner the definition both defines and uses.  The state
   is not changed but local masks (and opt_5b's notes).  So the value and the use are read
   by the same rule (the callees by their inverses: bv_test, item_tree, find_rewrite_use,
   block_tests_symbol, actions_between_have_kind2; chkalias the code's): 1 when they are the
   call's, 0 not, -1 unmodelled. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int frame_register_fold __asm__("DAT_004bc73c");
extern unsigned int variable_bits_fold __asm__("DAT_004bd640");
extern unsigned int bit_masks_fold[32] __asm__("DAT_004a1ed0");
extern int __cdecl chkalias_fold(int first, int second) __asm__("FUN_00483ea9");

#define WORDS 4096
static unsigned int source[WORDS], live[WORDS];

static int skipped(const unsigned int *item)
{
  int k = ((const unsigned char *)item[4])[21];
  return k == 28 || k == 29;
}

static int test(const unsigned int *vector, unsigned int bit)
{
  return inv_bv_test_holds(vector, bit, 1) == 1;
}

/* find_rewrite_use without making one: the first plain use of the identity */
static const unsigned int *use_of(const unsigned int *handle, const unsigned int *identity)
{
  const unsigned int *at;
  int ways;
  for ( at = (const unsigned int *)handle[7]; at && (at[3] || (const unsigned int *)at[4] != identity); at = (const unsigned int *)at[0] )
    ;
  return inv_find_rewrite_use((const unsigned char *)handle, identity, at, &ways) & (at ? 1 : 4) ? at : (const unsigned int *)-1;
}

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

static int rule(const unsigned int *item, const unsigned int *use, const unsigned int **found, int a4)
{
  const unsigned int *identity = (const unsigned int *)use[4], *handle, *u, *n, *at;
  unsigned int membership = identity[8], words = variable_bits_fold / 32 + 1, w;
  int v26 = 0, tree_ok;
  unsigned int tree = 0;
  *found = 0;
  if ( !item[12] || membership == 0xffffffffu || test((const unsigned int *)item[12], membership) )
    return 0;
  /* the item's tree (item_tree's rule, held by its inverse) */
  {
    const unsigned char *action = (const unsigned char *)item[4], *block = (const unsigned char *)item[3];
    if ( action[21] && action[21] <= 3 )
      tree = *(const unsigned int *)(action + 24);
    else if ( action[21] == 23 && block[36] >= 3 && (block[36] <= 5 || block[36] == 7) )
      tree = *(const unsigned int *)(block + 48);
    tree_ok = inv_item_tree_holds(item, tree) == 1;
    if ( !tree_ok )
      return -1;
  }
  if ( tree && ((const InvNode *)tree)->opcode_0a == 51 )
  {
    const InvNode *right = (const InvNode *)((const InvNode *)tree)->right_20;
    if ( right->opcode_0a == 10 && right->left_1c == frame_register_fold )
      return 0;
  }
  for ( handle = (const unsigned int *)item[1]; handle; handle = (const unsigned int *)handle[1] )
  {
    int k = ((const unsigned char *)handle[4])[21];
    const unsigned int *v23;
    if ( k == 28 || k == 29 )
      continue;
    if ( (v23 = use_of(handle, identity)) == (const unsigned int *)-1 )
      return -1;
    if ( !v23 )
      continue;
    if ( ((const unsigned char *)v23)[0x21] )
      return 0;
    if ( ((const unsigned char *)v23)[0x20] == 1 )
    {
      if ( handle[13] && !test((const unsigned int *)handle[13], membership) )
        v26 = 1;
      else
      {
        if ( k != 23 || inv_block_tests_symbol_holds((const unsigned char *)handle[3], (unsigned int)identity, item, 1) != 1 )
          return 0;
        for ( at = (const unsigned int *)item[1]; at != handle && skipped(at); at = (const unsigned int *)at[1] )
          ;
        if ( at != handle )
          return 0;
        v26 = 4;
      }
      *found = v23;
      break;
    }
    if ( ((const unsigned char *)v23)[0x20] )
      return 0;
  }
  if ( !*found )
    return 0;
  if ( inv_actions_between_have_kind2_holds((const unsigned char *)item, (const unsigned char *)handle, 1) == 1 )
    return 0;
  if ( a4 && !item[13] )
    return 0;
  if ( words > WORDS )
    return -1;
  if ( a4 )
  {
    memset(source, 0, 4 * words);
    for ( u = (const unsigned int *)item[7]; u; u = (const unsigned int *)u[0] )
      if ( u != use && !u[3] && ((const unsigned int *)u[4])[8] != 0xffffffffu )
      {
        unsigned int bit = ((const unsigned int *)u[4])[8];
        if ( bit >> 5 >= words )
          return -1;
        source[bit >> 5] |= bit_masks_fold[bit & 31];
      }
  }
  for ( at = item; at != handle; )
  {
    const unsigned int *m;
    at = (const unsigned int *)at[1];
    if ( skipped(at) )
      continue;
    if ( a4 )
    {
      if ( !at[12] )
        return 0;
      if ( words_of((const unsigned int *)at[12]) != words )
        return -1;
      flatten((const unsigned int *)at[12], live);
      for ( w = 0; w < words; ++w )
        if ( (source[w] & live[w]) != source[w] )
          return 0;
    }
    for ( m = (const unsigned int *)at[7]; m; m = (const unsigned int *)m[0] )
      if ( (m[3] || ((const unsigned char *)m)[33]) && (!m[3] || ((const signed char *)m)[39] + ((const signed char *)m)[38]) )
        for ( n = (const unsigned int *)item[7]; n; n = (const unsigned int *)n[0] )
          if ( n != use )
          {
            if ( n[3] )
            {
              if ( m[3] && chkalias_fold((int)m[3], (int)n[3]) )
                return 0;
            }
            else if ( !m[3] && n[4] == m[4] )
              return 0;
          }
  }
  for ( u = (const unsigned int *)item[7]; u; u = (const unsigned int *)u[0] )
    if ( u != use && !u[3] && ((const unsigned char *)u)[33] && ((const unsigned char *)u)[32] )
    {
      const unsigned int *jj;
      for ( at = item; at != handle; )
      {
        at = (const unsigned int *)at[1];
        if ( skipped(at) )
          continue;
        for ( jj = (const unsigned int *)at[7]; jj; jj = (const unsigned int *)jj[0] )
          if ( !jj[3] && jj[4] == u[4] )
            return 0;
      }
      if ( !skipped(handle) )
        for ( jj = (const unsigned int *)handle[7]; jj; jj = (const unsigned int *)jj[0] )
          if ( !jj[3] && jj[4] == u[4] )
            return 0;
    }
  return v26;
}

int inv_find_fold_use_holds(const unsigned int *item, const unsigned int *use, const unsigned int *found, int a4, int value)
{
  const unsigned int *expected;
  int v = rule(item, use, &expected, a4);
  if ( v < 0 )
    return -1;
  return v == value && expected == found;   /* (a use found and then refused stays in *use) */
}
