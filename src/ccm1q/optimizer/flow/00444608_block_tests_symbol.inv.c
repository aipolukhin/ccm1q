/* Inverse of block_tests_symbol (00444608), from its code: a block ending with kind 3 whose
   payload (+0x30) is a node 18 of the symbol's (its left's +0x0c), or kind 4 whose payload's
   +0x0c is it, gives 1; else, for those kinds, 2 when the item's tree (item_tree) is a 51
   whose right has that word nonzero, else 0 (a kind-3 payload that is no 18 leaves the word
   unset: then -1 when the tree could match).  So the value is read by the same rule
   (inv_block_tests_symbol_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_block_tests_symbol_holds(const unsigned char *block, unsigned int symbol, const unsigned int *item, int value)
{
  const unsigned char *payload = *(const unsigned char *const *)(block + 48), *action = (const unsigned char *)item[4], *item_block = (const unsigned char *)item[3];
  unsigned int word = 0, tree = 0, right_word = 0;
  int known = 1;
  if ( block[36] == 3 )
  {
    if ( payload[10] == 18 )
      word = *(const unsigned int *)(*(const unsigned char *const *)(payload + 28) + 12);
    else
      known = 0;   /* (the code's word unset here) */
  }
  else if ( block[36] == 4 )
    word = *(const unsigned int *)(payload + 12);
  else
    return value == 0;
  if ( known && word == symbol )
    return value == 1;
  /* the item's tree (item_tree's rule) */
  if ( action[21] && action[21] <= 3 )
    tree = *(const unsigned int *)(action + 24);
  else if ( action[21] == 23 && item_block[36] >= 3 && (item_block[36] <= 5 || item_block[36] == 7) )
    tree = *(const unsigned int *)(item_block + 48);
  if ( tree && ((const unsigned char *)tree)[10] == 51 )
    right_word = *(const unsigned int *)(*(const unsigned char *const *)((const unsigned char *)tree + 32) + 12);
  if ( !right_word )
    return value == 0;
  if ( !known )
    return value == 0 || value == 2 ? -1 : 0;   /* (on the unset word: not followed) */
  return value == (word == right_word ? 2 : 0);
}
