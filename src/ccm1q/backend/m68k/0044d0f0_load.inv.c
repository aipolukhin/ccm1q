/* Inverse of load (0044d0f0), from its code and its own recursion (a direct call: its records
   inline), parsed once in the code's order over the nodes' words (a journal: the tree before,
   the constructors' results as made, crunch's trees at entry and after, the trees after
   reuse_register_value, inst and the temporaries walk) and the load state (the registers
   taken, the expression root): a rule of node opcode 14 (+5) makes the node a push (33, flags
   clear) of its copy (backend_copy_expression_node; a scaled index rebuilt: copy_words8,
   make_node 0x34, for 92 the scale copied, negated, make_node 0x48) crunched (crunch, its
   flags but bit 0x80); else a scaled index rebuilt in place (copy_words48) and the node
   crunched by the rule; then until loaded: a register node (10) in the rule's register (+6)
   is loaded; one of none or of a matching reuse (reuse_register_matches) has its registers
   released (ccm_release_tree_registers, unless none), the register taken (tmpreg 0) and
   written; load_hook_false is 0; another node, unless flag 0x80, may be reused
   (reuse_register_value: the busy mask after) as a register busy and not taken: the rule's
   one restores the node to spill the conflicting temporaries
   (ccm_walk_temporary_register_nodes with ccm_spill_if_conflicting, conflict_register_mask
   the register's) and keeps it loaded; another one spills for the rule's register when busy
   (the old tree copied, released, freed: vfree of node_pool) and loads again with the register
   taken (flag 0x80; then invalidate_dependency_mask), a load releasing and freeing the old
   tree's copy; else the node restored, its type class (backend_type_class; class 19 its
   selector, backend_query_type_selector) chooses among load_rule_table's rules (class mask,
   selector set by strchr, ccm_rule_list_accepts_register of the rule's register,
   backend_match_operand_rule_list with the operand mask and the pending node published,
   backend_count_required_temporaries) after the conflicts' spill: a matching rule, or
   without flag 0x40 the first with another pending node, loads the register (tmpreg 0, the
   node's copy into ccm_make_register_load, copy_words48, inst of the rule with flags 0x14);
   none: a nested load 0, else without flag 0x40 the rules again with their pending loads
   (load 128) and then the table failure (an internal error).  So the journal, the state and
   the trace give the value, the state after and the node's words after
   (inv_load_member: 1, 0, or -1 for the debug dump, the table failure and a node the
   journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_37_load __asm__("DAT_004be677");
extern unsigned char backend_opcode_class_flags_load[98] __asm__("DAT_004bd5a0");
extern unsigned int register_masks_load[24] __asm__("DAT_004bc490");
extern const unsigned char *const *load_rule_table_load __asm__("DAT_004bd32c");
extern const char *type_selector_sets_load[] __asm__("PTR_DAT_004acff0");
extern void *node_pool_load __asm__("DAT_004a2b28");
extern void __cdecl ccm_spill_if_conflicting_load(void *node, int mode) __asm__("FUN_004211fb");

typedef struct { unsigned int pointer; InvNode node; } LoadNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  LoadNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int taken, expression_root;
} LoadState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const LoadNode *)a)->pointer, y = ((const LoadNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(LoadState *s, unsigned int pointer, const InvNode *node)
{
  LoadNode **found;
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

static InvNode *node_of(LoadState *s, unsigned int pointer)
{
  LoadNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (its entries in record order) */
static int applied(LoadState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

/* the next record of the kind (of the first argument unless any); the journal applied after it */
static const InvDriverCall *take(LoadState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

/* a node's copy (of the source unless any): the copy's words the given ones but the word +0x18 */
static int copied(LoadState *s, unsigned int source, int any, const InvNode *words, unsigned int *copy)
{
  const InvDriverCall *c;
  const InvNode *m;
  int status;
  if ( !(c = take(s, INV_DRIVER_COPY_NODE, source, any, &status)) )
    return status;
  if ( !(m = node_of(s, c->value)) )
    return -1;
  if ( memcmp(words, m, 0x18) || memcmp((const char *)words + 0x1c, (const char *)m + 0x1c, sizeof(*m) - 0x1c) )
    return 0;
  *copy = c->value;
  return 1;
}

/* a scaled index (92, 93) of these words rebuilt: base + index, for 92 less the scale's copy */
static int rebuilt(LoadState *s, const InvNode *index, unsigned int *sum)
{
  const InvDriverCall *c;
  const InvNode *base;
  unsigned int left = index->left_1c, right = index->right_20, type, scale;
  int opcode = (signed char)index->opcode_0a, status;
  if ( !(c = take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
    return status;
  if ( c->b != left )
    return 0;
  if ( !(base = node_of(s, left)) )
    return -1;
  if ( c->c != ((const unsigned int *)base)[0] || c->d != ((const unsigned int *)base)[1] )
    return 0;
  type = c->a;
  if ( !(c = take(s, INV_DRIVER_MAKE_NODE, 0x34, 0, &status)) )
    return status;
  if ( c->b != left || c->c != right || c->d != type )
    return 0;
  *sum = c->value;
  if ( opcode == 92 )
  {
    const InvNode *words;
    InvNode *m;
    if ( !(words = node_of(s, right)) )
      return -1;
    if ( (status = copied(s, right, 0, words, &scale)) != 1 )
      return status;
    m = node_of(s, scale), m->left_1c = -m->left_1c;   /* (the code's negation of the copy) */
    if ( !(c = take(s, INV_DRIVER_MAKE_NODE, 0x48, 0, &status)) )
      return status;
    if ( c->b != *sum || c->c != scale || c->d != type )
      return 0;
    *sum = c->value;
  }
  return node_of(s, *sum) ? 1 : -1;
}

/* crunch's tree at entry (the journal's next entries, in its walk's order: a leaf alone, a
   unary node's operand, a binary node's two, others' three) the nodes' words as made */
static int entry_tree(LoadState *s, unsigned int pointer)
{
  const InvNode *n;
  int flags, status;
  unsigned int left, right, third;
  if ( !pointer )
    return 1;
  if ( !(n = node_of(s, pointer)) )
    return -1;
  if ( s->applied >= s->journal_count || s->journal[s->applied].record != s->k || s->journal[s->applied].pointer != pointer
       || memcmp(&s->journal[s->applied].node, n, sizeof(*n)) )
    return 0;
  ++s->applied, flags = backend_opcode_class_flags_load[(signed char)n->opcode_0a];
  if ( flags & 0x10 )
    return 1;
  left = n->left_1c, right = n->right_20, third = n->third_24;
  if ( (status = entry_tree(s, left)) != 1 || (flags & 0x20) )
    return status;
  if ( (status = entry_tree(s, right)) != 1 || (flags & 0x40) )
    return status;
  return entry_tree(s, third);
}

/* a node crunched by the rule with the flags: its words at entry, its tree at entry, its tree after */
static int crunched(LoadState *s, unsigned int node, unsigned int rule, unsigned int flags)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  if ( !(c = take(s, INV_DRIVER_CRUNCH, node, 0, &status)) )
    return status;
  if ( c->b != rule || c->c != flags || c->d || c->e || c->out )
    return 0;
  if ( !(n = node_of(s, node)) )
    return -1;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_CRUNCH_STATE || s->calls[s->k].a != (unsigned int)(int)(signed char)n->opcode_0a )
    return 0;
  c = &s->calls[s->k++];
  if ( c->b != n->left_1c || c->c != n->right_20 || c->out || c->value )
    return 0;
  if ( (status = entry_tree(s, node)) != 1 )
    return status;
  return applied(s) ? 1 : -1;
}

/* the conflicting temporaries of the register spilled: its mask the conflict mask, the walk from the root */
static int spilled(LoadState *s, unsigned int target)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = take(s, INV_DRIVER_WALK_TEMPS, s->expression_root, 0, &status)) )
    return status;
  if ( c->b != (unsigned int)ccm_spill_if_conflicting_load || c->c )
    return 0;
  if ( !(c = take(s, INV_DRIVER_WALK_CONFLICT, register_masks_load[target], 0, &status)) )
    return status;
  return 1;
}

/* a copy of these words released and freed */
static int released(LoadState *s, const InvNode *words)
{
  const InvDriverCall *c;
  unsigned int copy;
  int status;
  if ( (status = copied(s, 0, 1, words, &copy)) != 1 )
    return status;
  if ( !(c = take(s, INV_DRIVER_RELEASE_TREE, copy, 0, &status)) || !(c = take(s, INV_DRIVER_VFREE, (unsigned int)node_pool_load, 0, &status)) )
    return status;
  return c->b == copy;
}

/* a load rule's turn: its class and selector, its register accepted, its operands matched
   (the published words), its temporaries counted */
typedef struct { int accepted, matched, needed; unsigned int pending_node, pending_rule; } LoadTurn;
static int turned(LoadState *s, const unsigned char *rule, const unsigned char *load_rule, unsigned int node, unsigned int bit, int selector, LoadTurn *t)
{
  const InvDriverCall *c;
  int status;
  t->accepted = 0;
  if ( !(*(const unsigned int *)load_rule & bit) || (selector && !strchr(type_selector_sets_load[load_rule[4]], selector)) )
    return 1;
  if ( !(c = take(s, INV_DRIVER_ACCEPTS_REGISTER, rule[6], 0, &status)) )
    return status;
  if ( c->b != *(const unsigned int *)(load_rule + 8) || c->c != bit || c->d != (unsigned int)selector )
    return 0;
  if ( !(t->accepted = c->value != 0) )
    return 1;
  if ( rule[6] >= 24 )
    return -1;
  if ( !(c = take(s, INV_DRIVER_MATCH_RULES, *(const unsigned int *)(load_rule + 12), 0, &status)) )
    return status;
  if ( c->b != node || c->c != register_masks_load[rule[6]] || c->d != 0xffffffffu || c->e != 0x20 )
    return 0;
  t->matched = c->value != 0;
  if ( !(c = take(s, INV_DRIVER_MATCH_PUBLISHED, 0, 1, &status)) )
    return status;
  t->pending_node = c->b, t->pending_rule = c->c;
  {
    unsigned int excluded = c->a | register_masks_load[rule[6]];
    if ( !(c = take(s, INV_DRIVER_COUNT_REQUIRED, load_rule[7], 0, &status)) )
      return status;
    if ( c->b != excluded )
      return 0;
    t->needed = (int)c->value;
  }
  return 1;
}

static int loaded(LoadState *s, unsigned int rule_pointer, unsigned int node, unsigned int flags, int *value);

/* the register loaded by the load rule: tmpreg, the node's copy loaded into the register, inst */
static int loaded_by(LoadState *s, const unsigned char *rule, unsigned int node, unsigned int load_rule, unsigned int effective, unsigned int target)
{
  const InvDriverCall *c;
  unsigned int copy, load_node;
  int status;
  (void)load_rule;
  if ( !(c = take(s, INV_DRIVER_TMPREG, (unsigned int)rule, 0, &status)) )
    return status;
  if ( c->b || c->c != rule[5] || c->d != target )
    return 0;
  if ( (status = copied(s, node, 0, node_of(s, node), &copy)) != 1 )
    return status;
  if ( !(c = take(s, INV_DRIVER_MAKE_REGISTER_LOAD, copy, 0, &status)) )
    return status;
  if ( c->b != target )
    return 0;
  load_node = c->value;
  if ( !(c = take(s, INV_DRIVER_COPY48, node, 0, &status)) )
    return status;
  if ( c->b != load_node )
    return 0;
  if ( !node_of(s, load_node) )
    return -1;
  *node_of(s, node) = *node_of(s, load_node);
  if ( !(c = take(s, INV_DRIVER_INST, 0, 1, &status)) )   /* (its rule list on the stack: the load rule and none) */
    return status;
  return c->b == node && !c->c && c->d == (effective | 0x14);
}

static int loaded(LoadState *s, unsigned int rule_pointer, unsigned int node, unsigned int flags, int *value)
{
  const unsigned char *rule = (const unsigned char *)rule_pointer;
  unsigned int nested = flags & 0x80, effective = flags & ~0x80u, target, chosen;
  InvNode *n;
  int status;
  *value = 0;
  if ( opt_37_load )
    return -1;   /* (the debug dump) */
  if ( !(n = node_of(s, node)) )
    return -1;
  if ( rule[5] == 14 )
  {
    unsigned int copy, sum;
    const InvNode *m;
    if ( (status = copied(s, node, 0, n, &copy)) != 1 )
      return status;
    n = node_of(s, node), n->opcode_0a = 33, n->flags_08 = 0;
    if ( !(m = node_of(s, copy)) )
      return -1;
    if ( (signed char)m->opcode_0a == 92 || (signed char)m->opcode_0a == 93 )
    {
      InvNode index = *m;
      if ( (status = rebuilt(s, &index, &sum)) != 1 )
        return status;
      node_of(s, node)->left_1c = sum;
    }
    else
      node_of(s, node)->left_1c = copy;
    if ( (status = crunched(s, node, 0, effective)) != 1 )
      return status;
    return *value = 1, 1;
  }
  if ( (signed char)n->opcode_0a == 92 || (signed char)n->opcode_0a == 93 )
  {
    unsigned int sum;
    const InvDriverCall *c;
    InvNode index = *n;
    if ( (status = rebuilt(s, &index, &sum)) != 1 )
      return status;
    if ( !(c = take(s, INV_DRIVER_COPY48, node, 0, &status)) )
      return status;
    if ( c->b != sum )
      return 0;
    *node_of(s, node) = *node_of(s, sum);
  }
  if ( (status = crunched(s, node, rule_pointer, effective)) != 1 )
    return status;
  for ( ;; )
  {
    const InvDriverCall *c;
    const unsigned char *const *cursor;
    LoadTurn t;
    unsigned int bit, fallback = 0;
    int opcode, selector;
    target = rule[6];
    if ( target >= 24 || !(n = node_of(s, node)) )
      return -1;
    opcode = (signed char)n->opcode_0a;
    if ( opcode == 10 )
    {
      unsigned int matches = 0;
      if ( n->left_1c == target )
        return *value = 1, 1;
      if ( n->left_1c != 0xffffffffu )
      {
        if ( !(c = take(s, INV_DRIVER_REUSE_MATCHES, node, 0, &status)) )
          return status;
        if ( c->b != target )
          return 0;
        matches = c->value;
      }
      if ( n->left_1c == 0xffffffffu || matches )
      {
        if ( n->left_1c != 0xffffffffu && !take(s, INV_DRIVER_RELEASE_TREE, node, 0, &status) )
          return status;
        if ( !(c = take(s, INV_DRIVER_TMPREG, rule_pointer, 0, &status)) )
          return status;
        if ( c->b || c->c != rule[5] || c->d != target )
          return 0;
        node_of(s, node)->left_1c = target;
        return *value = 1, 1;
      }
      /* (load_hook_false: 0) */
    }
    if ( opcode != 10 && !(effective & 0x80) )
    {
      InvNode before = *n;
      unsigned int busy, loaded_register;
      if ( !(c = take(s, INV_DRIVER_REUSE_VALUE, node, 0, &status)) )
        return status;
      busy = c->out;
      if ( !(n = node_of(s, node)) )
        return -1;
      if ( (signed char)n->opcode_0a == 10 )
      {
        if ( (loaded_register = n->left_1c) >= 24 )
          return -1;
        if ( (register_masks_load[loaded_register] & busy) && !(register_masks_load[loaded_register] & s->taken) )
        {
          int done;
          if ( loaded_register == target )
          {
            InvNode loaded_node = *n;
            *node_of(s, node) = before;
            if ( (status = spilled(s, target)) != 1 )
              return status;
            *node_of(s, node) = loaded_node, done = 1;
          }
          else
          {
            if ( register_masks_load[target] & busy )
            {
              InvNode after_spill = *n;
              *node_of(s, node) = before;
              if ( (status = spilled(s, target)) != 1 )
                return status;
              *node_of(s, node) = after_spill;
              if ( (status = released(s, &before)) != 1 )
                return status;
            }
            s->taken |= register_masks_load[loaded_register];
            if ( (status = loaded(s, rule_pointer, node, effective | 0x80, &done)) != 1 )
              return status;
            s->taken &= ~register_masks_load[loaded_register];
            if ( !take(s, INV_DRIVER_INVALIDATE_DEPENDENCY, register_masks_load[loaded_register], 0, &status) )
              return status;
          }
          if ( done )
          {
            if ( (status = released(s, &before)) != 1 )
              return status;
            return *value = 1, 1;
          }
        }
      }
      *node_of(s, node) = before;
    }
    if ( !(c = take(s, INV_DRIVER_TYPE_CLASS, node, 0, &status)) )
      return status;
    if ( (int)c->value < 0 || c->value >= 32 )
      return -1;
    bit = 1u << c->value, selector = 0;
    if ( c->value == 19 )
    {
      if ( !(c = take(s, INV_DRIVER_QUERY_SELECTOR, node, 0, &status)) )
        return status;
      selector = (int)c->value;
    }
    if ( (status = spilled(s, target)) != 1 )
      return status;
    for ( chosen = 0, cursor = load_rule_table_load; *cursor && !chosen; ++cursor )
    {
      if ( (status = turned(s, rule, *cursor, node, bit, selector, &t)) != 1 )
        return status;
      if ( t.accepted && t.needed != -1 && (!t.needed || !(effective & 0x40)) )
      {
        if ( t.matched )
          chosen = (unsigned int)*cursor;
        else if ( !fallback && t.pending_node && t.pending_node != node )
          fallback = (unsigned int)*cursor;
      }
    }
    if ( !chosen && !(effective & 0x40) )
      chosen = fallback;
    if ( !chosen )
    {
      if ( nested )
        return 1;   /* (value 0) */
      if ( effective & 0x40 )
        return -1;   /* (the table failure) */
      for ( cursor = load_rule_table_load; *cursor && !chosen; ++cursor )
      {
        int got;
        if ( (status = turned(s, rule, *cursor, node, bit, selector, &t)) != 1 )
          return status;
        if ( t.accepted && t.needed != -1 && t.pending_node )
        {
          if ( (status = loaded(s, t.pending_rule, t.pending_node, 128, &got)) != 1 )
            return status;
          if ( got )
            chosen = (unsigned int)*cursor;
        }
      }
      if ( !chosen )
        return -1;   /* (the table failure) */
    }
    if ( (status = loaded_by(s, rule, node, chosen, effective, target)) != 1 )
      return status;
  }
}

int inv_load_member(const void *rule, const void *node, int flags, int value, const InvLoadState *before, const InvLoadState *after, const InvNodeAt *journal,
                    int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  LoadState s;
  int status, got = 0;
  s.journal = journal, s.journal_count = journal_count, s.applied = 0, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(LoadNode)), s.calls = calls, s.count = count, s.k = 0;
  s.taken = before->registers_taken, s.expression_root = before->root;
  status = !applied(&s) ? -1 : loaded(&s, (unsigned int)rule, (unsigned int)node, (unsigned int)flags, &got);
  if ( status == 1 )
    status = s.k == count && got == value && s.taken == after->registers_taken
             && memcmp(node, node_of(&s, (unsigned int)node), sizeof(InvNode)) == 0;
  tdestroy(s.root, kept);
  return status;
}

/* ---------------------------------------------------------------------------------------------------------------
   The generating inverse of load (phase 12.2 task 7): the lines one load call wrote, its rule's register given
   (`target`: a register rule, +5 10, aux the register) -> the nodes it loaded (inv_load_generate), the code's branches
   in order:
     a node already in the register, or a temporary with none (REG -1: tmpreg, the register written): no lines (the
       caller's link gives those leaves: inv_inst_generate's unassigned variants);
     else crunch(node, rule) first (crunch 00421eaf with the rule wanted: the lines [0, u), link 6): a node it leaves
       in the target register ends the load (the loop's opcode-10 test: no more lines); else the first rule of
       load_rule_table (DAT_004bd32c) whose class mask holds the node's class, whose left list takes the register
       (ccm_rule_list_accepts_register 0044da7c) and whose right list matches the node (link 2) prints
       ASSIGN(REG target, node) through inst with the rule alone (flags 0x14: link 3, inv_inst_generate) on the
       lines [u, count): the node after crunch is that ASSIGN's right operand, crunch's preimages of it the node
       before (u 0: crunch printed nothing, the node itself); an earlier rule matching the node takes its classes (the
       first fit); with no matching rule the first with a pending operand (its loads inside that inst call, link 3).
   Time: link 3's on the lines [u, count) per table rule and split u, link 6's on [0, u); memory the sets (malloc). */
/* whether a rule list takes the register for a class (inv_ccm_rule_list_accepts_register: the registers its register
   rules reach for the type mask) */
static int takes_register(const void *list, int target, int type_class)
{
  InvValueSet registers;
  int k;
  registers.count = 0, registers.except = 0;
  inv_ccm_rule_list_accepts_register((unsigned char **)list, 1u << type_class, 0, 1, &registers);
  for ( k = 0; k < registers.count; ++k )
    if ( registers.value[k] == target )
      return 1;
  return 0;
}

/* the (table rule, split) pairs whose inst preimages are none, per (lines, count, busy registers, rule mode) while one
   outermost generation runs: load is asked again for other targets and states of the same lines, inst's memo answering
   an empty pair alike (inv_inst_generate_flags keys the same), so a pair found empty is not asked again.  The bits
   rule x count + split.  O(log keys) the lookup, O(1) a pair */
#define LOAD_NONE_RULES 256   /* (the table rules the bits cover; a later one is asked every time) */
extern int rule_mode_load __asm__("DAT_004b81c4");
void *tsearch(const void *key, void **root, int (*compare)(const void *, const void *));
void tdestroy(void *root, void (*free_node)(void *));
typedef struct
{
  char (*lines)[INV_LINE];
  int count, mode;
  unsigned int busy;
  InvGenState state;   /* (its blocked registers, known flag and wanted register: inv_gen_state_order) */
  unsigned char none[];
} LoadNone;
static void *load_none;
static int compare_load_none(const void *a, const void *b)
{
  const LoadNone *x = a, *y = b;
  int order;
  if ( x->lines != y->lines || x->count != y->count )
    return x->lines != y->lines ? (x->lines < y->lines ? -1 : 1) : x->count - y->count;
  if ( x->busy != y->busy )
    return x->busy < y->busy ? -1 : 1;
  if ( (order = inv_gen_state_order(&x->state, &y->state)) )
    return order;
  return x->mode - y->mode;
}
void inv_load_generate_reset(void)
{
  tdestroy(load_none, free), load_none = 0;
}
/* the empty pairs' bits of these lines for a table of `rules` (a new entry all clear), 0 none to be had.  O(log keys) */
static unsigned char *load_none_bits(char (*lines)[INV_LINE], int count, const InvGenState *state, int rules)
{
  LoadNone key, *entry, **slot;
  key.lines = lines, key.count = count, key.busy = state->busy, key.mode = rule_mode_load;
  key.state = *state;
  if ( (slot = tfind(&key, &load_none, compare_load_none)) )
    return (*slot)->none;
  if ( !(entry = calloc(1, (unsigned int)sizeof(LoadNone) + ((unsigned int)rules * (unsigned int)count + 7u) / 8u)) )
    return 0;
  *entry = key;
  if ( !(slot = tsearch(entry, &load_none, compare_load_none)) || *slot != entry )
    return free(entry), slot ? (*slot)->none : 0;
  return entry->none;
}

/* load's preimages (above).  O(table rules x splits) inst lookups the first time per lines (load_none_bits after), plus
   the preimages' cost */
int inv_load_generate(int target, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out, int max, int *total)
{
  const InvRule *const *table = (const InvRule *const *)load_rule_table_load;
  InvGenTree *assigns = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
  InvGenSet *set = malloc(sizeof(InvGenSet));
  int p, n = 0;
  *total = 0;
  if ( !assigns || !set || !table || count < 1 )
  {
    free(assigns), free(set);
    return 0;
  }
  set->count = set->total = 0;
  ++inv_gen_calls[4];
  inv_gen_enter();
  {
    /* crunch(node, rule) printed every line, the node left in the register */
    InvGenState wanted = *state;
    InvGenTree reg;
    InvGenNode r;
    int m, k, all;
    memset(&r, 0, sizeof(r));
    r.opcode = 10, r.classes = 0xffffffffu, r.value = target, r.sign = -1, r.left = r.right = -1;
    reg.count = 0, reg.after = -1, reg.root = inv_gen_add(&reg, &r);
    wanted.wanted = target;
    m = inv_crunch_generate(lines, count, &reg, reg.root, &wanted, assigns, INV_GEN_TREES, &all);
    for ( k = 0; k < m; ++k )
      if ( !inv_crunch_generate_is_load(&assigns[k], state) )
        inv_gen_put(set, &assigns[k]);   /* (load's node is an operand: no crunch load) */
  }
  int mode = rule_mode_load;
  InvGenState loading = *state;
  if ( target >= 0 && target < 16 && !inv_rules_off("load_target_busy") )
    loading.busy |= 1u << target;   /* (load 262-267: tmpreg 004213f1 takes the target register before inst of the load rule,
                    so the node's own pending operands are matched and loaded with it busy: `MOVE.L (A1),A0` for JSR (A0)
                    holds A0 while A1's and then A2's loads are chosen, `(*DevInfo[SysMode]->Dev2888Int)()`: A2 for the
                    index, MOVE.L D0,A2 / MOVE.L (_DevInfo,A2),A1; traced: the original compiler trace
                    analysis/phase12/traces/nc-int-v1.txt, the recorded example) */
  unsigned char *none = load_none_bits(lines, count, &loading, LOAD_NONE_RULES);
  for ( p = 0; table[p]; ++p )
  {
    const InvRule *rule = table[p];
    const InvRule *records[2];
    int m, k, all, u;
    records[0] = rule, records[1] = 0;
    for ( u = 0; u < count; ++u )
    {
    unsigned int bit = (unsigned int)p * (unsigned int)count + (unsigned int)u;
    if ( none && p < LOAD_NONE_RULES && mode == rule_mode_load && (none[bit >> 3] & 1u << (bit & 7)) )
      continue;   /* (an empty pair asked before) */
    m = inv_inst_generate(records, lines + u, count - u, &loading, assigns, INV_GEN_TREES, &all);
    if ( none && p < LOAD_NONE_RULES && mode == rule_mode_load && !m && !all )
      none[bit >> 3] |= (unsigned char)(1u << (bit & 7));
    for ( k = 0; k < m; ++k )
    {
      const InvGenTree *a = &assigns[k];
      const InvGenNode *root = &a->node[a->root];
      InvGenTree x;
      int e, c;
      if ( root->opcode != 51 || root->left < 0 || root->right < 0 || a->node[root->left].opcode != 10 || a->node[root->left].value != target )
        continue;   /* (ccm_make_register_load's ASSIGN(REG target, node)) */
      x.count = 0, x.after = -1;
      if ( (x.root = inv_gen_graft(&x, a, root->right)) < 0 )
        continue;
      /* the rule takes the node's class and the register for it */
      for ( c = 0; c < 32; ++c )
        if ( (x.node[x.root].classes & 1u << c) && !takes_register(rule->left_rules_08, target, c) )
          x.node[x.root].classes &= ~(1u << c);
      /* the first fit: an earlier table rule matching the node directly (its right list, the register) is the one */
      for ( e = 0; e < p && x.node[x.root].classes; ++e )
      {
        unsigned int taken = table[e]->type_class_mask_00 & inv_backend_match_operand_rule_list_accepts(table[e]->right_rules_0c, &x, x.root);
        for ( c = 0; c < 32; ++c )
          if ( (taken & 1u << c) && takes_register(table[e]->left_rules_08, target, c) )
            x.node[x.root].classes &= ~(1u << c);
      }
      if ( !x.node[x.root].classes )
        continue;
      if ( !u )
        inv_gen_put(set, &x);
      else
      {
        /* (the node before crunch: its preimages of the lines [0, u), the rule wanted) */
        InvGenTree *before = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
        InvGenState wanted = *state;
        int nb, b, every;
        wanted.wanted = target;
        nb = before ? inv_crunch_generate(lines, u, &x, x.root, &wanted, before, INV_GEN_TREES, &every) : 0;
        for ( b = 0; b < nb; ++b )
          inv_gen_put(set, &before[b]);
        free(before);
      }
    }
    }
  }
  inv_gen_leave();
  for ( p = 0; p < set->count && n < max; ++p )
    inv_gen_copy(&out[n++], &set->tree[p]);
  *total = set->total;
  free(assigns), free(set);
  return n;
}
