/* Inverse of allocfreq (004030e1), from its code, parsed once in the code's order over the
   objects' words (a journal: the cost head, the cost list's bindings, their owners, owners'
   variables and expressions, the poll counter at entry and whenever a record changed them)
   and the placed byte (its parameter, by address to the callees): from the cost head, each
   binding (the counter polled: poll_break at 50) not flagged 0x81 nor of a placed owner (0x10)
   is allocated by its owner's variable: a parameter (flag 0x200, alloc_param), a local (flag
   0x100, alloc_locvar), else a kind-18 binding with a placed parent not yet lowered has its
   parent's scales taken off (none below 0), its weighted score (weighted_cost of its scales
   and counts) and surplus (less cost_threshold of its kind and 1) set, flag 2, and its cost
   order lowered (cost_order_lower); an expression binding (kinds 0x10-0x17; of kind 3 only
   an owner not placed 0x18 and flagged 0x20) under opt_2b alloc_expression; any of those
   returning 0 restarts from the head; a null variable is an internal error.  The value the
   last next binding.  So the journal and the trace give the value and the placed byte's
   course (inv_allocfreq_member: 1, 0, or -1 for the internal errors and an object the journal
   does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_2b_allocfreq __asm__("DAT_004be66b");
extern unsigned int cost_head_allocfreq __asm__("DAT_004b7094");
extern int poll_break_counter_allocfreq __asm__("DAT_004bedc0");

typedef struct { unsigned int pointer, count, words[25]; } AfObject;
typedef struct
{
  const InvObjectAt *journal;
  int journal_count, applied;
  void *root;
  AfObject *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int placed_at;
} AfState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const AfObject *)a)->pointer, y = ((const AfObject *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int object_set(AfState *s, const InvObjectAt *entry)
{
  AfObject **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = entry->pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->count = entry->count, memcpy((*found)->words, entry->words, entry->count * 4);
  return 1;
}

static unsigned int *word_at(AfState *s, unsigned int pointer, unsigned int offset)
{
  AfObject key, **found;
  key.pointer = pointer;
  if ( !(found = tfind(&key, &s->root, compare_pointer)) || offset / 4 >= (*found)->count )
    return 0;
  return &(*found)->words[offset / 4];
}

static int applied(AfState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !object_set(s, &s->journal[s->applied]) )
      return 0;
  return 1;
}

static const InvDriverCall *take(AfState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

#define TAKE(kind, a) do { if ( !(c = take(s, (kind), (unsigned int)(a), 0, &status)) ) return status; } while ( 0 )
#define NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define WORD(w, pointer, offset) do { if ( !((w) = word_at(s, (unsigned int)(pointer), (offset))) ) return -1; } while ( 0 )

static unsigned int byte_at(const unsigned int *w, unsigned int offset)
{
  return (*w >> (8 * (offset & 3))) & 0xff;
}

/* a callee's record of the binding and the placed byte's address: its value, the placed byte after */
static int placed_call(AfState *s, int kind, unsigned int binding, unsigned int second, int *placed, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  TAKE(kind, binding);
  NEED(c->b == second);
  if ( !s->placed_at )
    s->placed_at = c->c;
  NEED(c->c == s->placed_at);
  *placed = (int)(signed char)c->out, *value = c->value;
  return 1;
}

static int allocated(AfState *s, int *placed, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int *w, binding, next, result, got;
  int status;
restart:
  WORD(w, &cost_head_allocfreq, 0);
  result = *w;
  for ( binding = *w; binding; binding = next )
  {
    unsigned int flags, owner, variable;
    int kind;
    WORD(w, &poll_break_counter_allocfreq, 0);
    if ( ++*w >= 0x32 )
      TAKE(INV_DRIVER_FOLD_STEP, 0x48e538);   /* (poll_break) */
    WORD(w, binding, 0);
    next = *w;
    WORD(w, binding, 0x30);
    flags = byte_at(w, 0x30), kind = (int)(signed char)byte_at(w, 0x31);
    if ( flags & 0x81 )
    {
      result = next;
      continue;
    }
    if ( (kind & ~7) != 0x10 )
    {
      WORD(w, binding, 0x18);
      owner = *w;
      WORD(w, owner, 0x14);
      if ( byte_at(w, 0x14) & 0x10 )
      {
        result = next;
        continue;
      }
      WORD(w, owner, 0x24);
      if ( !(variable = *w) )
        return -1;   /* (allocfreq - null sn: an internal error) */
      WORD(w, variable, 8);
      if ( *w & 0x200 )
      {
        if ( (status = placed_call(s, INV_DRIVER_ALLOC_PARAM, binding, variable, placed, &got)) != 1 )
          return status;
        if ( !got )
          goto restart;
        result = next;
        continue;
      }
      if ( *w & 0x100 )
      {
        if ( (status = placed_call(s, INV_DRIVER_ALLOC_LOCVAR, binding, variable, placed, &got)) != 1 )
          return status;
        if ( !got )
          goto restart;
        result = next;
        continue;
      }
    }
    {
      unsigned int parent = 0, parent_flags = 0;
      if ( kind == 18 && !(flags & 2) )
      {
        WORD(w, binding, 0x34);
        parent = *w;
        WORD(w, parent, 0x30);
        parent_flags = byte_at(w, 0x30);
      }
      if ( kind == 18 && !(flags & 2) && (parent_flags & 3) )
      {
        unsigned int *scale, *parent_scale, score, threshold;
        int k;
        for ( k = 0; k < 2; ++k )
        {
          WORD(scale, binding, 0x40 + 4 * k);
          WORD(parent_scale, parent, 0x40 + 4 * k);
          *scale -= *parent_scale;
        }
        WORD(scale, binding, 0x40);
        WORD(parent_scale, binding, 0x44);
        if ( (int)*scale < 0 || (int)*parent_scale < 0 )
          return -1;   /* (allocfreq - savings < 0: an internal error) */
        TAKE(INV_DRIVER_WEIGHTED_COST, binding + 0x40);
        NEED(c->b == binding + 0x38);
        score = c->value;
        WORD(w, binding, 0x48);
        *w = score;
        TAKE(INV_DRIVER_COST_THRESHOLD, (unsigned int)kind);
        NEED(c->b == 1);
        threshold = c->value;
        WORD(w, binding, 0x4c);
        *w = score - threshold;
        WORD(w, binding, 0x50);
        *w = score - threshold;
        WORD(w, binding, 0x30);
        *w |= 2;
        TAKE(INV_DRIVER_COST_ORDER_LOWER, binding);
        if ( !c->value )
          goto restart;
      }
      else if ( (kind & ~7) == 0x10 )
      {
        unsigned int owner_flags, expression;
        WORD(w, binding, 0x18);
        owner = *w;
        WORD(w, owner, 0x14);
        owner_flags = byte_at(w, 0x14);
        WORD(w, owner, 0x0c);
        expression = *w;
        if ( ((kind & 7) != 3 || !(owner_flags & 0x18)) && ((kind & 7) != 3 || (owner_flags & 0x20)) && opt_2b_allocfreq )
        {
          if ( (status = placed_call(s, INV_DRIVER_ALLOC_EXPRESSION, binding, expression, placed, &got)) != 1 )
            return status;
          if ( !got )
            goto restart;
        }
      }
    }
    result = next;
  }
  *value = result;
  return 1;
}

int inv_allocfreq_member(int placed_before, int value, const InvObjectAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                         unsigned int work_size)
{
  AfState s;
  int status, placed = (signed char)placed_before;
  unsigned int got = 0;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(AfObject)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : allocated(&s, &placed, &got);
  if ( status == 1 )
    status = s.k == count && got == (unsigned int)value;
  tdestroy(s.root, kept);
  return status;
}

/* The generating direction (docs/stages/allocator-model-plan.md, step 3): the code's places taken back to the order the
   original's queue had.  allocfreq walks its queue and places each binding in its turn; alloc_register_binding 00402c7f
   (a variable's) and alloc_expression 00403754 (an opt_freq candidate's) take allocate_rule_register 004340d0's register:
   the first rule of register_rules (DAT_004bc610) for the binding's type class whose register no earlier placed binding
   holds over its statements (avail_asn), the same owner's placed register wanted first (alloc_register_binding at 64-72).
   So a binding the code gives register r had each register its class's rules give before r held over its statements by
   a binding placed before it: one whose place is that register and whose statements meet its own precedes it, unless
   an earlier binding of its owner holds r (the wanted register: a group's members after its first).  Each such precedence the given order (the candidate's
   queue) breaks is an output pair (first: the binding that must precede, second: the binding, reg: the register);
   a register before r no listed binding holds there (a parameter's, outside the queue) a pair with first -1.  The pairs
   written, at most max.  O(n x rules x n) time (the class's rules a constant 16 at most), O(1) memory besides out */
extern int __cdecl bv_is_and_null_af(const void *first, const void *second) __asm__("FUN_004112bf");
extern unsigned char **register_rules_af __asm__("DAT_004bc610");
int inv_allocfreq_generate_order(const InvAllocBinding *b, int n, InvAllocPrecedence *out, int max)
{
  int k, j, m = 0;
  unsigned char **rule;
  if ( inv_rules_off("allocfreq_generate_order") )
    return 0;
  for ( k = 0; k < n; ++k )
  {
    int r = b[k].target, wanted = 0;
    if ( r < 0 || r >= 16 || !b[k].bits )
      continue;
    for ( j = 0; j < k && !wanted; ++j )
      wanted = b[j].owner && b[j].owner == b[k].owner && b[j].target == r;   /* (the owner's register an earlier binding of
                                                                                 it holds: wanted, its own precedences) */
    if ( wanted )
      continue;
    for ( rule = &register_rules_af; *rule && (*rule)[6] != r; ++rule )
    {
      int q = (*rule)[6], holder = -1, before = 0;
      if ( !(*(const unsigned int *)*rule & 1u << b[k].type_class) )
        continue;
      for ( j = 0; j < n; ++j )
        if ( j != k && b[j].target == q && b[j].bits && !bv_is_and_null_af(b[j].bits, b[k].bits) )
        {
          before |= j < k;
          if ( holder < 0 )
            holder = j;
        }
      if ( before )
        continue;   /* (held there by a binding the order places earlier) */
      if ( m < max )
        out[m].first = holder, out[m].second = k, out[m].reg = q, ++m;
    }
  }
  return m;
}
