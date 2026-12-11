/* Inverse of move_invariant (0045f3e0), from its code: the item's tree (item_tree), its
   flags 0x80 cleared (clear_tree_flag_80), a new action of it before the block's tail
   action (bb_iexp_an: kind 1, its new item), its +8 the item action's; the new item's
   word 0 the item's, the items renumbered (rebuild_items), its uses (+0x1c) the item's
   (each use's +4 the new item; a use without a class with an owner and one chunk of one
   index: the owner's first live definition (+0x50 list, +0x14 byte 0) of that index given
   the block (+0xc) and the new item (+0x10); another chunk shape or none the template
   error), its masks +0x28, +0x2c, +0x38, +0x3c the item's (the item new ones: bv_new of
   DAT_004bd664 / DAT_004bd640, the new item's +0x20, +0x24, +0x30, +0x34 new too); the item
   action's kind 29, its uses none; both blocks repaired (lv_repair_block,
   rd_repair_block); the value rd_repair_block's.  So the state after gives the item before:
   its uses and masks the new item's, its action's kind by item_tree's rule on the new
   action's tree (ways: 1 a kind 1..3 with that payload, 2 kind 23 with its block's payload,
   4 another kind and no tree), the uses' +4 and the definitions' two words before any; the
   new action (the block tail's previous: kind 1, its tree, its item of the block, linked
   so; inv_bb_iexp_an's other item words rewritten after); the new masks empty
   (inv_bv_new); the items from the block on as rebuild_items left them (the moved one's
   action counted as its old kind); the repairs by their inverses.  The ways, 0 when the state is not so. */
#include "ccm1q_raw.h"
#include "inverse.h"

/* the blocks' item lists from the preheader on as rebuild_block_items left them: each
   action's item in order, a kind-29 action none (the moved item's action excepted: it was
   made 29 after the rebuild) */
static int items_rebuilt(const unsigned int *block, const unsigned int *except)
{
  for ( ; block; block = (const unsigned int *)block[0] )
  {
    const unsigned int *action, *previous = 0, *at = (const unsigned int *)block[6];
    for ( action = (const unsigned int *)block[4]; action; action = (const unsigned int *)action[0] )
    {
      const unsigned int *item = (const unsigned int *)action[3];
      if ( ((const unsigned char *)action)[21] == 29 && action != except )
        return 0;
      if ( !item )
        continue;
      if ( item != at || (const unsigned int *)item[3] != block || (const unsigned int *)item[2] != previous )
        return 0;
      previous = item, at = (const unsigned int *)item[1];
    }
    if ( at || (const unsigned int *)block[7] != previous )
      return 0;
  }
  return 1;
}

static int empty_vector(const unsigned int *vector)
{
  unsigned int fill, low, high;
  return vector && (inv_bv_new(vector, &fill, &low, &high) & 2);
}

int inv_move_invariant(const unsigned int *block, const unsigned int *item, unsigned int value)
{
  const unsigned int *tail = (const unsigned int *)block[5], *action, *moved, *use, *previous_before;
  const unsigned int *item_action = (const unsigned int *)item[4], *item_block = (const unsigned int *)item[3];
  unsigned int tree;
  int ways = 0, k;
  (void)value;
  /* the new action (bb_iexp_an's: kind 1, its tree, its item of the block, before the tail,
     the block flagged 0x18; its item's other words rewritten after: not read here) */
  if ( !tail || !(action = (const unsigned int *)tail[1]) || ((const unsigned char *)action)[21] != 1 || !(moved = (const unsigned int *)action[3])
       || (const unsigned int *)moved[3] != block || (const unsigned int *)moved[4] != action || (block[1] & 0x18) != 0x18 )
    return 0;
  previous_before = (const unsigned int *)action[1];
  if ( previous_before ? (const unsigned int *)previous_before[0] != action : (const unsigned int *)block[4] != action )
    return 0;
  tree = action[6];
  if ( action[0] != (unsigned int)tail || action[2] != item_action[2] || ((const unsigned char *)item_action)[21] != 29 || item[7] )
    return 0;
  if ( tree && inv_clear_tree_flag_80((const InvNode *)tree, 0) < 0 )
    return 0;
  /* the item action's kind before, by item_tree's rule on the tree */
  if ( tree && item_action[6] == tree )
    ways |= 1;
  if ( tree && ((const unsigned char *)item_block)[36] >= 3 && (((const unsigned char *)item_block)[36] <= 5 || ((const unsigned char *)item_block)[36] == 7) && item_block[12] == tree )
    ways |= 2;
  if ( !tree )
    ways |= 4;
  if ( !ways )
    return 0;
  if ( moved[0] != item[0] )
    return 0;
  for ( use = (const unsigned int *)moved[7]; use; use = (const unsigned int *)use[0] )
  {
    if ( (const unsigned int *)use[1] != moved )
      return 0;
    if ( !use[3] && use[4] && use[7] )
    {
      const unsigned int *chunk = (const unsigned int *)use[7], *definition;
      if ( chunk[0] || chunk[1] != 1 )
        return 0;
      for ( definition = (const unsigned int *)((const unsigned int *)use[4])[20]; definition && (((const unsigned char *)definition)[20] || definition[1] != chunk[2]);
            definition = (const unsigned int *)definition[0] )
        ;
      if ( !definition || (const unsigned int *)definition[3] != block || (const unsigned int *)definition[4] != moved )
        return 0;
    }
  }
  /* the masks: the item's new ones and the new item's own sets empty */
  for ( k = 0; k < 4; ++k )
  {
    static const int item_masks[4] = {10, 11, 14, 15}, moved_sets[4] = {8, 9, 12, 13};
    if ( !empty_vector((const unsigned int *)item[item_masks[k]]) || !empty_vector((const unsigned int *)moved[moved_sets[k]]) || !moved[item_masks[k]] )
      return 0;
  }
  if ( !items_rebuilt(block, item_action) || inv_lv_repair_block(item_block) != 1 || inv_lv_repair_block(block) != 1 || inv_rd_repair_block(item_block) != 1
       || inv_rd_repair_block(block) != 1 )
    return 0;
  return ways;
}
