/* Inverse of move_invar_temp (0045f69b), from its code: an invariant assignment item's
   right side moved through a temporary: a temporary of the tree's type (make_temporary,
   temporaries_closed DAT_004bd6c0 opened meanwhile and restored), a new assignment (51)
   of a copy of it (copy_expression_tree) from the old right side (make_node), the old
   tree's right side the temporary; the new tree's flags 0x80 cleared, put before the
   item's action (bb_iexp_an: its +8 the item action's; the new item's word 0 the item's),
   the block's items rebuilt (rebuild_items), both items' objects found anew
   (refind_item_objects of the new tree, then of the old one); the new item's first plain
   use with an owner and one index chunk (else the template error): the owner's related
   mask (+0x54, bv_new when missing) given its live related records' indices; the new
   item's sets new, its +0x38 the old item's (that one now only the owner's membership),
   its +0x3c the membership, its +0x28 the index; the block repaired (lv_repair_block,
   rd_repair_block); then the new item moved to the preheader (move_invariant: its sets go
   to the item it makes), the value move_invariant's.  So a candidate before (the old
   right side, the flag, the old item's +0x38 words) and the trace of the calls made (the
   ten above with their values) are a member when the code run on them gives the trace and
   the state now (the right side the temporary, the words copied, the owner's mask, the
   moved sets: inv_move_invar_temp_member: 1, or 0; -1 past the model's size). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char temporaries_closed_mit __asm__("DAT_004bd6c0");
extern unsigned int bit_masks_mit[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int flat[WORDS];

static unsigned int words_of(const unsigned int *vector)
{
  unsigned int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    n += vector[1];
  return n;
}

/* the vector holds exactly the words given (or, without them, exactly the one bit) */
static int holds_exactly(const unsigned int *vector, const unsigned int *words, unsigned int bit)
{
  unsigned int n = words_of(vector), w, k = 0;
  const unsigned int *chunk;
  if ( n > WORDS )
    return -1;
  if ( words )
    memcpy(flat, words, 4 * n);
  else
  {
    memset(flat, 0, 4 * n);
    if ( bit != 0xffffffffu )
    {
      if ( bit >> 5 >= n )
        return 0;
      flat[bit >> 5] |= bit_masks_mit[bit & 31];
    }
  }
  for ( chunk = vector; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( w = 0; w < chunk[1]; ++w, ++k )
      if ( chunk[2 + w] != flat[k] )
        return 0;
  return 1;
}

static int has_bit(const unsigned int *vector, unsigned int bit)
{
  unsigned int word = bit >> 5;
  for ( ; vector && vector[1] <= word; vector = (const unsigned int *)vector[0] )
    word -= vector[1];
  return vector && (vector[2 + word] & bit_masks_mit[bit & 31]) != 0;
}

int inv_move_invar_temp_member(const unsigned int *preheader, const unsigned int *item, unsigned int value, const InvMoveInvarTemp *before, const InvMitCall *calls, int count)
{
  static const int kinds[11] = {INV_MIT_TEMP, INV_MIT_COPY, INV_MIT_NODE, INV_MIT_CLEAR80, INV_MIT_IEXP, INV_MIT_REBUILD, INV_MIT_REFIND, INV_MIT_REFIND, INV_MIT_LV_BLOCK,
                                INV_MIT_RD_BLOCK, INV_MIT_MOVE};
  const InvNode *tree = before->tree;
  const unsigned int *block = (const unsigned int *)item[3], *action, *moved, *made, *use, *chunk, *owner, *record;
  unsigned int temp, copy, node, index, bit;
  int k, r;
  if ( count != 11 || temporaries_closed_mit != before->closed || tree->opcode_0a != 51 )
    return 0;
  for ( k = 0; k < 11; ++k )
    if ( calls[k].kind != kinds[k] )
      return 0;
  temp = calls[0].value, copy = calls[1].value, node = calls[2].value;
  if ( calls[1].a != temp || calls[2].a != 0x33 || calls[2].b != copy || calls[2].c != before->right || calls[3].a != node
       || calls[4].a != (unsigned int)block || calls[4].b != item[4] || calls[4].c != node || calls[5].a != (unsigned int)block )
    return 0;
  action = (const unsigned int *)calls[4].value, moved = (const unsigned int *)action[3];
  if ( calls[6].a != (unsigned int)moved || calls[6].b != node || calls[7].a != (unsigned int)item || calls[7].b != (unsigned int)tree
       || calls[8].a != (unsigned int)block || calls[9].a != (unsigned int)block || calls[10].a != (unsigned int)preheader || calls[10].b != (unsigned int)moved
       || calls[10].value != value )
    return 0;
  if ( tree->right_20 != temp || action[2] != ((const unsigned int *)item[4])[2] || moved[0] != item[0] )
    return 0;
  /* the item move_invariant made (the preheader tail's previous): the moved uses and sets */
  made = (const unsigned int *)((const unsigned int *)((const unsigned int *)preheader[5])[1])[3];
  for ( use = (const unsigned int *)made[7]; use && !(!use[3] && use[4] && use[7]); use = (const unsigned int *)use[0] )
    ;
  if ( !use )
    return -1;
  chunk = (const unsigned int *)use[7], owner = (const unsigned int *)use[4];
  if ( chunk[0] || chunk[1] != 1 || (bit = owner[8]) == 0xffffffffu )
    return -1;
  index = chunk[2];
  if ( owner[20] && !owner[21] )
    return 0;
  for ( record = (const unsigned int *)owner[20]; record; record = (const unsigned int *)record[0] )
    if ( !((const unsigned char *)record)[20] && !has_bit((const unsigned int *)owner[21], record[1]) )
      return 0;
  if ( (r = holds_exactly((const unsigned int *)item[14], 0, bit)) != 1 || (r = holds_exactly((const unsigned int *)made[14], before->sets38, 0)) != 1
       || (r = holds_exactly((const unsigned int *)made[15], 0, bit)) != 1 || (r = holds_exactly((const unsigned int *)made[10], 0, index)) != 1
       || (r = holds_exactly((const unsigned int *)made[11], 0, 0xffffffffu)) != 1 )
    return r < 0 ? -1 : 0;
  return 1;
}
