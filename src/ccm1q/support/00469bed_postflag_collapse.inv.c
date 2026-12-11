/* Inverse of postflag_collapse (00469bed), from its code: nothing without opt_67; over the
   pending increments (reset_counter_once(0), by +0x18) flagged 2 or 4: its item's action
   (+0x0c, +0x10) not folded (28, 29), the nearest unfolded item before it (a post one, flag 1)
   or after it (a pre one) of kind 1, 2, 3 (or 23 for a pre one): a post one whose neighbour is
   an assignment (51) to a read (19) of the incremented address (ccm_same_expression with the
   read's address +0x1c, once more for flag 4) collapses: the neighbour folded (28), the read
   replaced by the assignment with its own copy as the operand (backend_copy_expression_node),
   the objects copied (copy_ian_asn); a pre one before a branch (23) of a block exiting by a test
   (3) of a logical not (18) of a read of the same class and address (same_type_class,
   ccm_same_expression) whose item is an assignment of the read: the item folded, the objects
   copied, the test's read replaced by the assignment; another pre one whose increment item (+4)
   is a plain read (11) of the read: the read's copy over a copy of its address
   (backend_copy_expression_node twice) found once in the neighbour (find_single_occurrence) is
   replaced by the read, that item folded, the objects copied.  Then the blocks folded until no
   change (fold_expressions_all of the blocks, mode 1).  So the action kinds before the call (the
   wrapper's snapshot, sorted for bsearch), the state after and the trace give the actions folded
   (inv_postflag_collapse_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_67_collapse __asm__("DAT_004be6a7");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int compare_action(const void *key, const void *entry)
{
  unsigned int a = *(const unsigned int *)key, b = ((const InvActionKind *)entry)->action;
  return (a > b) - (a < b);
}

typedef struct { const InvActionKind *kinds; int kind_count; unsigned int *folded; int max, *folded_count; } CollapseState;

/* an action's kind during the call: its kind before unless this call folded it (28) */
static int kind_of(const CollapseState *s, unsigned int action)
{
  const InvActionKind *entry;
  int j;
  for ( j = 0; j < *s->folded_count; ++j )
    if ( s->folded[j] == action )
      return 28;
  entry = bsearch(&action, s->kinds, (unsigned int)s->kind_count, sizeof(*s->kinds), compare_action);
  return entry ? entry->kind : -1;
}

static int folded(CollapseState *s, unsigned int action)
{
  if ( *s->folded_count >= s->max || ((const unsigned char *)action)[21] != 28 )
    return 0;
  s->folded[(*s->folded_count)++] = action;
  return 1;
}

int inv_postflag_collapse_member(const void *block_list, const InvActionKind *kinds, int kind_count, int value, const InvDriverCall *calls, int count,
                                 unsigned int *folded_actions, int max, int *folded_count)
{
  CollapseState s;
  unsigned int increment, item, neighbour, read, address, use, tree, first, second, branch;
  int k = 0, kind, post, flags;
  s.kinds = kinds, s.kind_count = kind_count, s.folded = folded_actions, s.max = max, s.folded_count = folded_count, *folded_count = 0;
  if ( !opt_67_collapse )
    return count == 0 && !value;
  if ( !record_is(calls, count, k, INV_DRIVER_RESET_ONCE, 0) )
    return 0;
  for ( increment = calls[k++].value; increment; increment = *(const unsigned int *)(increment + 24) )
  {
    flags = ((const unsigned char *)increment)[32], post = flags & 1;
    if ( !(flags & 6) )
      continue;
    item = *(const unsigned int *)(increment + 12);
    kind = kind_of(&s, *(const unsigned int *)(item + 16));
    if ( kind < 0 )
      return 0;
    if ( kind == 28 || kind == 29 )
      continue;
    for ( neighbour = *(const unsigned int *)(item + (post ? 8 : 4)); neighbour; neighbour = *(const unsigned int *)(neighbour + (post ? 8 : 4)) )
    {
      if ( (kind = kind_of(&s, *(const unsigned int *)(neighbour + 16))) < 0 )
        return 0;
      if ( kind != 29 && kind != 28 )
        break;
    }
    if ( !neighbour || !(kind == 1 || kind == 2 || kind == 3 || (!post && kind == 23)) )
      continue;
    read = *(const unsigned int *)(increment + 20);
    if ( post )
    {
      use = *(const unsigned int *)(*(const unsigned int *)(neighbour + 16) + 24);
      if ( ((const InvNode *)use)->opcode_0a != 51 || ((const InvNode *)((const InvNode *)use)->left_1c)->opcode_0a != 19 )
        continue;
      if ( !record_is(calls, count, k, INV_DRIVER_SAME_EXPRESSION, *(const unsigned int *)(((const InvNode *)use)->left_1c + 28)) )
        return 0;
      address = calls[k].b;
      if ( !calls[k++].value )
      {
        unsigned int now = *(const unsigned int *)(((const InvNode *)read)->left_1c + 28);   /* (the read unchanged: its address now) */
        if ( flags & 4 )
          now = *(const unsigned int *)(now + 28);
        if ( now != address )
          return 0;
        continue;
      }
      if ( !folded(&s, *(const unsigned int *)(neighbour + 16)) || !record_is(calls, count, k, INV_DRIVER_COPY_NODE, read)
           || !record_is(calls, count, k + 1, INV_DRIVER_COPY_IAN, item) || calls[k + 1].b != neighbour )
        return 0;
      {
        unsigned int copy = calls[k].value, before = *(const unsigned int *)(((const InvNode *)copy)->left_1c + 28);   /* (the read's words before: its copy's) */
        if ( flags & 4 )
          before = *(const unsigned int *)(before + 28);
        if ( before != address || ((const InvNode *)read)->left_1c != copy )
          return 0;
      }
      k += 2;
      continue;
    }
    if ( kind == 23 )
    {
      branch = *(const unsigned int *)(neighbour + 12);
      if ( ((const unsigned char *)branch)[36] != 3 || ((const InvNode *)(tree = *(const unsigned int *)(branch + 48)))->opcode_0a != 18 )
        continue;
      second = read, first = ((const InvNode *)tree)->left_1c;
      if ( !record_is(calls, count, k, INV_DRIVER_SAME_CLASS, first) )   /* (the test's operand a read: its record) */
        continue;
      if ( calls[k].b != second )
        return 0;
      if ( !calls[k++].value )
        continue;
      if ( k >= count || calls[k].kind != INV_DRIVER_SAME_EXPRESSION
           || calls[k].b != *(const unsigned int *)(((const InvNode *)second)->left_1c + 28) )
        return 0;
      if ( !calls[k++].value )
        continue;
      {
        unsigned int action = *(const unsigned int *)(item + 16), assignment = *(const unsigned int *)(action + 24);
        if ( ((const InvNode *)assignment)->opcode_0a != 51 || ((const InvNode *)assignment)->left_1c != second )
          continue;
        if ( !folded(&s, action) || !record_is(calls, count, k, INV_DRIVER_COPY_IAN, neighbour) || calls[k].b != item )
          return 0;
        ++k;
      }
      continue;
    }
    {
      unsigned int increment_item = *(const unsigned int *)(increment + 4), plain = *(const unsigned int *)(*(const unsigned int *)(increment_item + 16) + 24);
      use = *(const unsigned int *)(*(const unsigned int *)(neighbour + 16) + 24);
      if ( ((const InvNode *)plain)->opcode_0a != 11 || ((const InvNode *)plain)->left_1c != read )
        continue;
      if ( !record_is(calls, count, k, INV_DRIVER_COPY_NODE, read)
           || !record_is(calls, count, k + 1, INV_DRIVER_COPY_NODE, *(const unsigned int *)(((const InvNode *)read)->left_1c + 28))
           || !record_is(calls, count, k + 2, INV_DRIVER_FIND_SINGLE, use) || calls[k + 2].b != calls[k].value )
        return 0;
      k += 3;
      if ( !calls[k - 1].value )
        continue;
      if ( !folded(&s, *(const unsigned int *)(increment_item + 16)) || !record_is(calls, count, k, INV_DRIVER_COPY_IAN, item) || calls[k].b != increment_item )
        return 0;
      ++k;
    }
  }
  for ( ;; )   /* (folded until no change) */
  {
    if ( !record_is(calls, count, k, INV_DRIVER_FOLD_EXPRESSIONS_ALL, (unsigned int)block_list) || calls[k].b != 1 )
      return 0;
    if ( !calls[k++].value )
      break;
  }
  return k == count && !value;
}
