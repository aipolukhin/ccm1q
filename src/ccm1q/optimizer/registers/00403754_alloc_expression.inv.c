/* Inverse of alloc_expression (00403754, an expression binding's register), from its code,
   parsed once in the code's order over the objects' words (a journal: the binding, its
   parents, its owner, the expression, the sequence counter at entry and whenever a record
   changed them) and the placed byte: the binding's threshold (cost_threshold of its kind and
   the placed byte; a chain of kind-18 parents adds weighted_cost of the default pair each)
   above its weighted score keeps it (1); else the registers available over its statements
   (avail_asn), a register of the expression's class (allocate_rule_register: the preserved
   class under flag 4, else backend_type_class) or none (1); a kind-2 binding consumes its
   parent's costs (consume_parent_cost of its counts, the first less one); the allocation
   recorded (record_allocation 97); the owner flagged placed (0x10) in the register; the
   expression cloned (backend_clone_expression_form 1) into a register load
   (ccm_make_register_load) appended at the owner's event (bb_acexp, the sequence counter
   incremented); the register's lives marked (mark_register_lives); the value 1 when the
   placed byte was set, else it is set and 0.  So the journal, the placed byte before and the
   trace give the value and the effects (inv_alloc_expression_member: 1, 0, or -1 for an
   object the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int default_cost_pair_alloc __asm__("DAT_004a4b68");
extern unsigned int sequence_alloc __asm__("DAT_004a1108");

typedef struct { unsigned int pointer, count, words[25]; } AeObject;
typedef struct
{
  const InvObjectAt *journal;
  int journal_count, applied;
  void *root;
  AeObject *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
} AeState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const AeObject *)a)->pointer, y = ((const AeObject *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int object_set(AeState *s, const InvObjectAt *entry)
{
  AeObject **found;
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

/* an object's word at a byte offset, 0 when the journal does not give it */
static unsigned int *word_at(AeState *s, unsigned int pointer, unsigned int offset)
{
  AeObject key, **found;
  key.pointer = pointer;
  if ( !(found = tfind(&key, &s->root, compare_pointer)) || offset / 4 >= (*found)->count )
    return 0;
  return &(*found)->words[offset / 4];
}

static int applied(AeState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !object_set(s, &s->journal[s->applied]) )
      return 0;
  return 1;
}

static const InvDriverCall *take(AeState *s, int kind, unsigned int a, int any, int *status)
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

static int byte_of(const unsigned int *w, unsigned int offset)
{
  return (int)(signed char)(*w >> (8 * (offset & 3)));
}

static int allocated(AeState *s, unsigned int binding, unsigned int node, int *placed, int *value, unsigned int *owner_out, int *register_out)
{
  const InvDriverCall *c;
  unsigned int *w, owner, clone, load, parent;
  int status, kind, threshold, register_id;
  *value = 1, *register_out = -1, *owner_out = 0;
  WORD(w, binding, 0x31);
  kind = byte_of(w, 0x31);
  TAKE(INV_DRIVER_COST_THRESHOLD, (unsigned int)kind);
  NEED(c->b == (unsigned int)*placed);
  threshold = (int)c->value;
  if ( kind == 18 )
  {
    WORD(w, binding, 0x34);
    for ( parent = *w; parent; parent = *w )
    {
      WORD(w, parent, 0x31);
      if ( byte_of(w, 0x31) != 18 )
        break;
      TAKE(INV_DRIVER_WEIGHTED_COST, 0);
      NEED(c->b == (unsigned int)&default_cost_pair_alloc);
      threshold += (int)c->value;
      WORD(w, parent, 0x34);
    }
  }
  WORD(w, binding, 0x48);
  if ( (int)*w < threshold )
    return 1;
  WORD(w, binding, 0x2c);
  TAKE(INV_DRIVER_AVAIL_ASN, *w);
  NEED(c->b == 1);
  WORD(w, node, 8);
  if ( *w & 4 )
  {
    WORD(w, node, 0x2c);
    TAKE(INV_DRIVER_ALLOCATE_RULE_REGISTER, (unsigned int)byte_of(w, 0x2c));
  }
  else
  {
    unsigned int type_class;
    TAKE(INV_DRIVER_TYPE_CLASS, node);
    type_class = c->value;
    TAKE(INV_DRIVER_ALLOCATE_RULE_REGISTER, (unsigned int)(int)(signed char)type_class);
  }
  NEED(c->b == 0xffffffffu && !c->c);
  if ( (register_id = (int)c->value) == -1 )
    return 1;
  if ( (kind & 7) == 2 )
  {
    unsigned int first, second;
    WORD(w, binding, 0x38);
    first = *w ? *w - 1 : 0;
    WORD(w, binding, 0x3c);
    second = *w;
    TAKE(INV_DRIVER_CONSUME_PARENT_COST, binding);
    NEED(c->b == first && c->c == second);
  }
  TAKE(INV_DRIVER_RECORD_ALLOCATION, binding);
  NEED(c->b == 97 && c->c == (unsigned int)register_id);
  WORD(w, binding, 0x18);
  owner = *w;
  WORD(w, owner, 0x14);
  *w |= 0x10;
  WORD(w, owner, 0x2c);
  *w = (unsigned int)register_id;
  TAKE(INV_DRIVER_CLONE, node);
  NEED(c->b == 1);
  clone = c->value;
  TAKE(INV_DRIVER_MAKE_REGISTER_LOAD, clone);
  NEED(c->b == (unsigned int)register_id);
  load = c->value;
  WORD(w, owner, 0x18);
  {
    unsigned int event = *w, *sequence;
    WORD(sequence, &sequence_alloc, 0);
    ++*sequence;
    TAKE(INV_DRIVER_BB_ACEXP, event);
    NEED(c->b == load && c->c == *sequence);
  }
  TAKE(INV_DRIVER_MARK_REGISTER_LIVES, 0);
  NEED(c->b == (unsigned int)register_id);
  *owner_out = owner, *register_out = register_id;
  if ( *placed )
    return 1;
  *placed = 1, *value = 0;
  return 1;
}

int inv_alloc_expression_member(const void *binding, const void *node, const void *placed, int placed_before, int placed_after, int value,
                                const InvObjectAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  AeState s;
  int status, got = 1, placed_model = (signed char)placed_before, register_id;
  unsigned int owner;
  (void)placed;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(AeObject)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : allocated(&s, (unsigned int)binding, (unsigned int)node, &placed_model, &got, &owner, &register_id);
  if ( status == 1 )
  {
    status = s.k == count && got == value && (signed char)placed_after == placed_model;
    if ( owner )   /* (the owner placed in the register) */
      status = status && (((const unsigned char *)owner)[0x14] & 0x10) && ((const int *)owner)[0x2c / 4] == register_id;
  }
  tdestroy(s.root, kept);
  return status;
}
