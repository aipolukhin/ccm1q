/* Inverse of deadcode_removal (00433cb0), from its code: under opt_67 or opt_68 along the
   blocks (by word 0) and their items (+0x18, by +4): an item with +0x18 and an action of
   kind 1 whose uses (+0x1c) count one reference (a plain one with bytes +0x21 and +0x24:
   its +0x21; a class use with +0x26: one, no sole) from a sole plain one: its tree
   (item_tree) a memory-class operator (0x84), the owner's membership not live out (+0x34,
   bv_test) and no memory result (assigns_memory_result): the unused value warned
   (warning_enabled of opt_68: a named symbol of the owner +0x24 without flag 0x40,
   0048f820 at the item's position) and with opt_67 removed: an assignment into an
   indirection of a VARIABLE flagged 0x400000 with +0x24 has flags 0x20002 cleared; its
   uses dropped (+0x1c 0), a binary tree's right side's effects (effects_of) its action's
   tree anew (refind_item_objects), else the action kind 29 (and the block without code:
   *emptied 1, bbc_hascode); its sets again (lv_repair_action); a changed block's sets again
   (lv_repair_block); the value whether any was removed.  The dropped uses are left as
   they are (not freed).  So a candidate before (each item's uses head, action kind and
   tree) and the trace of the calls made (effects_of and refind_item_objects with their
   values, bbc_hascode's value, lv_repair_action, lv_repair_block) are a member when the
   code run on them gives the trace and the state now (the items' kinds, trees and uses,
   the flags, *emptied, the value; the warnings not followed): 1, or 0 (-1 past the
   candidate). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_67_dead __asm__("DAT_004be6a7");
extern char opt_68_dead __asm__("DAT_004be6a8");
extern char backend_opcode_class_flags_dead[98] __asm__("DAT_004bd5a0");

static const InvDeadCall *trace;
static int trace_count, trace_at;

static int expect(int kind, unsigned int a, unsigned int b, unsigned int *value)
{
  const InvDeadCall *t;
  if ( trace_at >= trace_count )
    return 0;
  t = &trace[trace_at++];
  if ( value )
    *value = t->value;
  return t->kind == kind && t->a == a && t->b == b;
}

int inv_deadcode_removal_member(const unsigned int *first, const unsigned int *emptied, int value, const InvDeadItem *items, int item_count, const InvDeadCall *calls, int count)
{
  const unsigned int *block, *item;
  int k = 0, removed_any = 0, empty = 0;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !opt_67_dead && !opt_68_dead )
    return !value && !*emptied && !count;
  for ( block = first; block; block = (const unsigned int *)block[0] )
  {
    int changed = 0;
    for ( item = (const unsigned int *)block[6]; item; item = (const unsigned int *)item[1], ++k )
    {
      const InvDeadItem *before = &items[k];
      const unsigned int *reference, *sole = 0, *action = (const unsigned int *)item[4];
      const InvNode *tree;
      int references = 0, removed = 0;
      if ( k >= item_count || before->item != item )
        return -1;
      if ( item[6] && before->kind == 1 )
      {
        for ( reference = before->uses; reference; reference = (const unsigned int *)reference[0] )
          if ( !reference[3] && ((const unsigned char *)reference)[33] && ((const unsigned char *)reference)[36] )
            references += ((const unsigned char *)reference)[33], sole = reference;
          else if ( reference[3] && ((const unsigned char *)reference)[38] )
            ++references, sole = 0;
        tree = (const InvNode *)before->tree;
        if ( references == 1 && sole && (backend_opcode_class_flags_dead[(signed char)tree->opcode_0a] & 0x84) )
        {
          const unsigned int *owner = (const unsigned int *)sole[4];
          if ( inv_bv_test_holds((const unsigned int *)item[13], owner[8], 0) == 1 && inv_assigns_memory_result_holds(tree, 0) == 1 && opt_67_dead )
          {
            const InvNode *target = (const InvNode *)tree->left_1c;
            unsigned int side = 0;
            if ( target->opcode_0a == 19 && ((const InvNode *)target->left_1c)->opcode_0a == 9 )
            {
              const unsigned int *variable = (const unsigned int *)((const InvNode *)target->left_1c)->left_1c;
              if ( (variable[2] & 0x400000) && variable[9] && (variable[2] & 0x20002) )
                return 0;
            }
            if ( backend_opcode_class_flags_dead[(signed char)tree->opcode_0a] & 0x40 )
            {
              if ( !expect(INV_DEAD_EFFECTS, tree->right_20, 0, &side) )
                return 0;
            }
            if ( side )
            {
              unsigned int got;
              if ( action[6] != side || ((const unsigned char *)action)[21] != 1 || !expect(INV_DEAD_REFIND, (unsigned int)item, side, &got) )
                return 0;
            }
            else
            {
              unsigned int has_code;
              if ( ((const unsigned char *)action)[21] != 29 || item[7] || action[6] != before->tree || !expect(INV_DEAD_BBC, (unsigned int)block, 0, &has_code) )
                return 0;
              empty |= !has_code;
            }
            if ( !expect(INV_DEAD_LV_ACTION, (unsigned int)item, 0, 0) )
              return 0;
            removed = changed = 1;
          }
        }
      }
      if ( !removed && (((const unsigned char *)action)[21] != before->kind || action[6] != before->tree || (const unsigned int *)item[7] != before->uses) )
        return 0;
    }
    if ( changed )
    {
      removed_any = 1;
      if ( !expect(INV_DEAD_LV_BLOCK, (unsigned int)block, 0, 0) )
        return 0;
    }
  }
  return k == item_count && trace_at == trace_count && value == removed_any && (int)*emptied == empty;
}
