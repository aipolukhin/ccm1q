/* Inverse of invalidate_reuse_through (00483a16), from its code: invalidate_reuse_of of the
   expression; for an indirection (19) through a REG, every reuse entry of that register
   whose expression's type is compatible (types_compatible) gives the indirection of a
   copy of that expression typed as the REG (one copy of each node, rewritten per entry),
   invalidated (invalidate_reuse_of); through another expression, every entry whose
   expression is the same (ccm_same_expression) gives the indirection of a REG of the
   entry's register (typed as the operand), invalidated through again (recursively); the
   indirection's copy freed (vfree), the other copies left.  The entries are walked by their
   next words without keeping them: after a removal (reuse_list_remove: off the list, its
   next word the free list's) the walk goes on along the free list.  So with the lists
   after, the removed entries are the free list's first k, linked back by their previous
   words (in the reverse order); a k gives the state when the code run on those lists (a
   model on copies of the entries and nodes: invalidate_reuse_of's walk, the copies, the
   free-list walk) leaves the lists after and count_expression_occurrences' globals and
   the compare flag as they are.  The k giving the state (ascending: *ks), their number;
   -1 under opt_37 (invalidate_reuse_of's print through 004712b0, not in the build). */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct Entry { struct Entry *next, *previous; short register_id, unknown_0a; const InvNode *expression; } Entry;
extern Entry *reuse_entries_through __asm__("DAT_004bb8a8");
extern Entry *reuse_free_through __asm__("DAT_004bb8a4");
extern char opt_37_through __asm__("DAT_004be677");
extern int same_expression_count_through __asm__("DAT_004b74ec");
extern const InvNode *same_expression_target_through __asm__("DAT_004b74e8");
extern const InvNode *first_same_expression_through __asm__("DAT_004b74e4");
extern int compare_saw_volatile_through __asm__("DAT_004bb8ac");
extern char backend_opcode_class_flags_through[98] __asm__("DAT_004bd5a0");
extern int __cdecl types_compatible_through(const void *first, const void *second) __asm__("FUN_00489a91");

#define SHADOWS 1024
typedef struct Shadow { struct Shadow *next, *previous; int register_id, previous_missing; const InvNode *expression; Entry *real; } Shadow;
static Shadow shadows[SHADOWS];
static int shadow_count;
static Shadow *list, *free_list;

/* the model's state of count_expression_occurrences' globals and the flag */
static int last_count, last_called, marks;
static const InvNode *last_target, *last_first;

static int occurrences(const InvNode *node, const InvNode *target, const InvNode **first, int depth)
{
  int op, f, n = 0;
  if ( !node || depth > 4096 )
    return 0;
  marks |= inv_ccm_same_expression_marks(node, target);
  if ( inv_ccm_same_expression_holds(node, 1, target) && (++n, !*first) )
    *first = node;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_through[op];
  if ( f & 0x10 )
    return n;
  n += occurrences((const InvNode *)node->left_1c, target, first, depth + 1);
  if ( !(f & 0x20) )
    n += occurrences((const InvNode *)node->right_20, target, first, depth + 1);
  if ( op == 96 || op == 97 )
    n += occurrences((const InvNode *)node->third_24, target, first, depth + 1);
  return n;
}

static void remove_entry(Shadow *e)
{
  if ( e->next )
    e->next->previous = e->previous;
  if ( e->previous )
    e->previous->next = e->next;
  else
    list = e->next;
  e->next = free_list, free_list = e;
}

/* invalidate_reuse_of (its next kept before each test) */
static void invalidate(const InvNode *expression)
{
  Shadow *e, *next;
  for ( e = list; e; e = next )
  {
    const InvNode *first = 0;
    int n;
    next = e->next;
    n = occurrences(e->expression, expression, &first, 0);
    last_called = 1, last_count = n, last_target = expression, last_first = first;
    if ( n )
      remove_entry(e);
  }
}

static InvNode copies[256];
static int copy_count;

static int through(const InvNode *expression, int depth)
{
  const InvNode *operand;
  InvNode *v8 = 0, *v6 = 0;
  Shadow *i;
  invalidate(expression);
  if ( (signed char)expression->opcode_0a != 19 )
    return 0;
  if ( depth > 64 || copy_count + 2 > 256 )
    return -1;
  operand = (const InvNode *)expression->left_1c;
  if ( operand->opcode_0a == 10 )
  {
    InvType first = operand->type;
    for ( i = list; i; i = i->next )
      if ( i->register_id == (int)operand->left_1c && types_compatible_through(&first, &i->expression->type) )
      {
        if ( v8 )
          *v6 = *i->expression;
        else
          v8 = &copies[copy_count++], *v8 = *expression, v8->unknown_18 = 0, v6 = &copies[copy_count++], *v6 = *i->expression, v6->unknown_18 = 0,
          v8->left_1c = (unsigned int)v6;
        v6->type = first;
        invalidate(v8);
      }
  }
  else
    for ( i = list; i; i = i->next )
    {
      marks |= inv_ccm_same_expression_marks(operand, i->expression);
      if ( inv_ccm_same_expression_holds(operand, 1, i->expression) )
      {
        if ( v8 )
          v6->left_1c = (unsigned int)i->register_id;
        else
        {
          v8 = &copies[copy_count++], *v8 = *expression, v8->unknown_18 = 0, v6 = &copies[copy_count++];
          memset(v6, 0, sizeof(*v6)), v6->opcode_0a = 10, v6->left_1c = (unsigned int)i->register_id, v6->type = operand->type;
          v8->left_1c = (unsigned int)v6;
        }
        if ( through(v8, depth + 1) < 0 )
          return -1;
      }
    }
  return 0;
}

static Shadow *shadow_of(Entry *real)
{
  int k;
  for ( k = 0; k < shadow_count; ++k )
    if ( shadows[k].real == real )
      return &shadows[k];
  return 0;
}

/* the shadows of the lists as they are: 1, or 0 when they are too long */
static int load(void)
{
  Entry *e;
  int k;
  shadow_count = 0;
  for ( e = reuse_entries_through; e; e = e->next )
    if ( shadow_count == SHADOWS )
      return 0;
    else
      shadows[shadow_count++].real = e;
  for ( e = reuse_free_through; e; e = e->next )
    if ( shadow_count == SHADOWS )
      return 0;
    else
      shadows[shadow_count++].real = e;
  for ( k = 0; k < shadow_count; ++k )
  {
    Entry *r = shadows[k].real;
    shadows[k].next = shadow_of(r->next), shadows[k].previous = r->previous ? shadow_of(r->previous) : 0;
    shadows[k].previous_missing = r->previous && !shadows[k].previous;
    shadows[k].register_id = r->register_id, shadows[k].expression = r->expression;
  }
  list = shadow_of(reuse_entries_through), free_list = shadow_of(reuse_free_through);
  return 1;
}

/* the model's lists equal to the real ones after */
static int same_lists(void)
{
  Shadow *s;
  Entry *e;
  for ( s = list, e = reuse_entries_through; s && e; s = s->next, e = e->next )
    if ( s->real != e )
      return 0;
  if ( s || e )
    return 0;
  for ( s = free_list, e = reuse_free_through; s && e; s = s->next, e = e->next )
    if ( s->real != e )
      return 0;
  return !s && !e;
}

int inv_invalidate_reuse_through(const InvNode *expression, int *ks, int max)
{
  int k, count = 0, valid = 1;
  if ( opt_37_through )
    return -1;
  for ( k = 0; valid; ++k )
  {
    int undo, flag_before_ok;
    Shadow *e;
    /* the lists before: k entries off the free list, linked back by their previous words */
    if ( !load() )
      return -1;
    for ( undo = 0; undo < k; ++undo )
    {
      Shadow *previous, *next;
      if ( !(e = free_list) )
      {
        valid = 0;
        break;
      }
      free_list = e->next, previous = e->previous;
      next = previous ? previous->next : list;
      if ( e->previous_missing || (next && next->previous != previous) )
      {
        valid = 0;
        break;
      }
      e->next = next, e->previous = previous;
      if ( previous )
        previous->next = e;
      else
        list = e;
      if ( next )
        next->previous = e;
    }
    if ( !valid )
      break;
    /* the code run on them */
    last_called = 0, marks = 0, copy_count = 0;
    if ( through(expression, 0) < 0 )
      return -1;
    flag_before_ok = !marks || compare_saw_volatile_through == 1;
    /* the globals of the last count: its target a copy of the run's (freed: its address the
       run's, not the model's) or the expression */
    if ( same_lists() && flag_before_ok
         && (!last_called || (same_expression_count_through == last_count && first_same_expression_through == last_first
                              && ((last_target >= copies && last_target < copies + 256) || same_expression_target_through == last_target)))
         && count < max )
      ks[count++] = k;
    (void)e;
  }
  return count;
}
