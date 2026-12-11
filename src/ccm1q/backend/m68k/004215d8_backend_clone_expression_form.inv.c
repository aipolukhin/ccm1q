/* Inverse of backend_clone_expression_form (004215d8), from its code and its own recursion (a
   direct call: its records inline), parsed once in the code's order over the nodes' words (a
   journal: the tree before, each copy's and constructor's result as made, the trees after
   crunch, ccm_walk_temporary_register_nodes and trkenr_value) and the clone state (the memory
   class, the dependency mask, the registers taken): a null node none; an address-like node
   (class 0x86), a scaled index (92, 93) or opcode 5 none under a mode, else a scaled index
   rebuilt in place (copy_words8 of its operand's type, make_node 0x34 of its operands; for 92
   its scale copied (backend_copy_expression_node), negated and added, make_node 0x48; the node's
   words the new one's) and the node crunched (crunch, no rule); a register node (10) under a
   mode none for no register, its register's mask added to the dependency mask when the
   register is taken, else its tracked value (trkenr_value, none for none; its state after in
   its record); without a mode its temporaries materialized (ccm_walk_temporary_register_nodes
   with backend_materialize_expression, 0); the node copied (backend_copy_expression_node),
   below a leaf (class 0x10) its operands cloned into the copy (a unary node's (0x20) operand,
   a binary node's (0x40) two, others' three; under a mode none for a none), and under a mode
   a memory reference (19) with flags +8 bits 1 and 2 clear and ccm_qualifier_test(0x40, 1)
   false merges its class into the memory class (alias_class_merge of the type's byte +0x2c
   under flag 4, else of backend_type_class).  Without a mode the code changes no state (its
   callees may).  So the journal, the state before and the trace give the value, the state
   after and the copies' words (inv_backend_clone_expression_form_member: 1, 0, or -1 for a
   node the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_clone[98] __asm__("DAT_004bd5a0");
extern unsigned int register_masks_clone[24] __asm__("DAT_004bc490");
extern void __cdecl backend_materialize_expression_clone(void *node, int mode) __asm__("FUN_0042101d");

typedef struct { unsigned int pointer; InvNode node; } CloneNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  CloneNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k, callees;
  InvCloneState state;
} CloneState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const CloneNode *)a)->pointer, y = ((const CloneNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(CloneState *s, unsigned int pointer, const InvNode *node)
{
  CloneNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node;
  return 1;
}

static InvNode *node_of(CloneState *s, unsigned int pointer)
{
  CloneNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (its entries in record order) */
static int applied(CloneState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

/* the next record of the kind (of the first argument unless any); the journal applied after it */
static const InvDriverCall *take(CloneState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

/* a node copied: the copy's words its own but the word +0x18 */
static int copied(CloneState *s, unsigned int source, unsigned int *copy)
{
  const InvDriverCall *c;
  InvNode *n, *m;
  int status;
  if ( !(c = take(s, INV_DRIVER_COPY_NODE, source, 0, &status)) )
    return status;
  if ( !(n = node_of(s, source)) || !(m = node_of(s, c->value)) )
    return -1;
  if ( memcmp(n, m, 0x18) || memcmp((const char *)n + 0x1c, (const char *)m + 0x1c, sizeof(*n) - 0x1c) )
    return 0;
  *copy = c->value;
  return 1;
}

/* a scaled index (92, 93) rebuilt in place, then the node crunched */
static int crunched(CloneState *s, unsigned int node)
{
  const InvDriverCall *c;
  InvNode *n = node_of(s, node), *m;
  int opcode = (signed char)n->opcode_0a, status;
  if ( opcode == 92 || opcode == 93 )
  {
    unsigned int left = n->left_1c, right = n->right_20, type, sum, scale;
    if ( !(c = take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
      return status;
    if ( c->b != left )
      return 0;
    if ( !(m = node_of(s, left)) )
      return -1;
    if ( c->c != ((const unsigned int *)m)[0] || c->d != ((const unsigned int *)m)[1] )
      return 0;
    type = c->a;
    if ( !(c = take(s, INV_DRIVER_MAKE_NODE, 0x34, 0, &status)) )
      return status;
    if ( c->b != left || c->c != right || c->d != type )
      return 0;
    sum = c->value;
    if ( opcode == 92 )
    {
      if ( (status = copied(s, right, &scale)) != 1 )
        return status;
      m = node_of(s, scale), m->left_1c = -m->left_1c;   /* (the code's negation of the copy) */
      if ( !(c = take(s, INV_DRIVER_MAKE_NODE, 0x48, 0, &status)) )
        return status;
      if ( c->b != sum || c->c != scale || c->d != type )
        return 0;
      sum = c->value;
    }
    if ( !(m = node_of(s, sum)) )
      return -1;
    n = node_of(s, node), *n = *m;   /* (qmemcpy) */
  }
  if ( !(c = take(s, INV_DRIVER_CRUNCH, node, 0, &status)) )
    return status;
  if ( c->b || c->c || c->d || c->e || c->out )
    return 0;
  {
    unsigned int at_opcode = (unsigned int)(int)(signed char)n->opcode_0a, at_left = n->left_1c, at_right = n->right_20;   /* (its words at entry) */
    if ( !(c = take(s, INV_DRIVER_CRUNCH_STATE, at_opcode, 0, &status)) )
      return status;
    if ( c->b != at_left || c->c != at_right || c->out || c->value )
      return 0;
  }
  s->callees = 1;
  return 1;
}

static int cloned(CloneState *s, unsigned int node, int mode, unsigned int *value)
{
  const InvDriverCall *c;
  InvNode *n, *copy_words;
  unsigned int copy, operand, got_value;
  int opcode, flags, status, j, operands;
  *value = 0;
  if ( !node )
    return 1;
  if ( !(n = node_of(s, node)) )
    return -1;
  opcode = (signed char)n->opcode_0a;
  if ( (backend_opcode_class_flags_clone[opcode] & 0x86) || opcode == 92 || opcode == 93 || opcode == 5 )
  {
    if ( mode )
      return 1;
    if ( (status = crunched(s, node)) != 1 )
      return status;
    if ( !(n = node_of(s, node)) )
      return -1;
    opcode = (signed char)n->opcode_0a;
  }
  if ( opcode == 10 )
  {
    if ( mode )
    {
      unsigned int r = n->left_1c;
      if ( r == 0xffffffffu )
        return 1;
      if ( r >= 24 )
        return -1;
      if ( register_masks_clone[r] & s->state.registers_taken )
        s->state.dependency_mask |= register_masks_clone[r];
      else
      {
        if ( !(c = take(s, INV_DRIVER_FOLD_STEP, 0x48416e, 0, &status)) )
          return status;
        if ( c->b != node )
          return 0;
        s->state.memory_class = (unsigned char)c->e, s->state.dependency_mask = c->out;
        if ( !(node = c->value) )
          return 1;
      }
    }
    else
    {
      if ( !(c = take(s, INV_DRIVER_WALK_TEMPS, node, 0, &status)) )
        return status;
      if ( c->b != (unsigned int)backend_materialize_expression_clone || c->c )
        return 0;
      s->callees = 1;
    }
  }
  if ( (status = copied(s, node, &copy)) != 1 )
    return status;
  copy_words = node_of(s, copy);
  opcode = (signed char)copy_words->opcode_0a, flags = backend_opcode_class_flags_clone[opcode];
  if ( !(flags & 0x10) )
  {
    if ( mode && opcode == 19 && !(copy_words->flags_08 & 3) )
    {
      int class;
      if ( !(c = take(s, INV_DRIVER_QUALIFIER, copy, 0, &status)) )
        return status;
      if ( c->b != 0x40 || c->c != 1 )
        return 0;
      if ( !c->value )
      {
        copy_words = node_of(s, copy);
        if ( copy_words->flags_08 & 4 )
          class = (signed char)copy_words->unknown_2c;
        else
        {
          if ( !(c = take(s, INV_DRIVER_TYPE_CLASS, copy, 0, &status)) )
            return status;
          class = (signed char)c->value;
        }
        if ( !(c = take(s, INV_DRIVER_ALIAS_MERGE, (unsigned int)(int)(signed char)s->state.memory_class, 0, &status)) )
          return status;
        if ( c->b != (unsigned int)class )
          return 0;
        s->state.memory_class = (unsigned char)c->value;
      }
    }
    operands = flags & 0x20 ? 1 : flags & 0x40 ? 2 : 3;
    for ( j = 0; j < operands; ++j )
    {
      if ( !(n = node_of(s, node)) )   /* (the node's operand as the code reads it then) */
        return -1;
      operand = j == 0 ? n->left_1c : j == 1 ? n->right_20 : n->third_24;
      if ( (status = cloned(s, operand, mode, &got_value)) != 1 )
        return status;
      if ( mode && !got_value )
        break;
      copy_words = node_of(s, copy);
      *(j == 0 ? &copy_words->left_1c : j == 1 ? &copy_words->right_20 : &copy_words->third_24) = got_value;
    }
    if ( j < operands )   /* (none: the copy left as written) */
      return memcmp((const void *)copy, node_of(s, copy), sizeof(InvNode)) == 0;
  }
  if ( memcmp((const void *)copy, node_of(s, copy), sizeof(InvNode)) )
    return 0;
  *value = copy;
  return 1;
}

int inv_backend_clone_expression_form_member(const void *node, int mode, unsigned int value, const InvNodeAt *journal, int journal_count, const InvCloneState *before,
                                             const InvCloneState *after, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  CloneState s;
  unsigned int got = 0;
  int status;
  s.journal = journal, s.journal_count = journal_count, s.applied = 0, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(CloneNode)), s.calls = calls, s.count = count, s.k = 0, s.callees = 0, s.state = *before;
  status = !applied(&s) ? -1 : cloned(&s, (unsigned int)node, mode, &got);
  if ( status == 1 )
  {
    status = s.k == count && got == value;
    if ( mode )   /* (its own state changes; the registers taken unchanged) */
      status = status && s.state.memory_class == after->memory_class && s.state.dependency_mask == after->dependency_mask
               && after->registers_taken == before->registers_taken;
    else if ( !s.callees )   /* (no state change without its callees) */
      status = status && before->memory_class == after->memory_class && before->dependency_mask == after->dependency_mask
               && before->registers_taken == after->registers_taken;
  }
  tdestroy(s.root, kept);
  return status;
}
