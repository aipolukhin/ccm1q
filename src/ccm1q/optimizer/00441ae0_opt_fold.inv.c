/* Inverse of opt_fold (00441ae0), from its code, parsed once in the code's order over a model
   of the structure it walks: the blocks (+0 the next, +4 flags, +8 predecessors, +0x10 the
   first action, +0x14 the tail record, +0x24 the exit kind, +0x28 the target, +0x30 the exit
   tree, +0x34 the switch record), their tail records (+4 the last action, +0x0c the item:
   its line), actions (+0 the next, +4 the previous, +0x0c the item: its line, +0x15 the kind,
   +0x18 a label's symbol: its line +0x12), switch records and case chunks (+0 the next, +4 the
   count, the cases' blocks), set from the wrapper's journal (the structure before, and the
   objects each record's callee changed) and by the code's own writes.  Nothing without
   opt_27 (opt_38: a dump, refused); else until no change, over the blocks (the poll counter
   one more each, poll_break at 50; the counter its callees' too, in the journal): a live block (folding flags without 0x4001, an exit, a
   successor, not unreachable: flag 0x200 with 0x22 or predecessors other than its own jump)
   folds by the flags: 2 a fall-through into a successor without predecessors (the successor
   merged: flags, next, exit, target, words, actions; rebuild_block_items, find_block_objects
   in a later pass), 4 a test over an empty jump it falls into (the test negated,
   make_logical_not, the jump's target taken, move_labels, the jump a fall-through, the old
   target unreached: add_predecessors -1), 8 / 0x10 a test or jump to an empty fall-through
   chain (merge_empty_chain, set_jump_target), 0x20 a switch's default and cases the same,
   0x40 a jump to the block it falls into (a fall-through), 0x80 a test whose target it falls
   into (its effects kept: effects_of, append_expression; a fall-through), 0x100 / 0x200 a test
   or jump to an empty jump chain, 0x400 a switch's the same, 0x800 a jump over an empty jump to
   the same target, 0x1000 a test over an empty jump to its target, 0x8000 a constant test
   (constant_condition: a jump or a fall-through; number_blocks), 0x10000 a constant 7 exit
   over an empty test block, 0x2000 an empty fall-through block without predecessors removed
   (its actions to its successor, take_pending_flag2); an unreachable block: an empty jump's
   labels moved to its target, else its lines noted (warn_unreachable_code between ranges; a
   block without lines warned, a trap stub: -1), its labels dropped (drop_label_actions,
   bb_aire under 0x4001 bit 1), its successors' predecessors less, a switch's label kept
   (add_label_action), its code removed (remove_code).  So the journal, the trace and the
   states give the value and the counters after (inv_opt_fold_member: 1, 0, or -1 for the
   internal errors, the dump, the warning and a word no journal entry gives). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_27_fold __asm__("DAT_004be667");
extern char opt_38_fold __asm__("DAT_004be678");
extern char opt_68_fold __asm__("DAT_004be6a8");
extern unsigned char unreachable_code_warning_fold[] __asm__("DAT_004a68a0");
extern unsigned int poll_break_counter_fold __asm__("DAT_004bedc0");

typedef struct { unsigned int pointer; int n; unsigned int words[64]; } FoldObject;
typedef struct
{
  const unsigned int *journal;
  int journal_words, j;
  void *root;
  FoldObject *pool;
  int pool_count, pool_max, full;
  const InvDriverCall *calls;
  int count, k;
  unsigned int first, counter, unreachable_first, unreachable_last;
  int flags, pass;
  unsigned int written[1024];   /* (the blocks the code itself wrote) */
  int written_count;
} FoldState;

static int compare_object(const void *a, const void *b)
{
  unsigned int x = ((const FoldObject *)a)->pointer, y = ((const FoldObject *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static void object_set(FoldState *s, unsigned int pointer, const unsigned int *words, int n)
{
  FoldObject **found;
  if ( s->pool_count >= s->pool_max || n > 64 )
  {
    s->full = 1;
    return;
  }
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_object)) )
  {
    s->full = 1;
    return;
  }
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->n = n, memcpy((*found)->words, words, (unsigned int)n * 4);
}

/* an object's words now (0: none known) */
static unsigned int *W(FoldState *s, unsigned int pointer)
{
  FoldObject key, **found;
  key.pointer = pointer;
  if ( !pointer || !(found = tfind(&key, &s->root, compare_object)) )
  {
    s->full = 1;
    return 0;
  }
  return (*found)->words;
}

static unsigned char *B(FoldState *s, unsigned int pointer)
{
  return (unsigned char *)W(s, pointer);
}

static void synced(FoldState *s)
{
  while ( s->j + 3 <= s->journal_words && (int)s->journal[s->j] <= s->k )
  {
    int n = (int)s->journal[s->j + 2];
    object_set(s, s->journal[s->j + 1], s->journal + s->j + 3, n);
    s->j += 3 + n;
  }
}

static const InvDriverCall *take(FoldState *s, int kind, unsigned int a)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || s->calls[s->k].a != a )
    return 0;
  c = &s->calls[s->k++];
  synced(s);
  return c;
}

/* a callee's step record: its address and arguments; 0 a mismatch */
static const InvDriverCall *step(FoldState *s, unsigned int address, unsigned int b, unsigned int c, unsigned int d, unsigned int e)
{
  const InvDriverCall *r;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_FOLD_STEP || s->calls[s->k].a != address || s->calls[s->k].b != b || s->calls[s->k].c != c
       || s->calls[s->k].d != d || s->calls[s->k].e != e )
    return 0;
  r = &s->calls[s->k++];
  synced(s);
  return r;
}

static void wrote(FoldState *s, unsigned int block)
{
  if ( s->written_count < 1024 )
    s->written[s->written_count++] = block;
}

#define STEP(r, address, b, c, d, e) if ( !((r) = step(s, (address), (unsigned int)(b), (unsigned int)(c), (unsigned int)(d), (unsigned int)(e))) ) return 0
#define NEED(p) if ( !(p) ) return -1

/* merge_empty_chain of a successor and the jump to it: set_jump_target of the block */
static int jumped_past(FoldState *s, unsigned int block, unsigned int successor)
{
  const InvDriverCall *r, *c;
  STEP(r, 0x442d64, successor, 0, 0, 0);
  if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, block)) || c->b != r->value )
    return 0;
  return 1;
}

/* a switch's cases: each case block of an empty chain replaced by the chain's end (one more
   predecessor); fall: the empty fall-through chains (0x20), else the empty jump chains (0x400) */
static int cases_merged(FoldState *s, unsigned int record, int fall, signed char *changes)
{
  const InvDriverCall *r;
  unsigned int chunk, *c, *rec, i;
  NEED(rec = W(s, record));
  for ( chunk = rec[1]; chunk; chunk = c[0] )
  {
    NEED(c = W(s, chunk));
    for ( i = 0; c[1] > i; ++i )
    {
      unsigned int successor = c[2 * i + 3], target, *t;
      int empty;
      if ( fall )
      {
        STEP(r, 0x40a40a, successor, 0, 0, 0);
        empty = r->value != 0;
        NEED(t = W(s, successor));
        target = t[0];
      }
      else
      {
        STEP(r, 0x40a386, successor, 0, 0, 0);
        empty = r->value != 0;
        NEED(t = W(s, successor));
        target = t[10];
        if ( target == successor )
          empty = 0;
      }
      if ( fall ? empty && target : empty )
      {
        STEP(r, 0x442d64, successor, 0, 0, 0);
        target = r->value;
        NEED(c = W(s, chunk));
        c[2 * i + 3] = target;
        STEP(r, 0x407b19, target, 1, 0, 0);
        ++*changes;
        NEED(c = W(s, chunk));
      }
    }
  }
  return 1;
}

/* the live block's folds, by the flags (LABEL_10 after); *block the walk's block after */
static int folded(FoldState *s, unsigned int *block_slot, unsigned int previous, signed char *changes)
{
  const InvDriverCall *r, *c;
  unsigned int block = *block_slot, *b, *succ;
  int flags = s->flags;
  NEED(b = W(s, block));
  if ( (flags & 2) && !(b[1] & 0x20) && B(s, block)[36] == 1 )
  {
    unsigned int successor = b[0];
    if ( successor )
    {
      NEED(succ = W(s, successor));
      if ( !succ[2] && !(succ[1] & 0x20) )
      {
        unsigned int last, *tail;
        b[1] |= succ[1] & 0xfffffffd, b[0] = succ[0], B(s, block)[36] = ((unsigned char *)succ)[36];
        b[10] = succ[10], b[11] = succ[11], b[12] = succ[12], b[13] = succ[13];
        NEED(tail = W(s, b[5]));
        if ( (last = tail[1]) )
        {
          unsigned int *a, *f;
          NEED(a = W(s, last));
          a[0] = succ[4];
          NEED(f = W(s, succ[4]));
          f[1] = last;
        }
        else
          b[4] = succ[4];
        b[5] = succ[5];
        wrote(s, block);
        if ( s->pass )
        {
          if ( !take(s, INV_DRIVER_REBUILD_ITEMS, block) )
            return 0;
          STEP(r, 0x46339c, block, 0, 0, 0);
        }
        ++*changes;
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 4) && B(s, block)[36] == 3 && b[0] )
  {
    unsigned int successor = b[0];
    NEED(succ = W(s, successor));
    if ( !succ[2] )
    {
      STEP(r, 0x40a386, successor, 0, 0, 0);
      if ( r->value )
      {
        NEED(b = W(s, block));
        STEP(r, 0x40a454, successor, b[10], 0, 0);
        if ( r->value )
        {
          unsigned int target;
          NEED(b = W(s, block));
          target = b[10];
          if ( !(c = take(s, INV_DRIVER_LOGICAL_NOT, b[12])) )
            return 0;
          NEED(b = W(s, block)); NEED(succ = W(s, successor));
          b[12] = c->value, b[10] = succ[10], wrote(s, block);
          STEP(r, 0x40a65b, succ[10], successor, 0, 0);
          NEED(succ = W(s, successor));
          ((unsigned char *)succ)[36] = 1, wrote(s, successor);
          NEED(succ = W(s, target));
          succ[1] |= 2, wrote(s, target);
          STEP(r, 0x407b19, target, (unsigned int)-1, 0, 0);
          ++*changes;
        }
      }
    }
  }
  NEED(b = W(s, block));
  {
    int test = 0;
    if ( (flags & 8) && B(s, block)[36] == 3 )
      test = 1;
    else if ( flags & 0x10 )
    {
      STEP(r, 0x40a31f, block, 0, 0, 0);
      test = r->value != 0;
    }
    if ( test )
    {
      unsigned int successor;
      NEED(b = W(s, block));
      successor = b[10];
      STEP(r, 0x40a40a, successor, 0, 0, 0);
      if ( r->value )
      {
        NEED(succ = W(s, successor));
        if ( succ[0] )
        {
          if ( !jumped_past(s, block, successor) )
            return 0;
          ++*changes;
        }
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x20) && B(s, block)[36] == 5 )
  {
    unsigned int record = b[13], successor = b[10];
    int got;
    STEP(r, 0x40a40a, successor, 0, 0, 0);
    if ( r->value )
    {
      NEED(succ = W(s, successor));
      if ( succ[0] )
      {
        if ( !jumped_past(s, block, successor) )
          return 0;
        ++*changes;
      }
    }
    if ( (got = cases_merged(s, record, 1, changes)) != 1 )
      return got;
  }
  if ( flags & 0x40 )
  {
    STEP(r, 0x40a31f, block, 0, 0, 0);
    if ( r->value )
    {
      NEED(b = W(s, block));
      STEP(r, 0x40a454, block, b[10], 0, 0);
      if ( r->value )
      {
        unsigned int successor;
        NEED(b = W(s, block));
        B(s, block)[36] = 1, wrote(s, block), successor = b[10];
        NEED(succ = W(s, successor));
        succ[1] |= 2, wrote(s, successor);
        STEP(r, 0x407b19, successor, (unsigned int)-1, 0, 0);
        ++*changes;
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x80) && B(s, block)[36] == 3 )
  {
    STEP(r, 0x40a454, block, b[10], 0, 0);
    if ( r->value )
    {
      NEED(b = W(s, block));
      if ( !(c = take(s, INV_DRIVER_CONTAINS_CONDITIONAL, b[12])) )
        return 0;
      if ( !c->value )
      {
        unsigned int *tail, effects, successor;
        NEED(b = W(s, block)); NEED(tail = W(s, b[5]));
        STEP(r, 0x41ba4c, tail[4], 0, 0, 0);
        NEED(b = W(s, block));
        if ( !(c = take(s, INV_DRIVER_EFFECTS_OF, b[12])) )
          return 0;
        effects = c->value;
        if ( !(c = take(s, INV_DRIVER_APPEND_EXPRESSION, block)) || c->b != effects )
          return 0;
        STEP(r, 0x41baf2, 0, 0, 0, 0);
        NEED(b = W(s, block));
        B(s, block)[36] = 1, wrote(s, block), successor = b[10];
        NEED(succ = W(s, successor));
        succ[1] |= 2, wrote(s, successor);
        STEP(r, 0x407b19, successor, (unsigned int)-1, 0, 0);
        ++*changes;
        if ( s->pass )
          STEP(r, 0x46339c, block, 0, 0, 0);
      }
    }
  }
  NEED(b = W(s, block));
  {
    int test = 0;
    if ( (flags & 0x100) && B(s, block)[36] == 3 )
      test = 1;
    else if ( flags & 0x200 )
    {
      STEP(r, 0x40a31f, block, 0, 0, 0);
      test = r->value != 0;
    }
    if ( test )
    {
      unsigned int successor;
      NEED(b = W(s, block));
      successor = b[10];
      if ( successor != block )
      {
        STEP(r, 0x40a386, successor, 0, 0, 0);
        if ( r->value )
        {
          NEED(succ = W(s, successor));
          if ( succ[10] != successor )
          {
            if ( !jumped_past(s, block, successor) )
              return 0;
            ++*changes;
          }
        }
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x400) && B(s, block)[36] == 5 )
  {
    unsigned int record = b[13], successor = b[10];
    int got;
    STEP(r, 0x40a386, successor, 0, 0, 0);
    if ( r->value )
    {
      NEED(succ = W(s, successor));
      if ( succ[10] != successor )
      {
        if ( !jumped_past(s, block, successor) )
          return 0;
        ++*changes;
      }
    }
    if ( (got = cases_merged(s, record, 0, changes)) != 1 )
      return got;
  }
  if ( flags & 0x800 )
  {
    STEP(r, 0x40a31f, block, 0, 0, 0);
    if ( r->value )
    {
      unsigned int successor;
      NEED(b = W(s, block));
      if ( (successor = b[0]) )
      {
        STEP(r, 0x40a386, successor, 0, 0, 0);
        if ( r->value )
        {
          NEED(succ = W(s, successor)); NEED(b = W(s, block));
          if ( succ[2] && succ[10] == b[10] )
          {
            B(s, block)[36] = 1, wrote(s, block);
            succ[1] |= 2, wrote(s, successor);
            STEP(r, 0x407b19, succ[10], (unsigned int)-1, 0, 0);
            ++*changes;
          }
        }
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x1000) && B(s, block)[36] == 3 && b[0] )
  {
    unsigned int successor = b[0];
    STEP(r, 0x40a386, successor, 0, 0, 0);
    if ( r->value )
    {
      NEED(succ = W(s, successor)); NEED(b = W(s, block));
      if ( succ[10] == b[10] )
      {
        if ( !(c = take(s, INV_DRIVER_CONTAINS_CONDITIONAL, b[12])) )
          return 0;
        if ( !c->value )
        {
          unsigned int effects;
          NEED(b = W(s, block));
          if ( !(c = take(s, INV_DRIVER_EFFECTS_OF, b[12])) )
            return 0;
          effects = c->value;
          if ( !(c = take(s, INV_DRIVER_APPEND_EXPRESSION, block)) || c->b != effects )
            return 0;
          STEP(r, 0x41baf2, 0, 0, 0, 0);
          B(s, block)[36] = 1, wrote(s, block);
          NEED(succ = W(s, successor));
          succ[1] |= 2, wrote(s, successor);
          STEP(r, 0x407b19, succ[10], (unsigned int)-1, 0, 0);
          ++*changes;
          if ( s->pass )
            STEP(r, 0x46339c, block, 0, 0, 0);
        }
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x8000) && B(s, block)[36] == 3 )
  {
    if ( !(c = take(s, INV_DRIVER_CONSTANT_CONDITION, b[12])) )
      return 0;
    if ( c->value )
    {
      if ( (unsigned char)c->out )
      {
        NEED(b = W(s, block));
        B(s, block)[36] = 2, wrote(s, block);
        if ( b[0] )
        {
          NEED(succ = W(s, b[0]));
          succ[1] &= ~2u, wrote(s, b[0]);
        }
      }
      else
      {
        NEED(b = W(s, block));
        B(s, block)[36] = 1, wrote(s, block);
        STEP(r, 0x407b19, b[10], (unsigned int)-1, 0, 0);
      }
      ++*changes;
      if ( s->pass )
        STEP(r, 0x46339c, block, 0, 0, 0);
      STEP(r, 0x442fba, s->first, 0, 0, 0);
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x10000) && B(s, block)[36] == 7 )
  {
    if ( !(c = take(s, INV_DRIVER_CONSTANT_CONDITION, b[12])) )
      return 0;
    if ( c->value )
    {
      int truth = (unsigned char)c->out != 0;
      unsigned int successor, target, *t;
      NEED(b = W(s, block));
      if ( (successor = b[0]) && (target = b[10]) )
      {
        STEP(r, 0x40a35d, target, 0, 0, 0);
        NEED(t = W(s, target));
        if ( r->value && ((unsigned char *)t)[36] == 3 && t[10] == successor )
        {
          if ( truth )
          {
            B(s, block)[36] = 1, wrote(s, block);
            STEP(r, 0x407b19, target, (unsigned int)-1, 0, 0);
            NEED(succ = W(s, successor));
            succ[1] |= 2, wrote(s, successor);
            STEP(r, 0x442fba, s->first, 0, 0, 0);
          }
          else
          {
            B(s, block)[36] = 2, wrote(s, block);
            if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, block)) || c->b != t[0] )
              return 0;
            STEP(r, 0x407b19, target, (unsigned int)-1, 0, 0);
          }
          ++*changes;
        }
      }
    }
  }
  NEED(b = W(s, block));
  if ( (flags & 0x2000) && s->first != block && !(b[1] & 0x30) && !b[2] && b[0] && (B(s, block)[36] == 1 || !B(s, block)[36]) )
  {
    unsigned int next = b[0], *p, *n, *tail, last;
    NEED(p = W(s, previous));
    p[0] = b[0], wrote(s, previous);
    NEED(n = W(s, next));
    n[1] |= b[1] & 2, wrote(s, next);
    STEP(r, 0x442cfd, block, 0, 0, 0);
    NEED(b = W(s, block)); NEED(tail = W(s, b[5]));
    if ( (last = tail[1]) )
    {
      unsigned int first_action, *a, *f;
      NEED(n = W(s, next));
      first_action = n[4];
      NEED(a = W(s, last));
      a[0] = first_action;
      NEED(f = W(s, first_action));
      f[1] = last;
      NEED(n = W(s, next));
      n[4] = b[4];
    }
    ++*changes;
    *block_slot = previous;
  }
  return 1;
}

/* an unreachable block removed: its labels, lines, successors' predecessors, code */
static int removed(FoldState *s, unsigned int block, signed char *changes)
{
  const InvDriverCall *r;
  unsigned int *b;
  int label60 = 0, label58 = 0;
  STEP(r, 0x40a386, block, 0, 0, 0);
  NEED(b = W(s, block));
  if ( r->value && b[10] != block )
  {
    STEP(r, 0x40a65b, b[10], block, 0, s->flags & 1);
    label60 = 1;
  }
  else
  {
    STEP(r, 0x40a35d, block, 0, 0, 0);
    NEED(b = W(s, block));
    if ( r->value && B(s, block)[36] == 1 )
      label58 = 1;
  }
  if ( !label60 && !label58 )
  {
    unsigned int lowest = 0xffffffff, highest = 0, action, *a;
    for ( action = b[4]; action; action = a[0] )
    {
      unsigned int line;
      NEED(a = W(s, action));
      if ( ((unsigned char *)a)[21] == 5 )
        line = a[8];
      else if ( ((unsigned char *)a)[21] == 9 )
        line = a[6];
      else
      {
        if ( !a[3] )
          continue;
        line = a[7];
      }
      if ( line )
      {
        if ( line < lowest )
          lowest = line;
        if ( line > highest )
          highest = line;
      }
    }
    if ( highest )
    {
      if ( s->unreachable_last && (s->unreachable_last + 1 < lowest || s->unreachable_first - 1 > highest) )
      {
        STEP(r, 0x441a1d, 0, 0, 0, 0);
        s->unreachable_last = highest, s->unreachable_first = lowest;
      }
      if ( !s->unreachable_last || s->unreachable_first > lowest )
        s->unreachable_first = lowest;
      if ( !s->unreachable_last || s->unreachable_last < highest )
        s->unreachable_last = highest;
    }
    else
    {
      InvValueSet forced;
      inv_warning_enabled(unreachable_code_warning_fold, 1, &forced);
      if ( inv_ccm_is_address_register_id_value_set_has(&forced, opt_68_fold) )
        return -1;   /* (the warning without a line: a trap stub) */
    }
    label58 = 1;
  }
  if ( label58 && (s->flags & 1) )
    STEP(r, 0x40a964, block, 0, 0, 0);
  if ( s->flags & 1 )
  {
    NEED(b = W(s, block));
    STEP(r, 0x40a5d3, b[10], block, 0, 0);
  }
  NEED(b = W(s, block));
  switch ( B(s, block)[36] )
  {
  case 0:
    return -1;   /* (fold: case 0 - be none) */
  case 1:
    if ( b[0] )
    {
      unsigned int *n;
      NEED(n = W(s, b[0]));
      n[1] &= ~2u, wrote(s, b[0]);
    }
    break;
  case 2:
  case 4:
  case 6:
  case 7:
    STEP(r, 0x407b19, b[10], (unsigned int)-1, 0, 0);
    break;
  case 3:
    {
      unsigned int successor = b[0];
      STEP(r, 0x407b19, b[10], (unsigned int)-1, 0, 0);
      if ( successor )
      {
        unsigned int *n;
        NEED(n = W(s, successor));
        n[1] &= ~2u, wrote(s, successor);
      }
    }
    break;
  case 5:
    {
      unsigned int record = b[13], *rec, chunk, *c, i;
      STEP(r, 0x407b19, b[10], (unsigned int)-1, 0, 0);
      NEED(rec = W(s, record));
      for ( chunk = rec[1]; chunk; chunk = c[0] )
      {
        NEED(c = W(s, chunk));
        for ( i = 0; c[1] > i; ++i )
        {
          STEP(r, 0x407b19, c[2 * i + 3], (unsigned int)-1, 0, 0);
          NEED(c = W(s, chunk));
        }
      }
      NEED(rec = W(s, record));
      STEP(r, 0x408411, block, rec[0], 0, 0);
    }
    break;
  default:
    break;
  }
  STEP(r, 0x40a83e, block, 0, 0, 0);
  ++*changes;
  return 1;
}

static int folds(FoldState *s, int *any)
{
  signed char changes = 0;
  const InvDriverCall *r;
  int got;
  do
  {
    unsigned int previous = 0, block, *b;
    *any |= changes, changes = 0;
    for ( block = s->first; block; block = b[0] )
    {
      int live;
      unsigned int *counter;
      NEED(counter = W(s, (unsigned int)&poll_break_counter_fold));   /* (the poll counter now: its callees count too) */
      if ( ++*counter >= 0x32 )
      {
        STEP(r, 0x48e538, 0, 0, 0, 0);
        NEED(counter = W(s, (unsigned int)&poll_break_counter_fold));
        *counter = 0;
      }
      NEED(b = W(s, block));
      live = !(s->flags & 0x4001) || !B(s, block)[36] || !b[0];
      if ( !live && (b[1] & 0x200) )   /* (flag 0x200 with 0x22, or predecessors other than its own jump's) */
      {
        if ( b[1] & 0x22 )
          live = 1;
        else if ( b[2] )
        {
          if ( b[2] != 1 )
            live = 1;
          else
          {
            STEP(r, 0x40a31f, block, 0, 0, 0);
            NEED(b = W(s, block));
            live = !r->value || b[10] != block;
          }
        }
      }
      if ( live )
      {
        if ( (got = folded(s, &block, previous, &changes)) != 1 )
          return got;
      }
      else if ( (got = removed(s, block, &changes)) != 1 )
        return got;
      previous = block;
      NEED(b = W(s, block));
    }
  }
  while ( changes );
  return 1;
}

int inv_opt_fold_member(const void *first_block, int fold_flags, int fold_pass, int value, const unsigned int *journal, int journal_words,
                        const InvFoldState *before, const InvFoldState *after, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  static FoldState s;
  int any = 0;
  int result, j;
  if ( opt_38_fold )
    return -1;   /* (the dump) */
  if ( !opt_27_fold )
    return count == 0 && value == 0;
  s.journal = journal, s.journal_words = journal_words, s.j = 0, s.root = 0, s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(FoldObject));
  s.full = 0, s.calls = calls, s.count = count, s.k = 0, s.first = (unsigned int)first_block, s.counter = before->poll_counter;
  s.unreachable_first = before->unreachable_first, s.unreachable_last = before->unreachable_last, s.flags = fold_flags, s.pass = fold_pass, s.written_count = 0;
  synced(&s);
  result = folds(&s, &any);
  if ( result == 1 && s.full )
    result = -1;
  if ( result == 1 )
  {
    unsigned int *counter = W(&s, (unsigned int)&poll_break_counter_fold);
    result = s.k == count && value == any && counter && *counter == after->poll_counter && s.unreachable_first == after->unreachable_first
             && s.unreachable_last == after->unreachable_last;
    for ( j = 0; result && j < s.written_count; ++j )   /* (a block the code wrote, still in the walk: its words now) */
    {
      unsigned int block, *b = W(&s, s.written[j]);
      for ( block = (unsigned int)first_block; block && block != s.written[j]; block = *(const unsigned int *)block )
        ;
      if ( block && b )
        result = !memcmp(b, (const void *)block, 14 * 4);
    }
  }
  tdestroy(s.root, kept);
  return result;
}

/* The generating direction (the decompiler, Phase 12 task 12): opt_fold 00441ae0 at 147-163 (fold_flags 4) folds a
   conditional block followed by an unlabelled block that is_empty_jump_block 0040a386 finds empty (no code, flag 0x10 of
   +4 clear) and that falls into the condition's target: the condition negated, its target the jump's.  So a jump
   statement left between a conditional branch and the branch's target (Bcc L1 / BRA L2 / L1:, no label at the jump)
   had an action: a statement printing no code.  Which one is lost; a register variable's assignment to itself prints
   none (codexp: ASSIGN(REG, the same REG) is no line) and leaves the bindings as they are when the variable's register
   is live there: ASSIGN(REG r, REG r) of the first such register a variable homes (`if (x > 0.0) Dir = Dir; else Dir |=
   1;`'s BLE / _84 BRA / BSET, the recorded example).  successors as inv_lines_statement_flow gives them; live the
   registers live at statement s.  1 and *out, else 0.  Traced: the original compiler trace
   analysis/phase12/traces/kept-jump-v1.txt.  O(16) */
int inv_opt_fold_generate_kept_jump(const int *successors, const char (*labels)[64], int statements, int s, unsigned int live,
                                    const InvHomes *h, InvTree *out)
{
  int r, kind;
  if ( inv_rules_off("opt_fold_kept_jump") || s <= 0 || s + 1 >= statements || labels[s][0] || successors[2 * s] >= 0
       || successors[2 * s + 1] < 0 || successors[2 * (s - 1)] != s || successors[2 * (s - 1) + 1] != s + 1 )
    return 0;
  for ( r = 0; r < 15; ++r )
    if ( (live >> r & 1) && h->reg[r] > 0x1000 && (kind = inv_inst_type_kind((const InvType *)(h->reg[r] + 24))) >= 0 )
    {
      int a, b;
      out->count = 0;
      a = inv_inst_tree_add(out, OP_REG, kind, r, -1, -1), b = inv_inst_tree_add(out, OP_REG, kind, r, -1, -1);
      out->root = inv_inst_tree_add(out, OP_ASSIGN, kind, 0, a, b);
      return out->root >= 0;
    }
  return 0;
}
