/* Inverse of split_calls_in_tree (0045a397), from its code and its own recursion (a direct
   call: its records inline): find_argument_sequence of the tree (a pending one marks the
   split item, +0x14 bit 4); an argument sequence found has its argument list split into
   statements before the item (split_argument_sequence of the slot's block, out of a
   sequence), its callee split the same way, and becomes a call (31) of the callee (+0x1c the
   +0x20); the value 1 when either.  So the trace (find_argument_sequence's records with the
   sequence's operands, split_argument_sequence's) and the states after give the value
   (inv_split_calls_in_tree_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct
{
  const InvDriverCall *calls;
  int count, k;
  unsigned int slot_block;
} SplitTreeState;

static int split(SplitTreeState *s, const unsigned char *item, unsigned int tree, int *value)
{
  const InvDriverCall *c;
  const InvNode *sequence;
  unsigned int left, right;
  int marked, ignored, got;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_ARGUMENT_SEQUENCE || s->calls[s->k].a != tree )
    return 0;
  c = &s->calls[s->k++];
  sequence = (const InvNode *)c->value, marked = (unsigned char)c->c != 0, left = c->d, right = c->e;
  if ( marked && !(item[20] & 4) )
    return 0;
  *value = marked;
  if ( !sequence )
    return 1;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_SPLIT_SEQUENCE || s->calls[s->k].a != s->slot_block || s->calls[s->k].b != (unsigned int)item
       || s->calls[s->k].c != left || s->calls[s->k].d )
    return 0;
  s->slot_block = s->calls[s->k++].value;
  if ( (got = split(s, item, right, &ignored)) != 1 )
    return got;
  *value = 1;
  return sequence->opcode_0a == 31 && sequence->left_1c == right && sequence->right_20 == right;
}

int inv_split_calls_in_tree_member(unsigned int slot_before, unsigned int slot_after, const unsigned char *item, const void *tree, int value,
                                   const InvDriverCall *calls, int count)
{
  SplitTreeState s;
  int got = 0, result;
  s.calls = calls, s.count = count, s.k = 0, s.slot_block = slot_before;
  if ( (result = split(&s, item, (unsigned int)tree, &got)) != 1 )
    return result;
  return s.k == count && got == value && s.slot_block == slot_after;
}
