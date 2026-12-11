/* Inverse of loop_invariants (00455959), from its code: for a loop (the block and record
   counts with room: DAT_004bd63c above DAT_004bd65c, DAT_004bd664 above DAT_004bd644; else
   the warning 0048f820 for the function) the four lists (DAT_004b86b8, 8698, 86b0, 86a0)
   emptied (clear_pair), the loop current (DAT_004b86a8); the header's and members' items
   marked 1 (mark_items_one) and requeued (requeue_def_class_one: class 1 to 8698, 2 to
   86b8); 8698 drained till no queuing changes (queue_by_def_class); then over 86b8: a
   class-2 item whose block relation covers (relation_covers) or whose tree has no 75/80
   (tree_has_75_or_80) and is not live at the exit (live_at_exit), the only definition
   (is_only_def), class 4; a class-4 item whose uses are covered (uses_covered) class 5,
   moved to 86b0; then items of class 2 or 4 (with record room) whose tree's right side is
   no simple address, without 75/80, uses covered: class 5, moved to 86a0 (for a
   temporary); with any moved a preheader (add_preheader) and the 86b0 items moved there
   (move_invariant), the 86a0 ones through temporaries while records have room
   (move_invar_temp), the loop's sets solved (lv_solve_loop, rd_solve_loop).  The decisions
   read the lists and classes as the calls leave them, and the predicates the state of their
   moment: so with the trace of every call made (at every depth: the driver's own at depth
   0; each predicate's value, held then by its own inverse; queue_by_def_class's class
   after) the code is run on a model of the four lists and the classes: it is a member when
   it gives the driver's calls in order and the lists and classes now
   (inv_loop_invariants_member: 1, or 0; -1 past the model's sizes).  Each call's own
   effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int set_size_loops __asm__("DAT_004bd63c");
extern unsigned int block_count_loops __asm__("DAT_004bd65c");
extern unsigned int record_bits_loops __asm__("DAT_004bd664");
extern unsigned int record_count_loops __asm__("DAT_004bd644");
extern unsigned int list_86b8[2] __asm__("DAT_004b86b8");
extern unsigned int list_8698[2] __asm__("DAT_004b8698");
extern unsigned int list_86b0[2] __asm__("DAT_004b86b0");
extern unsigned int list_86a0[2] __asm__("DAT_004b86a0");
extern unsigned int *current_loop_loops __asm__("DAT_004b86a8");
extern unsigned int *first_block_loops __asm__("DAT_004b8690");

#define ITEMS 4096
typedef struct { const unsigned int *item; int index; } Key;
static Key keys[ITEMS];
static const unsigned int *items[ITEMS], *next_of[ITEMS], *prev_of[ITEMS];
static int list_of[ITEMS], class_of[ITEMS], item_count, failed;
static const unsigned int *heads[4], *tails[4];
static void *root;
static const InvLoopCall *trace;
static int trace_count, trace_at;

static int by_item(const void *a, const void *b)
{
  const unsigned int *x = ((const Key *)a)->item, *y = ((const Key *)b)->item;
  return x < y ? -1 : x > y;
}

static void no_free(void *node)
{
  (void)node;
}

/* an item's model slot (made at its first sight) */
static int slot(const unsigned int *item)
{
  Key probe, *const *found;
  probe.item = item;
  if ( (found = tfind(&probe, &root, by_item)) )
    return (*found)->index;
  if ( item_count == ITEMS )
    return failed = -1, 0;
  keys[item_count].item = item, keys[item_count].index = item_count, items[item_count] = item;
  next_of[item_count] = prev_of[item_count] = 0, list_of[item_count] = -1, class_of[item_count] = -1;
  if ( !tsearch(&keys[item_count], &root, by_item) )
    return failed = -1, 0;
  return item_count++;
}

static int list_id(unsigned int list)
{
  return list == (unsigned int)list_86b8 ? 0 : list == (unsigned int)list_8698 ? 1 : list == (unsigned int)list_86b0 ? 2 : list == (unsigned int)list_86a0 ? 3 : -1;
}

static void append(int id, const unsigned int *item)
{
  int k = slot(item);
  next_of[k] = 0, prev_of[k] = tails[id], list_of[k] = id;
  if ( tails[id] )
    next_of[slot(tails[id])] = item;
  else
    heads[id] = item;
  tails[id] = item;
}

static void unlink_item(int id, const unsigned int *item)
{
  int k = slot(item);
  if ( prev_of[k] )
    next_of[slot(prev_of[k])] = next_of[k];
  else
    heads[id] = next_of[k];
  if ( next_of[k] )
    prev_of[slot(next_of[k])] = prev_of[k];
  else
    tails[id] = prev_of[k];
  list_of[k] = -1;
}

/* the queue's effect: its class after, class 1 appended to 8698, 2 to 86b8 */
static void queued(const InvLoopCall *c)
{
  const unsigned int *item = (const unsigned int *)c->a;
  int k = slot(item);
  class_of[k] = (int)c->c;
  if ( c->c == 1 )
    append(1, item);
  else if ( c->c == 2 )
    append(0, item);
}

/* the next call of the driver's own (depth 0); the nested ones before it applied (the queues) */
static const InvLoopCall *next_call(int kind, unsigned int a, unsigned int b)
{
  const InvLoopCall *c;
  while ( trace_at < trace_count && trace[trace_at].depth > 0 )
  {
    if ( trace[trace_at].kind == INV_LOOP_QUEUE )
      queued(&trace[trace_at]);
    ++trace_at;
  }
  if ( trace_at >= trace_count )
    return 0;
  c = &trace[trace_at++];
  return c->kind == kind && c->a == a && (b == 0xffffffffu || c->b == b) ? c : 0;
}

/* a list's items in order, walked by the model (each one's next read before its turn) */
static int walk(int id, const unsigned int **out, int max)
{
  const unsigned int *at;
  int n = 0;
  for ( at = heads[id]; at; at = next_of[slot(at)] )
    if ( n == max )
      return -1;
    else
      out[n++] = at;
  return n;
}

static int same_list(int id, const unsigned int *list)
{
  const unsigned int *at = (const unsigned int *)list[0], *m = heads[id];
  for ( ; at && m; at = (const unsigned int *)at[16], m = next_of[slot(m)] )
    if ( at != m )
      return 0;
  return !at && !m && (const unsigned int *)list[1] == tails[id];
}

int inv_loop_invariants_member(const unsigned int *loop, const InvLoopCall *calls, int count)
{
  static const unsigned int *order[ITEMS];
  const InvLoopCall *c;
  const unsigned int *chunk;
  int j, n, k, changed, result = 1;
  trace = calls, trace_count = count, trace_at = 0, root = 0, item_count = 0, failed = 0;
  memset(heads, 0, sizeof(heads)), memset(tails, 0, sizeof(tails));
#define NEED(x) do { if ( !(x) ) { result = 0; goto done; } } while ( 0 )
  if ( set_size_loops <= block_count_loops || record_bits_loops <= record_count_loops )
    return !count;
  NEED(next_call(INV_LOOP_CLEAR, (unsigned int)list_86b8, 0xffffffffu) && next_call(INV_LOOP_CLEAR, (unsigned int)list_8698, 0xffffffffu)
       && next_call(INV_LOOP_CLEAR, (unsigned int)list_86b0, 0xffffffffu) && next_call(INV_LOOP_CLEAR, (unsigned int)list_86a0, 0xffffffffu));
  NEED(current_loop_loops == loop);
  NEED(next_call(INV_LOOP_MARK, loop[3], 0xffffffffu));
  for ( chunk = (const unsigned int *)loop[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      NEED(next_call(INV_LOOP_MARK, chunk[2 + j], 0xffffffffu));
  NEED(next_call(INV_LOOP_REQUEUE, loop[3], 0xffffffffu));
  for ( chunk = (const unsigned int *)loop[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      NEED(next_call(INV_LOOP_REQUEUE, chunk[2 + j], 0xffffffffu));
  /* 8698 drained */
  if ( heads[1] )
    do
    {
      if ( (n = walk(1, order, ITEMS)) < 0 )
        return -1;
      heads[1] = tails[1] = 0;
      for ( k = 0; k < n; ++k )
        list_of[slot(order[k])] = -1;
      NEED(next_call(INV_LOOP_CLEAR, (unsigned int)list_8698, 0xffffffffu));
      changed = 0;
      for ( k = 0; k < n; ++k )
      {
        NEED((c = next_call(INV_LOOP_QUEUE, (unsigned int)order[k], 0xffffffffu)));
        queued(c), changed |= (int)c->value;
      }
    }
    while ( changed && heads[1] );
  if ( heads[0] )
  {
    do
    {
      changed = 0;
      if ( (n = walk(0, order, ITEMS)) < 0 )
        return -1;
      for ( k = 0; k < n; ++k )
      {
        const unsigned int *item = order[k];
        int s = slot(item);
        if ( list_of[s] != 0 )
          continue;   /* (moved before its turn: the code's next read first) */
        if ( class_of[s] == 2 )
        {
          int ok;
          NEED((c = next_call(INV_LOOP_RELATION, item[3], 0xffffffffu)));
          ok = (int)c->value;
          if ( !ok )
          {
            const InvLoopCall *tree, *has;
            NEED((tree = next_call(INV_LOOP_TREE, (unsigned int)item, 0xffffffffu)) && (has = next_call(INV_LOOP_HAS7580, tree->value, 0xffffffffu)));
            if ( !has->value )
            {
              NEED((c = next_call(INV_LOOP_LIVE_EXIT, (unsigned int)item, 0xffffffffu)));
              ok = !c->value;
            }
          }
          if ( ok )
          {
            NEED((c = next_call(INV_LOOP_ONLY_DEF, (unsigned int)item, 0xffffffffu)));
            if ( c->value )
              class_of[s] = 4;
          }
        }
        if ( class_of[s] == 4 )
        {
          NEED((c = next_call(INV_LOOP_COVERED, (unsigned int)item, 0xffffffffu)));
          if ( c->value )
          {
            changed = 1, class_of[s] = 5;
            NEED(next_call(INV_LOOP_UNLINK, (unsigned int)list_86b8, (unsigned int)item) && next_call(INV_LOOP_APPEND, (unsigned int)list_86b0, (unsigned int)item));
            unlink_item(0, item), append(2, item);
          }
        }
      }
    }
    while ( changed && heads[0] );
    do
    {
      changed = 0;
      if ( (n = walk(0, order, ITEMS)) < 0 )
        return -1;
      for ( k = 0; k < n; ++k )
      {
        const unsigned int *item = order[k];
        const InvLoopCall *tree, *x;
        int s = slot(item);
        if ( list_of[s] != 0 )
          continue;
        NEED((tree = next_call(INV_LOOP_TREE, (unsigned int)item, 0xffffffffu)));
        if ( !(class_of[s] == 2 || class_of[s] == 4) )
          continue;
        /* (record room: the count grows only by the moves later) */
        NEED((x = next_call(INV_LOOP_SIMPLE, ((const InvNode *)tree->value)->right_20, 0xffffffffu)));
        if ( x->value )
          continue;
        NEED((x = next_call(INV_LOOP_HAS7580, tree->value, 0xffffffffu)));
        if ( x->value )
          continue;
        NEED((x = next_call(INV_LOOP_COVERED, (unsigned int)item, 0xffffffffu)));
        if ( !x->value )
          continue;
        changed = 1, class_of[s] = 5;
        NEED(next_call(INV_LOOP_UNLINK, (unsigned int)list_86b8, (unsigned int)item) && next_call(INV_LOOP_APPEND, (unsigned int)list_86a0, (unsigned int)item));
        unlink_item(0, item), append(3, item);
      }
    }
    while ( changed && heads[0] );
  }
  if ( heads[2] || heads[3] )
  {
    const unsigned int *pre;
    NEED((c = next_call(INV_LOOP_PREHEADER, (unsigned int)first_block_loops, (unsigned int)loop)));
    if ( (pre = (const unsigned int *)c->value) )
    {
      const unsigned int *at;
      for ( at = heads[2]; at; at = next_of[slot(at)] )
        NEED(next_call(INV_LOOP_MOVE, (unsigned int)pre, (unsigned int)at));
      /* (the temporaries while records have room: the trace's moves, a prefix of 86a0) */
      for ( at = heads[3]; at && trace_at < trace_count; at = next_of[slot(at)] )
      {
        int before = trace_at;
        if ( !next_call(INV_LOOP_MOVE_TEMP, (unsigned int)pre, (unsigned int)at) )
        {
          trace_at = before;
          break;
        }
      }
      NEED(next_call(INV_LOOP_LV_LOOP, (unsigned int)loop, (unsigned int)pre) && next_call(INV_LOOP_RD_LOOP, (unsigned int)loop, (unsigned int)pre));
    }
  }
  /* the rest nested; then the lists and classes now */
  while ( trace_at < trace_count && trace[trace_at].depth > 0 )
    ++trace_at;
  NEED(trace_at == trace_count);
  NEED(same_list(0, list_86b8) && same_list(1, list_8698) && same_list(2, list_86b0) && same_list(3, list_86a0));
  for ( k = 0; k < item_count; ++k )
    if ( class_of[k] >= 0 )
      NEED(((const unsigned char *)items[k])[72] == class_of[k]);
done:
#undef NEED
  tdestroy(root, no_free);
  return failed ? failed : result;
}
