/* Inverse of instruction selection for one node: inst (0044db64) with its operand
   matcher (backend_match_operand_rule_list 0045e840), ccm_expand_rule (0046ddc0) and
   rputs (0046f698).  See inverse.h.

   Forward: inst takes the rule list of the node's opcode (rules_by_opcode), the first
   rule whose type mask, operand rule lists and temporaries fit prints its template
   with the operand texts, rputs writes the lines and an empty line.

   Inverse: the operands of the instruction text are parsed into the node subtrees that
   print them (registers, constants, (An), d(An), absolute addresses), the opcodes whose
   templates start with the mnemonic and the types of the size suffix are combined, and
   every candidate tree is checked by running inst on fresh nodes in a child process;
   trees the compiler rejects (the child does not exit normally) or that print other
   text are dropped. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern InvRule **rules_by_opcode[] __asm__("DAT_004bd260");
extern InvNode *__cdecl make_node(char opcode, int left, int right, InvType *type) __asm__("FUN_0040b6ba");
extern InvNode *__cdecl make_register_node(int reg, InvType *type) __asm__("FUN_00455541");
extern int __cdecl inst(InvRule **records, InvNode *node, void *wanted, unsigned int flags) __asm__("FUN_0044db64");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int registers_taken __asm__("DAT_004bdc24");
extern int busy_registers __asm__("DAT_004bdc48");
extern int scratch_registers_used __asm__("DAT_004bdca4");
extern int frame_size __asm__("DAT_004bdc20");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern char *__cdecl format_number(char *destination, unsigned int value, int is_signed) __asm__("FUN_0048f510");

/* --- trees ---------------------------------------------------------------------- */

int inv_inst_tree_add(InvTree *t, int opcode, int kind, int value, int left, int right)
{
  InvTreeNode *n;
  if ( t->count >= INV_TREE_NODES )
    return -1;
  n = &t->node[t->count];
  n->opcode = opcode;
  n->kind = kind;
  n->value = value;
  n->left = left;
  n->right = right;
  n->flags = 0;
  n->value2 = 0;
  n->converted = 0;
  return t->count++;
}

int inv_inst_tree_add_like(InvTree *t, const InvTreeNode *n, int left, int right)
{
  int i = inv_inst_tree_add(t, n->opcode, n->kind, n->value, left, right);
  if ( i >= 0 )
  {
    t->node[i].flags = n->flags;
    t->node[i].value2 = n->value2;
    t->node[i].converted = n->converted;
  }
  return i;
}

static InvType types[512];
/* the compiler's own types (a symbol's declared type and those derived from it), by
   registry index: kinds INV_TYPE | index */
static InvType type_registry[INV_TYPES];
static int type_registry_count;

int inv_inst_type_kind(const InvType *t)
{
  int k;
  if ( !t->derivation_table && !t->derivation_count && !t->derivation_index )
    return t->kind_qualifiers;
  if ( !t->derivation_count && (t->kind_qualifiers & 0xf) >= 1 && (t->kind_qualifiers & 0xf) <= 8 )
    return t->kind_qualifiers;   /* a basic type: its index and table words are not read (the
                                    converter copies them from a half-filled local) */
  if ( !t->derivation_table && t->derivation_count == 1 && t->derivation_index == -4 )
    return INV_POINTER | t->kind_qualifiers;
  {
    /* open addressing over the registry (slot: index + 1) */
    static int slots[4 * INV_TYPES];
    unsigned int h = ((unsigned int)t->kind_qualifiers * 2654435761u) ^ ((unsigned int)t->derivation_count << 8)
                     ^ ((unsigned int)(unsigned short)t->derivation_index << 16) ^ (unsigned int)t->derivation_table * 40503u;
    for ( k = (int)(h % (4 * INV_TYPES)); slots[k]; k = (k + 1) % (4 * INV_TYPES) )
    {
      const InvType *r = &type_registry[slots[k] - 1];
      if ( r->kind_qualifiers == t->kind_qualifiers && r->derivation_count == t->derivation_count
           && r->derivation_index == t->derivation_index && r->derivation_table == t->derivation_table )
        return INV_TYPE | (slots[k] - 1);
    }
    if ( type_registry_count >= INV_TYPES )
      return -1;
    type_registry[type_registry_count] = *t;
    slots[k] = type_registry_count + 1;
    return INV_TYPE | type_registry_count++;
  }
}

const InvType *inv_inst_kind_type(int kind);

static InvType *type_of(int kind)
{
  InvType *t;
  if ( kind & INV_TYPE )
    return &type_registry[kind & (INV_TYPES - 1)];
  t = &types[kind & 511];
  t->kind_qualifiers = (unsigned char)kind;
  t->derivation_count = (kind & INV_POINTER) ? 1 : 0;
  t->derivation_index = (kind & INV_POINTER) ? -4 : 0;
  t->derivation_table = 0;
  return t;
}

const InvType *inv_inst_kind_type(int kind)
{
  if ( inv_kind_family(kind) && (kind & INV_KIND_POINTER_TO) )
  {
    /* make_pointer_type of the kind: its inline form (the same type as a fresh table's) */
    static InvType pointer[4];
    static int next;
    const InvType *target = type_of(INV_KIND_FAMILY_TARGET(kind));
    InvType *p = &pointer[next++ & 3];
    p->kind_qualifiers = target->kind_qualifiers;
    p->derivation_count = target->derivation_count + 1;
    p->derivation_index = -4;
    p->derivation_table = target->derivation_table;
    return p;
  }
  if ( inv_kind_family(kind) )
    kind = INV_KIND_FAMILY_TARGET(kind);   /* a family: its kind's type */
  return type_of(kind);
}

/* Fresh nodes for a check, in a pool of this file (not the compiler's allocator: in
   the middle of a compilation it pages through the compiler's virtual memory, which a
   child process must not touch).  Same fields as make_node / make_register_node:
   type header, opcode at +0x0a, value or children at +0x1c/+0x20, the rest zero. */
void *malloc(unsigned int size);
void *memmove(void *, const void *, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int memcmp(const void *, const void *, unsigned int);
static InvNode *node_pool;   /* on the heap: the compiler's nodes live there too (a static
                                 address looks like one of its virtual-memory handles) */
static int node_pool_used;

static int keep_nodes;   /* set: each node allocated for good (inv_inst_tree_nodes) */

static InvNode *pool_node(int opcode, unsigned int left, unsigned int right, int kind, int flags)
{
  InvNode *n;
  int k;
  if ( keep_nodes )
    n = (InvNode *)malloc(sizeof(InvNode));
  else if ( !node_pool )
    node_pool = (InvNode *)malloc(256 * sizeof(InvNode));
  if ( !keep_nodes )
  {
    if ( node_pool_used >= 256 )
      node_pool_used = 0;
    n = &node_pool[node_pool_used++];
  }
  for ( k = 0; k < (int)(sizeof(*n) / 4); ++k )
    ((unsigned int *)n)[k] = 0;
  n->type = *type_of(kind);
  n->opcode_0a = (unsigned char)opcode;
  n->flags_08 = (unsigned short)flags;
  n->left_1c = left;
  n->right_20 = right;
  return n;
}

/* pool_node with the description's +0x2c */
static InvNode *described_node(const InvTreeNode *d, unsigned int left, unsigned int right)
{
  InvNode *n = pool_node(d->opcode, left, right, d->kind, d->flags);
  n->unknown_2c = (unsigned int)d->converted;
  return n;
}

/* a tree built into compiler nodes (the pool's, or kept: inv_inst_tree_nodes).  O(nodes) */
InvNode *inv_inst_tree_build(const InvTree *t, int index)
{
  const InvTreeNode *n = &t->node[index];
  if ( index == t->root )
    node_pool_used = 0;
  if ( n->opcode == OP_REG || n->opcode == OP_VARIABLE || n->opcode == OP_CONST || n->opcode == OP_SYMBOL )
    return described_node(n, (unsigned int)n->value, (unsigned int)n->value2);
  if ( n->opcode == OP_ARGUMENT_SEQUENCE )
  {
    /* a sequence: left then right, +0x24 its value */
    InvNode *l = inv_inst_tree_build(t, n->left), *r = inv_inst_tree_build(t, n->right), *q;
    q = described_node(n, (unsigned int)l, (unsigned int)r);
    q->third_24 = (unsigned int)n->value;
    return q;
  }
  if ( n->opcode == OP_CALL )
  {
    /* a call: the function at +0x1c (also at +0x20 when value2 is 1), the argument
       bytes to pop at +0x24 */
    InvNode *function = inv_inst_tree_build(t, n->left), *call;
    call = described_node(n, (unsigned int)function, n->value2 == 1 ? (unsigned int)function : 0);
    call->third_24 = (unsigned int)n->value;
    return call;
  }
  if ( n->opcode == OP_CONDITIONAL && n->right >= 0 && t->node[n->right].opcode == OP_COMMA )
  {
    /* (c ? a : b: the test at +0x1c, a at +0x20, b at +0x24, make_ternary_node 0040b717; the tree keeps a and b as a
       pair under the right, COMMA(a, b), inv_crunch_conditional_merge's) */
    const InvTreeNode *pair = &t->node[n->right];
    InvNode *q = described_node(n, (unsigned int)inv_inst_tree_build(t, n->left), (unsigned int)inv_inst_tree_build(t, pair->left));
    q->third_24 = (unsigned int)inv_inst_tree_build(t, pair->right);
    return q;
  }
  if ( n->opcode == OP_LNOT )
  {
    /* make_logical_not's node: +0x24 is 1 for !x, 0 for !!x */
    InvNode *q = described_node(n, n->left >= 0 ? (unsigned int)inv_inst_tree_build(t, n->left) : 0, 0);
    q->third_24 = (unsigned int)n->value;
    return q;
  }
  return described_node(n, n->left >= 0 ? (unsigned int)inv_inst_tree_build(t, n->left) : 0,
                        n->right >= 0 ? (unsigned int)inv_inst_tree_build(t, n->right) : 0);
}

/* a subtree of t added to out (its nodes copied, children first): the new root's index, -1 out full.  O(the subtree's
   nodes) */
int inv_inst_tree_graft(InvTree *out, const InvTree *t, int i)
{
  int l = -1, r = -1;
  if ( i < 0 )
    return -1;
  if ( t->node[i].left >= 0 && (l = inv_inst_tree_graft(out, t, t->node[i].left)) < 0 )
    return -1;
  if ( t->node[i].right >= 0 && (r = inv_inst_tree_graft(out, t, t->node[i].right)) < 0 )
    return -1;
  return inv_inst_tree_add_like(out, &t->node[i], l, r);
}

/* t built into compiler nodes that stay (the chain's statements) */
InvNode *inv_inst_tree_nodes(const InvTree *t)
{
  InvNode *n;
  keep_nodes = 1;
  n = inv_inst_tree_build(t, t->root);
  keep_nodes = 0;
  return n;
}

static int kind_class(int kind);
static int kind_signature(int kind);
int inv_inst_kind_signature(int kind)
{
  return kind_signature(kind);
}

/* a floating constant's kind: a known type of base 6..8 (float, double, long double) without derivations (a double's
   second word in value2 has any high byte, INV_VALUE_MOD's too: the recorded example's 0x401921FB 4D12D84A).  O(1) */
int inv_inst_kind_floating(int kind)
{
  const InvType *t;
  if ( kind < 0 || (kind & (INV_KIND_SET | INV_KIND_RETYPED)) || inv_rules_off("gen_literal_double_words") || !(t = inv_inst_kind_type(kind)) )
    return 0;
  return !t->derivation_count && (t->kind_qualifiers & 0x0f) >= 6 && (t->kind_qualifiers & 0x0f) <= 8;
}

int inv_inst_kind_class(int kind)
{
  return kind_class(kind);
}

/* equal up to the type representation: same opcodes and values, kinds of the same
   type class (backend_type_class), e.g. a qualified pointer and a plain one */
int inv_inst_tree_equivalent(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i];
  y = &b->node[j];
  if ( x->opcode != y->opcode || x->flags != y->flags || kind_signature(x->kind) != kind_signature(y->kind) )
    return 0;
  if ( (x->opcode == OP_REG || x->opcode == OP_VARIABLE || x->opcode == OP_CONST || x->opcode == OP_SYMBOL || x->opcode == OP_CALL || x->opcode == OP_ARGUMENT_SEQUENCE || x->opcode == OP_LNOT)
       && (x->value != y->value || x->value2 != y->value2) )
    return 0;
  return inv_inst_tree_equivalent(a, x->left, b, y->left) && inv_inst_tree_equivalent(a, x->right, b, y->right);
}

/* hashes of a subtree: exact (inv_inst_tree_equal) and by type-class signatures
   (inv_inst_tree_equivalent) */
static unsigned int tree_hash(const InvTree *t, int i, int by_signature)
{
  const InvTreeNode *n;
  unsigned int h;
  if ( i < 0 )
    return 0x9e3779b9u;
  n = &t->node[i];
  h = (unsigned int)n->opcode * 31u + (unsigned int)n->flags * 131u;
  h ^= (by_signature ? (unsigned int)kind_signature(n->kind) : (unsigned int)n->kind) * 2654435761u;
  if ( n->opcode == OP_REG || n->opcode == OP_VARIABLE || n->opcode == OP_CONST || n->opcode == OP_SYMBOL || n->opcode == OP_CALL || n->opcode == OP_ARGUMENT_SEQUENCE || n->opcode == OP_LNOT )
    h ^= (unsigned int)n->value * 40503u + (unsigned int)n->value2 * 9973u;
  h = (h << 7 | h >> 25) ^ tree_hash(t, n->left, by_signature) * 3u;
  h = (h << 11 | h >> 21) ^ tree_hash(t, n->right, by_signature) * 5u;
  return h;
}

unsigned int inv_inst_tree_hash(const InvTree *t, int i)
{
  return tree_hash(t, i, 0);
}

/* the same code: equivalent and with the same const/volatile qualifiers (volatile
   changes the code: MOVE.B #0 for CLR.B, no merged accesses) */
static int prints_alike(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i];
  y = &b->node[j];
  if ( x->opcode != y->opcode || x->flags != y->flags || kind_signature(x->kind) != kind_signature(y->kind)
       || (inv_inst_kind_type(x->kind)->kind_qualifiers & 0x80) != (inv_inst_kind_type(y->kind)->kind_qualifiers & 0x80) )
    return 0;
  if ( (x->opcode == OP_REG || x->opcode == OP_VARIABLE || x->opcode == OP_CONST || x->opcode == OP_SYMBOL || x->opcode == OP_CALL || x->opcode == OP_ARGUMENT_SEQUENCE || x->opcode == OP_LNOT)
       && (x->value != y->value || x->value2 != y->value2) )
    return 0;
  return prints_alike(a, x->left, b, y->left) && prints_alike(a, x->right, b, y->right);
}

int inv_inst_tree_equal(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i];
  y = &b->node[j];
  if ( x->opcode != y->opcode || x->flags != y->flags || x->kind != y->kind )
    return 0;
  if ( (x->opcode == OP_REG || x->opcode == OP_VARIABLE || x->opcode == OP_CONST || x->opcode == OP_SYMBOL || x->opcode == OP_CALL || x->opcode == OP_ARGUMENT_SEQUENCE || x->opcode == OP_LNOT)
       && (x->value != y->value || x->value2 != y->value2) )
    return 0;
  return inv_inst_tree_equal(a, x->left, b, y->left) && inv_inst_tree_equal(a, x->right, b, y->right);
}

/* Kind sets: a preimage whose nodes differ only in a node's kind (the sources of a
   retyping: any of several kinds, all else equal) is one tree whose node kind is a set,
   INV_KIND_SET | its index in an interned table (a set of one is the kind itself). */
#define INV_SET_POOL (1 << 20)
#define INV_SET_SLOTS 16384
static int set_pool[INV_SET_POOL], set_pool_used, set_count;
static int set_start[INV_SET_SLOTS], set_size[INV_SET_SLOTS], set_slot[2 * INV_SET_SLOTS];

int inv_inst_kind_set(const int *kinds, int n)
{
  int sorted[256], i, j, m = 0;
  unsigned int h = 2166136261u;
  if ( n <= 0 )
    return -1;
  /* sorted, without duplicates (nested sets flattened) */
  for ( i = 0; i < n; ++i )
  {
    const int *members;
    int c = inv_inst_kind_set_members(kinds[i], &members), q;
    for ( q = 0; q < c; ++q )
    {
      int k = members[q];
      for ( j = m; j > 0 && sorted[j - 1] > k; --j )
        ;
      if ( j > 0 && sorted[j - 1] == k )
        continue;
      if ( m >= 256 )
        return -1;
      memmove(&sorted[j + 1], &sorted[j], (m - j) * sizeof(int));
      sorted[j] = k;
      ++m;
    }
  }
  if ( m == 1 )
    return sorted[0];
  for ( i = 0; i < m; ++i )
    h = (h ^ (unsigned int)sorted[i]) * 16777619u;
  for ( i = (int)(h % (2 * INV_SET_SLOTS)); set_slot[i]; i = (i + 1) % (2 * INV_SET_SLOTS) )
  {
    int s = set_slot[i] - 1;
    if ( set_size[s] == m && !memcmp(&set_pool[set_start[s]], sorted, m * sizeof(int)) )
      return INV_KIND_SET | s;
  }
  if ( set_count >= INV_SET_SLOTS || set_pool_used + m > INV_SET_POOL )
    return -1;
  set_start[set_count] = set_pool_used;
  set_size[set_count] = m;
  memcpy(&set_pool[set_pool_used], sorted, m * sizeof(int));
  set_pool_used += m;
  set_slot[i] = set_count + 1;
  return INV_KIND_SET | set_count++;
}

/* the kinds of a kind or set: their count, *members pointing at them */
int inv_inst_kind_set_members(int kind, const int **members)
{
  static int single[64];
  static int next;
  if ( kind >= 0 && (kind & INV_KIND_SET) )
  {
    *members = &set_pool[set_start[kind & ~INV_KIND_SET]];
    return set_size[kind & ~INV_KIND_SET];
  }
  next = (next + 1) & 63;
  single[next] = kind;
  *members = &single[next];
  return 1;
}

extern int __cdecl family_compatible(const InvType *first, const InvType *second) __asm__("FUN_00489a91");
extern int __cdecl family_class(const InvType *type) __asm__("FUN_00486135");
extern int __cdecl family_byte_pointer(const InvType *type) __asm__("FUN_00485be3");

int inv_inst_kind_in(int pattern, int kind)
{
  const int *members;
  int n = inv_inst_kind_set_members(pattern, &members), i;
  for ( i = 0; i < n; ++i )
  {
    if ( members[i] == kind )
      return 1;
    if ( inv_kind_family(members[i]) && (members[i] & INV_KIND_POINTER_TO) && kind >= 0
         && !(kind & (INV_KIND_SET | INV_KIND_RETYPED | INV_KIND_BYTE_POINTER | INV_KIND_ANY_BYTE | INV_KIND_POINTER_TO)) )
    {
      /* make_pointer_type of the family's kind */
      InvType target = *inv_inst_kind_type(INV_KIND_FAMILY_TARGET(members[i])), source = *inv_inst_kind_type(kind);
      int code = target.kind_qualifiers & 0xf;
      if ( inv_make_variable_node_is_pointer_to(&source, &target) )
        return 1;
      /* a pointer to a basic type: the inline form, its table word the pointee's unused
         one (the compiler never reads it) */
      /* (the read's qualifiers, the high nibble, may differ: the read retyped after the
         dereference) */
      if ( !target.derivation_count && !(code >= 9 && code <= 12) && (source.kind_qualifiers & 0xf) == code
           && source.derivation_count == 1 && source.derivation_index == -4 )
        return 1;
      /* or a declared pointer to it (a cast's type: a table whose entry 0 is the pointer
         derivation {4, 0}) */
      if ( !target.derivation_count && !(code >= 9 && code <= 12) && (source.kind_qualifiers & 0xf) == code
           && source.derivation_count == 1 && source.derivation_index == 0 && source.derivation_table
           && inv_decay_operand_readable(source.derivation_table, 4) && *(const int *)source.derivation_table == 4 )
        return 1;
      continue;
    }
    if ( inv_kind_family(members[i]) && kind >= 0 && !(kind & (INV_KIND_SET | INV_KIND_RETYPED | INV_KIND_BYTE_POINTER | INV_KIND_ANY_BYTE)) )
    {
      /* a family: a pointer kind LABEL_139 retypes to its kind (a byte pointer only), or
         any byte pointer */
      InvType target = *inv_inst_kind_type(INV_KIND_FAMILY_TARGET(members[i])), source = *inv_inst_kind_type(kind);
      int ok = source.derivation_count != 0;
      if ( ok && !(members[i] & INV_KIND_ANY_BYTE) )
        ok = family_compatible(&target, &source) && (!target.derivation_count || family_class(&source) == family_class(&target));
                           /* (the class matters to a pointer target, case 256; an integer
                              target retypes any compatible pointer, LABEL_139) */
      if ( ok && (members[i] & (INV_KIND_BYTE_POINTER | INV_KIND_ANY_BYTE)) )
        ok = family_byte_pointer(&source);
      if ( ok )
        return 1;
    }
  }
  return 0;
}

/* inv_inst_tree_equal with the pattern's kind sets: each real kind in its node's set  (O(nodes)) */
int inv_inst_tree_matches(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i];
  y = &b->node[j];
  if ( x->opcode != y->opcode || !inv_flags_match(x->flags, y->flags) || !inv_inst_kind_in(x->kind, y->kind) )
    return 0;
  if ( x->opcode == OP_CONST && inv_value_family_of(x->kind, x->value2) )
  {
    int bits = x->value2 & 0xff;
    unsigned int mask = bits >= 32 ? 0xffffffffu : (1u << bits) - 1;
    if ( y->value2 || (((unsigned int)x->value ^ (unsigned int)y->value) & mask) || ((x->value2 & INV_VALUE_NONZERO) && !y->value) )
      return 0;
    return 1;
  }
  if ( (x->opcode == OP_REG || x->opcode == OP_VARIABLE || x->opcode == OP_CONST || x->opcode == OP_SYMBOL || x->opcode == OP_CALL || x->opcode == OP_ARGUMENT_SEQUENCE || x->opcode == OP_LNOT)
       && (x->value != y->value || x->value2 != y->value2) )
    return 0;
  if ( (x->flags & INV_FLAG_EITHER_ORDER) && inv_inst_tree_matches(a, x->left, b, y->right) && inv_inst_tree_matches(a, x->right, b, y->left) )
    return 1;
  return inv_inst_tree_matches(a, x->left, b, y->left) && inv_inst_tree_matches(a, x->right, b, y->right);
}

/* whether the compiler node n is the tree t's subtree i (opcodes, kinds, leaf values,
   children by the opcode's operands) */
int inv_inst_node_matches_tree(const InvNode *n, const InvTree *t, int i)
{
  const InvTreeNode *x;
  if ( !n || i < 0 )
    return !n && i < 0;
  x = &t->node[i];
  if ( n->opcode_0a != x->opcode || !inv_inst_kind_in(x->kind, inv_inst_type_kind(&n->type)) )
    return 0;
  if ( x->opcode == OP_CONST || x->opcode == OP_REG || x->opcode == OP_VARIABLE )
    return (int)n->left_1c == x->value && (x->opcode != OP_CONST || !x->value2 || (int)n->right_20 == x->value2);
  if ( x->opcode == OP_SYMBOL || x->opcode == OP_SYMBOL_PCREL )
    return (int)n->left_1c == x->value && (int)n->right_20 == x->value2;
  if ( x->right >= 0 )
    return inv_inst_node_matches_tree((const InvNode *)n->left_1c, t, x->left) && inv_inst_node_matches_tree((const InvNode *)n->right_20, t, x->right);
  return inv_inst_node_matches_tree((const InvNode *)n->left_1c, t, x->left);
}

/* the concrete trees of a tree with kind sets (at most max) */
int inv_inst_tree_expand(const InvTree *t, InvTree *out, int max)
{
  int i, count, q;
  if ( max < 1 )
    return 0;
  out[0] = *t;
  count = 1;
  for ( i = 0; i < t->count; ++i )
    if ( t->node[i].kind >= 0 && (t->node[i].kind & INV_KIND_SET) )
    {
      const int *members;
      int n = inv_inst_kind_set_members(t->node[i].kind, &members), c, done = count;
      for ( c = 0; c < done; ++c )
      {
        for ( q = 1; q < n && count < max; ++q )
        {
          out[count] = out[c];
          out[count].node[i].kind = members[q];
          ++count;
        }
        out[c].node[i].kind = members[0];
      }
    }
  return count;
}

/* the text of subtree `index` appended at *at, never past size - 1 (a long tree is cut) */
static void put_text(char *text, int *at, int size, const char *piece)
{
  while ( *piece && *at < size - 1 )
    text[(*at)++] = *piece++;
  text[*at] = 0;
}
static int kind_signature(int kind);
static int text_by_signature;   /* set: each kind printed as its signature (inv_inst_tree_signature_text) */
static void tree_text_at(const InvTree *t, int index, char *text, int *at, int size)
{
  char piece[300];
  InvTreeNode shown;
  const InvTreeNode *n;
  if ( index < 0 )
    return;
  n = &t->node[index];
  if ( text_by_signature )
  {
    shown = *n;
    shown.kind = kind_signature(n->kind);
    n = &shown;
  }
  if ( n->opcode == OP_REG )
    lib_sprintf(piece, "(REG:%x %d)", n->kind, n->value), put_text(text, at, size, piece);
  else if ( n->opcode == OP_SYMBOL )
    lib_sprintf(piece, "(SYM:%x/%x %.200s+%d)", n->kind, n->flags, inv_ccm_symbol_text_name(n->value), n->value2), put_text(text, at, size, piece);
  else if ( n->opcode == OP_VARIABLE )
    lib_sprintf(piece, "(VAR:%x %.200s)", n->kind, inv_ccm_symbol_text_name(n->value)), put_text(text, at, size, piece);
  else if ( n->opcode == OP_CONST && n->flags )
    lib_sprintf(piece, "(CONST:%x/%x %d)", n->kind, n->flags, n->value), put_text(text, at, size, piece);
  else if ( n->opcode == OP_CONST )
    lib_sprintf(piece, "(CONST:%x %d)", n->kind, n->value), put_text(text, at, size, piece);
  else if ( n->opcode == OP_CALL )
  {
    lib_sprintf(piece, "(CALL:%x ", n->kind), put_text(text, at, size, piece);
    tree_text_at(t, n->left, text, at, size);
    lib_sprintf(piece, " pop %d%s)", n->value, n->value2 == 1 ? " twice" : ""), put_text(text, at, size, piece);
  }
  else
  {
    if ( n->opcode == OP_LNOT )
      lib_sprintf(piece, "(%d!%d:%x ", n->opcode, n->value, n->kind);
    else
      lib_sprintf(piece, "(%d:%x ", n->opcode, n->kind);
    put_text(text, at, size, piece);
    tree_text_at(t, n->left, text, at, size);
    if ( n->right >= 0 )
      put_text(text, at, size, " "), tree_text_at(t, n->right, text, at, size);
    put_text(text, at, size, ")");
  }
}

void inv_inst_tree_text(const InvTree *t, int index, char *text, int size)
{
  int at = 0;
  text[0] = 0;
  tree_text_at(t, index, text, &at, size);
}

/* the text with each kind as its type-class signature (backend_type_class and size: kind_signature), the form
   inv_inst_tree_equivalent compares; it does not depend on the process's type registry, so trees of two
   compilations compare by it */
void inv_inst_tree_signature_text(const InvTree *t, int index, char *text, int size)
{
  int at = 0;
  text[0] = 0;
  text_by_signature = 1;
  tree_text_at(t, index, text, &at, size);
  text_by_signature = 0;
}

/* --- forward check -------------------------------------------------------------- */

/* Each check runs in a child process (fork): inst on fresh nodes writes its text to a
   file and the child exits.  A tree the compiler rejects ends the child another way
   (an internal error exits, a Linux-link trap exits, a bad pointer faults); the parent
   keeps its state, so every check starts from the same compiler state. */
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);
int open(const char *path, int flags, ...);
int dup2(int from, int to);
int setitimer(int which, const void *value, void *old);

static void copy_line(char *to, const char *from)
{
  int i = 0;
  while ( from[i] && i < INV_LINE - 1 )
  {
    to[i] = from[i];
    ++i;
  }
  to[i] = 0;
  inv_lines_register_names(to);   /* (the placeholders peep substitutes: their names) */
}

int close(int fd);
int prctl(int option, ...);
extern int (__cdecl *error_hook_before_message)(int) __asm__("DAT_004b58e0");

/* A compiler error in a check ends the child at once: the error path would print and
   leave through the runtime's exit, whose fflush(NULL) writes the stdio buffers the
   child inherited from the compilation into the parent's files. */
static int __cdecl child_error(int code)
{
  _exit(1);
  return 0;
}

/* Every forked check starts here: compiler errors end it without flushing, output goes
   to /dev/null.  The inherited descriptors stay open (the compiler still reads through
   them); `keep` is unused.  The child is not dumpable: a rejected tree that faults
   would otherwise start the system crash reporter (core_pattern pipe, apport), about
   0.4 s per faulting check. */
void inv_inst_child_begin_keep(int keep)
{
  int null = open("/dev/null", 1);
  prctl(4, 0);   /* PR_SET_DUMPABLE */
  error_hook_before_message = child_error;
  dup2(null, 1);
  dup2(null, 2);
  if ( null > 2 && null != keep )
    close(null);
}

void inv_inst_child_begin(void)
{
  inv_inst_child_begin_keep(-1);
}

/* the files of the checks: in /dev/shm (memory), named by the process that runs the
   inverse (children write the file their parent reads) */
int getpid(void);
const char *inv_inst_scratch_path(const char *name)
{
  static char paths[16][128], names[16][32];
  static int count, pid;
  int k, j;
  for ( k = 0; k < count; ++k )
  {
    for ( j = 0; name[j] && name[j] == names[k][j]; ++j )
      ;
    if ( !name[j] && !names[k][j] )
      return paths[k];
  }
  if ( !pid )
    pid = getpid();
  if ( count >= 16 )
    return "/dev/null";       /* (more names than any caller uses) */
  for ( j = 0; name[j] && j < 31; ++j )
    names[count][j] = name[j];
  names[count][j] = 0;
  lib_sprintf(paths[count], "/dev/shm/ccm1q-inverse-%d-%s", pid, name);
  return paths[count++];
}

int inv_probes, inv_probe_timeouts, inv_budget_exhausted;
int inv_inst_fork_counts[INV_FORK_SITES];
#define INV_INST_BUDGET 400   /* forward checks run, those ended by the alarm */

/* the tree printed by inst in a child (a loop ended by the child's CPU timer): its lines into out, their count, -1 a
   failure.  O(the forward run + its lines) */
int inv_inst_emit(const InvTree *tree, char (*out)[INV_LINE], int max)
{
  FILE *in;
  int n = 0, pid, status = -1;
  char line[INV_LINE + 8];
  if ( !rules_by_opcode[tree->node[tree->root].opcode] )
    return -1;
  const char *path = inv_inst_scratch_path("inst.s");
  ++inv_probes, ++inv_inst_fork_counts[INV_FORK_INST_EMIT];
  pid = fork();
  if ( pid == 0 )
  {
    InvNode *node;
    inv_inst_child_begin();
    {
      /* a tree the compiler loops on ends here: SIGVTALRM after 5 ms of the child's CPU time (a normal check
         takes under 1 ms; ITIMER_VIRTUAL, not the wall clock a loaded machine stretches) */
      extern int inv_context_set;
      int timer[4] = {0, 0, 0, 5000};
      if ( inv_context_set )
        timer[3] = 5000;    /* the same in a child of a whole compilation */
      setitimer(1, timer, 0);
    }           /* a rejected tree's error or trap message */
    node = inv_inst_tree_build(tree, tree->root);
    if ( !inv_context_set )
    {
      registers_taken = 0;
      busy_registers = 0;
      scratch_registers_used = (int)inv_context_shifted;   /* the shifted variables' (00421c63_codexp.inv.c) */
    }
    asm_output = lib_fopen(path, "w");
    inst(rules_by_opcode[tree->node[tree->root].opcode], node, 0, 0);
    lib_fclose(asm_output);
    _exit(0);
  }
  if ( pid < 0 || waitpid(pid, &status, 0) != pid || status != 0 )
  {
    inv_probe_timeouts += (status & 0x7f) == 26;   /* SIGVTALRM */
    return -1;
  }
  in = lib_fopen(path, "r");
  if ( !in )
    return -1;
  while ( lib_fgets(line, sizeof(line), in) )
  {
    if ( line[0] == '\n' )
      continue;              /* the empty line rputs ends each emission with */
    if ( n < max )
      copy_line(out[n], line);
    ++n;
  }
  lib_fclose(in);
  return n;
}

/* Checks in parallel: up to INV_PARALLEL children at once (the checks are independent:
   each starts from the parent's state), each writing its own file; results by index. */
void inv_codexp_child(const InvTree *tree, const char *path);

static void inst_child(const InvTree *tree, const char *path)
{
  extern int inv_context_set;
  InvNode *node = inv_inst_tree_build(tree, tree->root);
  if ( !inv_context_set )
  {
    registers_taken = 0;
    busy_registers = 0;
    scratch_registers_used = (int)inv_context_shifted;
  }
  asm_output = lib_fopen(path, "w");
  inst(rules_by_opcode[tree->node[tree->root].opcode], node, 0, 0);
  lib_fclose(asm_output);
}

/* the checks run in children, each under the child's CPU timer, their lines compared.  O(the checks' forward runs) */
void inv_inst_check_batch(InvCheck *checks, int n)
{
  static const char *slot_path[INV_PARALLEL];
  int slot_check[INV_PARALLEL], slot_pid[INV_PARALLEL], next = 0, running = 0, k;
  for ( k = 0; k < INV_PARALLEL; ++k )
  {
    char name[16];
    lib_sprintf(name, "check%d.s", k);
    slot_path[k] = inv_inst_scratch_path(name);
    slot_pid[k] = 0;
  }
  while ( next < n || running )
  {
    for ( k = 0; k < INV_PARALLEL && next < n; ++k )
      if ( !slot_pid[k] )
      {
        InvCheck *c = &checks[next];
        int pid;
        c->count = -1;
        if ( !c->codexp && !rules_by_opcode[c->tree->node[c->tree->root].opcode] )
        {
          ++next;
          continue;
        }
        ++inv_probes, ++inv_inst_fork_counts[c->codexp ? INV_FORK_BATCH_CODEXP : INV_FORK_BATCH_INST];
        pid = fork();
        if ( pid == 0 )
        {
          int timer[4] = {0, 0, 0, 5000};   /* a tree the compiler loops on: SIGVTALRM (the child's CPU time) */
          inv_inst_child_begin();
          setitimer(1, timer, 0);
          if ( c->codexp )
            inv_codexp_child(c->tree, slot_path[k]);
          else
            inst_child(c->tree, slot_path[k]);
          _exit(0);
        }
        if ( pid < 0 )
        {
          ++next;
          continue;
        }
        slot_pid[k] = pid;
        slot_check[k] = next++;
        ++running;
      }
    if ( running )
    {
      int status = -1, pid = waitpid(-1, &status, 0);
      for ( k = 0; k < INV_PARALLEL && slot_pid[k] != pid; ++k )
        ;
      if ( pid < 0 )
        break;
      if ( k == INV_PARALLEL )
        continue;
      slot_pid[k] = 0;
      --running;
      if ( status != 0 )
        inv_probe_timeouts += (status & 0x7f) == 26;
      else
      {
        InvCheck *c = &checks[slot_check[k]];
        FILE *in = lib_fopen(slot_path[k], "r");
        char line[INV_LINE + 8];
        c->count = 0;
        while ( in && lib_fgets(line, sizeof(line), in) )
        {
          if ( line[0] == '\n' )
            continue;
          if ( c->count < INV_CHECK_LINES )
            copy_line(c->lines[c->count], line);
          ++c->count;
        }
        if ( in )
          lib_fclose(in);
      }
    }
  }
}

/* --- operands -------------------------------------------------------------------- */

#define MAX_ALTERNATIVES 32
typedef struct
{
  int count;
  InvTree tree[MAX_ALTERNATIVES];   /* each: a subtree rooted at .root */
  int loaded[MAX_ALTERNATIVES];     /* came from an operand load: inst materialized it */
} Alternatives;

static int number(const char *text, int *value)
{
  int n = inv_format_number(text, value);
  return n > 0 && !text[n] ? 1 : 0;
}

static int address_register(const char *text)
{
  return text[0] == 'A' && text[1] >= '0' && text[1] <= '7' && !text[2] ? 8 + text[1] - '0' : -1;
}

int inv_inst_tree_equivalent(const InvTree *a, int i, const InvTree *b, int j);

/* one alternative per type-class signature: kinds of one class print alike (rules are
   chosen by class) */
static void add_alternative(Alternatives *a, const InvTree *t)
{
  int k;
  for ( k = 0; k < a->count; ++k )
    if ( !a->loaded[k] && prints_alike(&a->tree[k], a->tree[k].root, t, t->root) )
      return;
  if ( a->count < MAX_ALTERNATIVES )
  {
    a->loaded[a->count] = 0;
    a->tree[a->count++] = *t;
  }
}

static void add_loaded(Alternatives *a, const InvTree *t)
{
  if ( a->count < MAX_ALTERNATIVES )
  {
    a->loaded[a->count] = 1;
    a->tree[a->count++] = *t;
  }
}

/* subtrees printing one operand, typed `kind` (the access size) */
/* kinds of an address that is accessed as `kind`: int, or pointer to that kind (a
   pointer-typed access would need a pointer to pointer: not modelled) */
static int pointer_kind(const InvType *type);

static int address_kinds(int kind, int *out)
{
  out[0] = 4;
  out[1] = 10;               /* the pointer kind of the kind byte itself */
  out[2] = INV_POINTER | 4;  /* a pointer by its class representative (a pointer to
                                pointer, a table-described pointer) */
  if ( kind & INV_TYPE )
  {
    /* a compiler type: a pointer to it */
    out[3] = pointer_kind(inv_inst_kind_type(kind));
    return out[3] >= 0 ? 4 : 3;
  }
  if ( (kind & INV_POINTER) || (kind & 0x1f) == 4 )
    return 3;
  out[3] = INV_POINTER | (kind & 0xff);
  return 4;
}

static int starts(const char *text, const char *prefix);

/* a pointer to a compiler type, in make_pointer_type's inline form (one more
   derivation, index -4); -1 if the type has its own inline pointer already */
static int pointer_kind(const InvType *type)
{
  InvType p = *type;
  if ( type->derivation_index != 0 )
    return -1;
  p.derivation_count = type->derivation_count + 1;
  p.derivation_index = -4;
  return inv_inst_type_kind(&p);
}

/* a type with its outermost derivation taken off: a pointer's target, a function's
   result (the inline pointer, index -4, first) */
static int strip_kind(int kind)
{
  const InvType *f = inv_inst_kind_type(kind);
  InvType r = *f;
  if ( !(kind & INV_TYPE) || f->derivation_count < 1 || (f->derivation_index < 0 && f->derivation_index != -4) )
    return -1;
  r.derivation_count = f->derivation_count - 1;
  r.derivation_index = f->derivation_index == -4 ? 0 : f->derivation_index + 1;
  return inv_inst_type_kind(&r);
}

static int result_kind(int function)
{
  return strip_kind(function);
}

/* the kind of a pointer to `kind` (make_pointer_type's inline form; -1 if none) */
int inv_inst_pointer_kind_of(int kind)
{
  return pointer_kind(inv_inst_kind_type(kind));
}

/* the kind a pointer kind points to (-1 if not a pointer the registry knows) */
int inv_inst_pointee_kind(int kind)
{
  if ( (kind & INV_POINTER) && !(kind & INV_TYPE) )
    return kind & 0xff;
  return strip_kind(kind);
}

/* the declared types of the current function's own identifiers (inner scopes of the
   identifier table): a register or frame slot holds one of them; or (`functions`) the
   declared types of all named identifiers with a derivation table at index 0 (the
   functions: a register holding a function's address points to one of them) */
static int scope_kinds(int *out, int max, int functions)
{
  extern int identifier_buckets[256] __asm__("DAT_004bc820");
  int b, i, n = 0, k;
  for ( b = 0; b < 256; ++b )
    for ( i = identifier_buckets[b]; i; i = *(int *)(i + 32) )
      if ( functions ? !*(int *)(i + 12) && ((const InvType *)(i + 24))->derivation_count >= 1
                         && !((const InvType *)(i + 24))->derivation_index && ((const InvType *)(i + 24))->derivation_table
                     : *(unsigned short *)(i + 16) && *(unsigned char *)(i + 20) != 0x60 )
      {
        int kind = inv_inst_type_kind((const InvType *)(i + 24));
        for ( k = 0; k < n && out[k] != kind; ++k )
          ;
        if ( kind >= 0 && k == n && n < max )
          out[n++] = kind;
      }
  return n;
}

/* the pointers to functions the identifiers are declared (a function pointer variable's
   own type, derivations outermost first: a pointer, then 2 a function), each with its
   pointee (one derivation less): a register holding one calls through it */
extern int __cdecl derivation_kind_at_inst(const InvType *type_header, int index) __asm__("FUN_0048572d");
static int function_pointer_kinds(int *pointers, int *functions, int max)
{
  extern int identifier_buckets[256] __asm__("DAT_004bc820");
  int b, i, n = 0, k;
  for ( b = 0; b < 256; ++b )
    for ( i = identifier_buckets[b]; i; i = *(int *)(i + 32) )
    {
      const InvType *t = (const InvType *)(i + 24);
      InvType f;
      int kind, d0;
      if ( t->derivation_count < 2 || (d0 = derivation_kind_at_inst(t, 0)) == 2 || d0 == 3 || derivation_kind_at_inst(t, 1) != 2 )
        continue;
      kind = inv_inst_type_kind(t);
      for ( k = 0; k < n && pointers[k] != kind; ++k )
        ;
      if ( kind < 0 || k < n || n >= max )
        continue;
      f = *t;
      f.derivation_count = t->derivation_count - 1;
      f.derivation_index = t->derivation_index >= 0 ? t->derivation_index + 1 : 0;
      if ( (functions[n] = inv_inst_type_kind(&f)) >= 0 )
        pointers[n++] = kind;
    }
  return n;
}

static void operand(const char *text, int kind, Alternatives *a)
{
  InvTree t;
  int v, w, k, r, ak, akinds[4], frame;
  char inner[INV_LINE];
  a->count = 0;
  if ( text[0] == 'D' && text[1] >= '0' && text[1] <= '7' && !text[2] )
  {
    t.count = 0;
    t.root = inv_inst_tree_add(&t, OP_REG, kind, text[1] - '0', -1, -1);
    add_alternative(a, &t);
    return;
  }
  if ( (r = address_register(text)) >= 0 )
  {
    t.count = 0;
    t.root = inv_inst_tree_add(&t, OP_REG, kind, r, -1, -1);
    add_alternative(a, &t);
    return;
  }
  if ( text[0] == '#' && text[1] != '_' )
  {
    /* "#k", and "#-k" where the template itself wrote the '-' (SUBQ #-$r) */
    if ( number(text + 1, &v) )
    {
      t.count = 0;
      t.root = inv_inst_tree_add(&t, OP_CONST, kind, v, -1, -1);
      add_alternative(a, &t);
    }
    if ( text[1] == '-' && number(text + 2, &w) )
    {
      t.count = 0;
      t.root = inv_inst_tree_add(&t, OP_CONST, kind, -w, -1, -1);
      add_alternative(a, &t);
      if ( -w != v )
      {
        t.count = 0;
        t.root = inv_inst_tree_add(&t, OP_CONST, kind, w, -1, -1);
        add_alternative(a, &t);
      }
    }
    return;
  }
  /* a symbol "_name", "_name+N" (memory, or its address for PEA/LEA), "#_name" (its
     address): the entries of the identifier table printing as name */
  if ( text[0] == '_' || (text[0] == '#' && text[1] == '_') )
  {
    char name[INV_LINE];
    int entries[4], count, e, immediate = text[0] == '#', offset = 0, j;
    for ( j = 0, k = immediate + 1; text[k] && text[k] != '+' && text[k] != '(' && j < INV_LINE - 1; ++k )
      name[j++] = text[k];
    name[j] = 0;
    if ( text[k] == '+' && !number(text + k + 1, &offset) )
      return;
    if ( text[k] == '(' )
      return;
    count = inv_ccm_symbol_text_entries(name, entries, 4);
    for ( e = 0; e < count; ++e )
    {
      /* the symbol typed by its declaration (entry +0x18): the address a pointer to it */
      const InvType *declared = (const InvType *)(entries[e] + 24);
      int object = inv_inst_type_kind(declared), address = pointer_kind(declared);
      if ( object >= 0 && address >= 0 )
      {
        int sym;
        t.count = 0;
        sym = inv_inst_tree_add(&t, OP_SYMBOL, address, entries[e], -1, -1);
        t.node[sym].value2 = offset;
        if ( !immediate )
        {
          t.root = inv_inst_tree_add(&t, OP_INDIRECT, object, 0, sym, -1);
          add_alternative(a, &t);
          t.count = 1;
        }
        t.root = sym;
        add_alternative(a, &t);
      }
      int sk, skinds[5], n = address_kinds(kind, skinds);
      skinds[n++] = kind;
      for ( sk = 0; sk < n; ++sk )
      {
        int sym;
        t.count = 0;
        sym = inv_inst_tree_add(&t, OP_SYMBOL, skinds[sk], entries[e], -1, -1);
        t.node[sym].value2 = offset;
        if ( sk < n - 1 && !immediate )
        {
          t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, sym, -1);   /* the memory at the symbol */
          add_alternative(a, &t);
        }
        if ( sk == n - 1 || immediate )
        {
          t.root = sym;          /* the address */
          add_alternative(a, &t);
        }
      }
    }
    return;
  }
  /* "(An)" and "d(An)"; a frame offset "%-_998d(An)" (stack-pointer mode, the
     backend's operand table 004ac6bc: a constant flagged 8, its push-depth
     correction removed by frame_text), or a parameter's "%+d(An)" (constant_text
     00471302 prints a constant flagged 8 with '%' and, not negative, '+') */
  frame = starts(text, "%-_998") ? 6 : starts(text, "%+") ? 2 : 0;
  for ( k = frame; text[k] && text[k] != '('; ++k )
    inner[k - frame] = text[k];
  inner[k - frame] = 0;
  if ( text[0] == '%' && !frame )
    return;
  if ( text[k] == '(' )
  {
    char reg[16];
    int j = 0, d = 0, base;
    ++k;
    while ( text[k] && text[k] != ')' && j < 15 )
      reg[j++] = text[k++];
    reg[j] = 0;
    if ( text[k] == ')' && !text[k + 1] && reg[2] == ',' && !frame )
    {
      /* indexed "d(An,Rm.L)" / "d(An,Rm.W)" / with a scale "*s": the base plus the index
         register (scaled: shifted left), the displacement added outside or inside */
      char an[4], rm[4];
      int index, scale = 1, size_long = reg[6] == 'L', q, pi;
      an[0] = reg[0], an[1] = reg[1], an[2] = 0;
      rm[0] = reg[3], rm[1] = reg[4], rm[2] = 0;
      base = address_register(an);
      index = rm[0] == 'D' && rm[1] >= '0' && rm[1] <= '7' ? rm[1] - '0' : address_register(rm);
      if ( base < 0 || index < 0 || reg[5] != '.' || (reg[6] != 'L' && reg[6] != 'W') )
        return;
      if ( reg[7] == '*' && reg[8] >= '1' && reg[8] <= '8' && !reg[9] )
        scale = reg[8] - '0';
      else if ( reg[7] )
        return;
      if ( inner[0] && !number(inner, &d) )
        return;
      for ( ak = 0; ak < address_kinds(kind, akinds); ++ak )
        for ( pi = 0; pi < 2; ++pi )
        {
          int ix, sum, c;
          t.count = 0;
          r = inv_inst_tree_add(&t, OP_REG, pi ? 4 : akinds[ak], base, -1, -1);
          ix = inv_inst_tree_add(&t, OP_REG, size_long ? 4 : 3, index, -1, -1);
          if ( scale > 1 )
          {
            int shift = scale == 2 ? 1 : scale == 4 ? 2 : 3;
            ix = inv_inst_tree_add(&t, OP_LSHIFT, 4, 0, ix, inv_inst_tree_add(&t, OP_CONST, 4, shift, -1, -1));
          }
          for ( q = 0; q < (d ? 3 : 1); ++q )
          {
            InvTree u = t;
            int x = ix;
            if ( d && q == 1 )
              x = inv_inst_tree_add(&u, OP_ADD, 4, 0, x, inv_inst_tree_add(&u, OP_CONST, 4, d, -1, -1));   /* d inside the index */
            sum = inv_inst_tree_add(&u, OP_ADD, akinds[ak], 0, r, x);
            if ( d && q != 1 )
            {
              c = inv_inst_tree_add(&u, OP_CONST, 4, d, -1, -1);
              sum = q == 0 ? inv_inst_tree_add(&u, OP_ADD, akinds[ak], 0, sum, c) : inv_inst_tree_add(&u, OP_ADD, akinds[ak], 0, c, sum);
            }
            u.root = inv_inst_tree_add(&u, OP_INDIRECT, kind, 0, sum, -1);
            if ( u.root >= 0 )
              add_alternative(a, &u);
          }
        }
      return;
    }
    if ( text[k] != ')' || text[k + 1] || (base = address_register(reg)) < 0 )
      return;
    if ( frame )
    {
      /* the compiler's frame address: ADD(A7 typed int, offset), the ADD typed as the
         address, or as the node (LEA) */
      int kinds[6], count = address_kinds(kind, kinds), c;
      if ( inner[0] && !number(inner, &d) )
        return;
      for ( ak = 0; ak < count + 1; ++ak )
      {
        int add_kind = ak < count ? kinds[ak] : kind;
        t.count = 0;
        r = inv_inst_tree_add(&t, OP_REG, 4, base, -1, -1);
        c = inv_inst_tree_add(&t, OP_CONST, 4, d, -1, -1);
        t.node[c].flags = 8;
        v = inv_inst_tree_add(&t, OP_ADD, add_kind, 0, r, c);
        if ( ak < count )
          t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, v, -1);
        else
          t.root = v;          /* the address itself (LEA, PEA) */
        add_alternative(a, &t);
        if ( ak == count && kind != 4 )
        {
          t.node[v].kind = 4;
          add_alternative(a, &t);
        }
      }
      return;
    }
    for ( ak = 0; ak < address_kinds(kind, akinds); ++ak )
    {
      if ( !inner[0] && !frame )
      {
        t.count = 0;
        r = inv_inst_tree_add(&t, OP_REG, akinds[ak], base, -1, -1);
        t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, r, -1);
        add_alternative(a, &t);
        continue;
      }
      if ( inner[0] && number(inner, &d) && akinds[ak] != 4 )
      {
        /* the base register typed int under the address's ADD (an address register
           holding a pointer computed as an integer) */
        int c;
        t.count = 0;
        r = inv_inst_tree_add(&t, OP_REG, 4, base, -1, -1);
        c = inv_inst_tree_add(&t, OP_CONST, 4, d, -1, -1);
        v = inv_inst_tree_add(&t, OP_ADD, akinds[ak], 0, r, c);
        t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, v, -1);
        add_alternative(a, &t);
      }
      if ( inner[0] && !number(inner, &d) )
        return;
      for ( j = 0; j < 2; ++j )
      {
        int c;
        t.count = 0;
        r = inv_inst_tree_add(&t, OP_REG, akinds[ak], base, -1, -1);
        c = inv_inst_tree_add(&t, OP_CONST, 4, d, -1, -1);
        t.node[c].flags = frame ? 8 : 0;
        v = j ? inv_inst_tree_add(&t, OP_ADD, akinds[ak], 0, c, r) : inv_inst_tree_add(&t, OP_ADD, akinds[ak], 0, r, c);
        t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, v, -1);
        add_alternative(a, &t);
        if ( ak == 0 )
        {
          /* the address itself (LEA d(An),Am / PEA d(An)): ADD typed like the node */
          t.count = 0;
          r = inv_inst_tree_add(&t, OP_REG, kind, base, -1, -1);
          c = inv_inst_tree_add(&t, OP_CONST, 4, d, -1, -1);
          t.node[c].flags = frame ? 8 : 0;
          t.root = j ? inv_inst_tree_add(&t, OP_ADD, kind, 0, c, r) : inv_inst_tree_add(&t, OP_ADD, kind, 0, r, c);
          add_alternative(a, &t);
          t.count = 0;
          r = inv_inst_tree_add(&t, OP_REG, 4, base, -1, -1);
          c = inv_inst_tree_add(&t, OP_CONST, 4, d, -1, -1);
          t.node[c].flags = frame ? 8 : 0;
          t.root = j ? inv_inst_tree_add(&t, OP_ADD, kind, 0, c, r) : inv_inst_tree_add(&t, OP_ADD, kind, 0, r, c);
          add_alternative(a, &t);
        }
      }
    }
    return;
  }
  /* absolute address */
  if ( number(text, &v) )
    for ( ak = 0; ak < address_kinds(kind, akinds); ++ak )
    {
      t.count = 0;
      r = inv_inst_tree_add(&t, OP_CONST, akinds[ak], v, -1, -1);
      t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, r, -1);
      add_alternative(a, &t);
    }
}

/* a's subtree grafted into t; returns its index */
static int graft(InvTree *t, const InvTree *a, int index)
{
  const InvTreeNode *n = &a->node[index];
  int l = n->left >= 0 ? graft(t, a, n->left) : -1;
  int r = n->right >= 0 ? graft(t, a, n->right) : -1;
  return inv_inst_tree_add_like(t, n, l, r);
}

/* --- instruction ----------------------------------------------------------------- */

/* a node codexp can take as a whole statement: assignments, in-place operators, push,
   test, in-place unary operators */
static int statement_opcode(int op)
{
  return (op >= OP_ASSIGN && op <= OP_MOD_ASSIGN) || (op >= OP_RSHIFT_ASSIGN && op <= OP_OR_ASSIGN) || op == OP_PUSH || op == OP_TEST
         || op == OP_NEG_IN_PLACE || op == OP_COMPL_IN_PLACE;
}

static int starts(const char *text, const char *prefix)
{
  while ( *prefix )
    if ( *text++ != *prefix++ )
      return 0;
  return 1;
}

static int same_lines(char (*a)[INV_LINE], char (*b)[INV_LINE], int count)
{
  int i, k;
  for ( i = 0; i < count; ++i )
    for ( k = 0; a[i][k] || b[i][k]; ++k )
      if ( a[i][k] != b[i][k] )
        return 0;
  return 1;
}

/* An operand load "\tMOVE.s\t<src>,<Rk>" emitted before the main template (inst
   materializes a deferred operand into a register first). */
typedef struct
{
  int kind;
  char source[INV_LINE], target[8];
} Load;
static Load load[8];
static int loads;

/* a push of a helper call's argument: "\tPEA\tX" (an address, kind -1) or
   "\tMOVE.L\tX,-(A7)" (a pointer value) */
static int push_line(const char *line, Load *l)
{
  int i, k, depth = 0, comma = -1;
  if ( starts(line, "\tPEA\t") )
  {
    for ( k = 0, i = 5; line[i] && line[i] != '\n' && k < INV_LINE - 1; ++i )
      l->source[k++] = line[i];
    l->source[k] = 0;
    l->kind = -1;
    lib_sprintf(l->target, "-(A7)");
    return 1;
  }
  if ( !starts(line, "\tMOVE.L\t") )
    return 0;
  for ( i = 8; line[i] && line[i] != '\n'; ++i )
  {
    if ( line[i] == '(' )
      ++depth;
    if ( line[i] == ')' )
      --depth;
    if ( line[i] == ',' && !depth )
      comma = i;
  }
  if ( comma < 0 || !starts(line + comma, ",-(A7)\n") )
    return 0;
  for ( k = 0, i = 8; i < comma && k < INV_LINE - 1; ++i )
    l->source[k++] = line[i];
  l->source[k] = 0;
  l->kind = 4;
  lib_sprintf(l->target, "-(A7)");
  return 1;
}

static int load_line(const char *line, Load *l)
{
  int i, k, depth = 0, comma = -1, n;
  int from = 8;
  if ( starts(line, "\tMOVEQ.L\t") )
    from = 9;
  else if ( !starts(line, "\tMOVE.") || line[7] != '\t' )
    return 0;
  l->kind = from == 9 ? 4 : line[6] == 'B' ? 2 : line[6] == 'W' ? 3 : 4;
  for ( i = from; line[i] && line[i] != '\n'; ++i )
  {
    if ( line[i] == '(' )
      ++depth;
    if ( line[i] == ')' )
      --depth;
    if ( line[i] == ',' && !depth )
      comma = i;
  }
  if ( comma < 0 )
    return 0;
  for ( k = 0, n = from; n < comma && k < INV_LINE - 1; ++n )
    l->source[k++] = line[n];
  l->source[k] = 0;
  for ( k = 0, n = comma + 1; line[n] && line[n] != '\n' && k < 7; ++n )
    l->target[k++] = line[n];
  l->target[k] = 0;
  return (l->target[0] == 'D' || l->target[0] == 'A') && l->target[1] >= '0' && l->target[1] <= '7' && !l->target[2];
}

/* the operand's subtrees; for a register an earlier load wrote, also the loaded
   value's; a bare number is an immediate (templates write the '#') or an address */
static void operand_or_load(const char *text, int kind, Alternatives *a)
{
  static Alternatives loaded;
  int k, x, v;
  operand(text, kind, a);
  if ( number(text, &v) && a->count < MAX_ALTERNATIVES )
  {
    InvTree t;
    t.count = 0;
    t.root = inv_inst_tree_add(&t, OP_CONST, kind, v, -1, -1);
    add_alternative(a, &t);
    if ( v >= 0 && v < 32 )
    {
      /* $% and $~ print the lowest set bit of a constant or of its complement */
      t.count = 0;
      t.root = inv_inst_tree_add(&t, OP_CONST, kind, (int)(1u << v), -1, -1);
      add_alternative(a, &t);
      t.count = 0;
      t.root = inv_inst_tree_add(&t, OP_CONST, kind, (int)~(1u << v), -1, -1);
      add_alternative(a, &t);
    }
  }
  /* a base register that an earlier load copied from another address register */
  for ( k = loads - 1; k >= 0; --k )
  {
    int j, p = -1;
    char replaced[INV_LINE];
    if ( load[k].target[0] != 'A' || load[k].source[0] != 'A' || load[k].source[2] )
      continue;
    for ( j = 0; text[j]; ++j )
      if ( text[j] == '(' && text[j + 1] == load[k].target[0] && text[j + 2] == load[k].target[1] )
        p = j + 1;
    if ( p < 0 )
      continue;
    for ( j = 0; text[j] && j < INV_LINE - 1; ++j )
      replaced[j] = text[j];
    replaced[j] = 0;
    replaced[p + 1] = load[k].source[1];
    operand(replaced, kind, &loaded);
    for ( x = 0; x < loaded.count; ++x )
      add_alternative(a, &loaded.tree[x]);
  }
  for ( k = loads - 1; k >= 0; --k )
  {
    if ( text[0] != load[k].target[0] || text[1] != load[k].target[1] || text[2] )
      continue;
    operand(load[k].source, kind, &loaded);
    for ( x = 0; x < loaded.count; ++x )
      add_loaded(a, &loaded.tree[x]);
    if ( number(load[k].source + (load[k].source[0] == '#'), &v) )
    {
      InvTree t;
      t.count = 0;
      t.root = inv_inst_tree_add(&t, OP_CONST, kind, v, -1, -1);
      add_loaded(a, &t);
    }
    break;
  }
}

static const char *unedit(const char *text, int edit, char *out);

/* ccm_edit_displacement's (0041ff4c) text for an address edit of `edit` bytes, from its
   code: "(An)" (a register indirection, A or a placeholder) gets the number in front,
   "N(An)"; any other text "+N" after its first element (the leading ( ) , skipped, then
   up to the next ( ) , or the end): "d(An)" -> "d+N(An)", "%-_998d(An)" ->
   "%-_998d+N(An)", "ADDR" -> "ADDR+N", "(d,An)" -> "(d+N,An)" */
static int edit_insert_point(const char *text, int *plain)
{
  int p = 0;
  *plain = text[0] == '(' && (text[1] == 'A' || (text[1] == '&' && text[2] && text[3] == '&'));
  if ( *plain )
    return 0;
  while ( text[p] == '(' || text[p] == ')' || text[p] == ',' )
    ++p;
  while ( text[p] && text[p] != '(' && text[p] != ')' && text[p] != ',' )
    ++p;
  return p;
}

static const char *edited(const char *text, int edit, char *out)
{
  int plain, p = edit_insert_point(text, &plain);
  char digits[32];
  format_number(digits, (unsigned int)edit, 0);
  if ( plain )
    lib_sprintf(out, "%s%s", digits, text);
  else
    lib_sprintf(out, "%.*s+%s%s", p, text, digits, text + p);
  return out;
}

/* Template matching: literal characters, holes $l $r (optionally ":z"), $1..$9
   (temporary registers) and $0; region braces vanish (rputs), $( $) are braces.
   Other directives: the rule is not handled.  Bindings: hole texts. */
typedef struct
{
  char left[INV_LINE], right[INV_LINE], temp[9][8];
  int has_left, has_right;
  int left_edit, right_edit;   /* $l:xN / $r:xN: the displacement added to the operand */
  int left_now, right_now;     /* this occurrence's edit */
  char zero[INV_LINE];         /* $0: the leaf value's text (operand rules) */
  char left_region[2][INV_LINE], right_region[2][INV_LINE];   /* $l:1 $l:2 $r:1 $r:2: the
                                  operand's regions (a double constant's two words) */
} Binding;

static int match(const char *t, const char *x, Binding *b)
{
  for ( ;; )
  {
    if ( *t == '{' || *t == '}' )
    {
      ++t;
      continue;
    }
    if ( *t == '$' )
    {
      char d = t[1], *slot = 0;
      int is_temp = 0, is_region = 0, k;
      if ( d == '(' || d == ')' )
      {
        if ( *x != (d == '(' ? '{' : '}') )
          return 0;
        t += 2;
        ++x;
        continue;
      }
      if ( d == 'l' || d == 'r' )
      {
        slot = d == 'l' ? b->left : b->right;
        t += 2;
        if ( t[0] == ':' && t[1] == 'z' )
          t += 2;
        if ( t[0] == ':' && t[1] == 'x' )
        {
          /* address edit: hexadecimal displacement, then ';' or the end */
          int edit = 0, digit;
          t += 2;
          for ( ;; )
          {
            digit = *t >= '0' && *t <= '9' ? *t - '0' : *t >= 'A' && *t <= 'F' ? *t - 'A' + 10 : *t >= 'a' && *t <= 'f' ? *t - 'a' + 10 : -1;
            if ( digit < 0 )
              break;
            edit = edit * 16 + digit;
            ++t;
          }
          if ( *t == '%' )
          {
            /* inserted text "%-4%": the push-depth correction a frame offset gets
               after pushes; the text matched has it removed (frame_correction) */
            for ( ++t; *t && *t != '%'; ++t )
              ;
            if ( *t == '%' )
              ++t;
          }
          if ( *t == ';' )
            ++t;
          if ( d == 'l' )
            b->left_now = edit;
          else
            b->right_now = edit;
        }
        else if ( d == 'l' )
          b->left_now = 0;
        else
          b->right_now = 0;
        if ( t[0] == ':' && t[1] == '0' )
          t += 2;            /* region 0: the whole text */
        if ( t[0] == ':' && (t[1] == '1' || t[1] == '2') )
        {
          /* region selection: one region of the operand's text */
          slot = d == 'l' ? b->left_region[t[1] - '1'] : b->right_region[t[1] - '1'];
          is_region = 1;
          t += 2;
        }
        else if ( t[0] == ':' )
          return 0;          /* another selection: not handled */
      }
      else if ( d == 'x' || d == 'y' )
      {
        /* the call fragments (0046772f: "BSR\t" and the empty suffix) */
        extern const char *ccm_fragment_x __asm__("DAT_004bcd00");
        extern const char *ccm_fragment_y __asm__("DAT_004bcd04");
        const char *f = d == 'x' ? ccm_fragment_x : ccm_fragment_y;
        if ( !f )
          f = "";
        for ( k = 0; f[k]; ++k )
          if ( f[k] == '$' || x[k] != f[k] )
            return 0;
        x += k;
        t += 2;
        if ( t[0] == ':' && t[1] == 'z' )
          t += 2;            /* the call clobbers its registers: no text */
        continue;
      }
      else if ( d == '0' )
      {
        /* a leaf's value (constant, symbol); its modifiers print the same text form */
        slot = b->zero;
        t += 2;
        if ( t[0] == ':' && (t[1] == 's' || t[1] == '0' || t[1] == '1') )
          t += 2;
      }
      else if ( d == 'N' )
      {
        /* a runtime helper's name: the template's text up to the next directive */
        t += 2;
        for ( k = 0; t[k] && t[k] != '$'; ++k )
          if ( x[k] != t[k] )
            return 0;
        x += k;
        t += k;
        continue;
      }
      else if ( d == 'J' && t[2] >= '0' && t[2] <= '9' )
      {
        /* the helper's argument bytes: "\n\t.STK\t-N" (ccm_stack_format) when the
           stack adjustment is tracked */
        extern short ccm_internal_object_unit __asm__("DAT_004bdb78");
        extern unsigned int ccm_internal_stack_adjustment __asm__("DAT_004bc78c");
        int bytes = ccm_internal_object_unit * (t[2] - '0');
        t += 3;
        if ( bytes && ccm_internal_stack_adjustment )
        {
          char expected[48], digits[32];
          format_number(digits, (unsigned int)bytes, 0);
          lib_sprintf(expected, "\n\t.STK\t-%s", digits);
          for ( k = 0; expected[k]; ++k )
            if ( x[k] != expected[k] )
              return 0;
          x += k;
        }
        continue;
      }
      else if ( d >= '1' && d <= '9' )
      {
        slot = b->temp[d - '1'];
        is_temp = 1;
        t += 2;
      }
      else
        return 0;
      if ( slot[0] || (!is_region && ((d == 'l' && b->has_left) || (d == 'r' && b->has_right))) )
      {
        /* a repeated hole: the same operand again, edited by this occurrence's edit
           relative to the first one's */
        char expected[INV_LINE];
        const char *e = slot;
        int edit = d == 'l' ? b->left_now : d == 'r' ? b->right_now : 0;
        if ( edit )
          e = edited(slot, edit, expected);
        for ( k = 0; e[k]; ++k )
          if ( x[k] != e[k] )
            return 0;
        x += k;
        continue;
      }
      /* a new hole: it ends where the template's next literal character occurs (any
         length up to the newline when a directive follows) */
      {
        const char *after = t;
        char next_literal;
        while ( *after == '{' || *after == '}' )
          ++after;
        next_literal = *after == '$' ? 0 : *after ? *after : '\n';
        for ( k = 1; x[k - 1] && x[k - 1] != '\n'; ++k )
        {
          int j, had_left = b->has_left, had_right = b->has_right;
          if ( is_temp && k > 3 )
            break;
          if ( next_literal && x[k] != next_literal && !(next_literal == '\n' && !x[k]) )
            continue;
          for ( j = 0; j < k && j < (is_temp ? 7 : INV_LINE - 1); ++j )
            slot[j] = x[j];
          slot[j] = 0;
          if ( (d == 'l' && b->left_now) || (d == 'r' && b->right_now) )
          {
            /* keep the operand before the edit */
            char plain[INV_LINE];
            const char *u = unedit(slot, d == 'l' ? b->left_now : b->right_now, plain);
            for ( j = 0; u[j] && j < INV_LINE - 1; ++j )
              slot[j] = u[j];
            slot[j] = 0;
          }
          if ( d == 'l' && !is_region )
            b->has_left = 1;
          if ( d == 'r' && !is_region )
            b->has_right = 1;
          if ( match(t, x + k, b) )
            return 1;
          slot[0] = 0;
          b->has_left = had_left;
          b->has_right = had_right;
        }
      }
      return 0;
    }
    if ( !*t )
      return !*x || (*x == '\n' && !x[1]);
    if ( *t != *x )
      return 0;
    ++t;
    ++x;
  }
}

/* a constant printed by regions: a double's two words (+0x1c first, +0x20 second) */
static void region_constant(char (*region)[INV_LINE], int kind, Alternatives *a)
{
  InvTree t;
  int first, second = 0;
  a->count = 0;
  if ( !number(region[0], &first) || (region[1][0] && !number(region[1], &second)) )
    return;
  t.count = 0;
  t.root = inv_inst_tree_add(&t, OP_CONST, kind, first, -1, -1);
  t.node[t.root].value2 = second;
  add_alternative(a, &t);
}

/* an operand the template does not print: the rule fixes it (CLR.L -(A7) pushes 0) */
static void implicit_constants(int kind, Alternatives *a)
{
  static const int values[] = {0, 1, -1};
  int k;
  a->count = 0;
  for ( k = 0; k < 3; ++k )
  {
    InvTree t;
    t.count = 0;
    t.root = inv_inst_tree_add(&t, OP_CONST, kind, values[k], -1, -1);
    add_alternative(a, &t);
    if ( kind != 4 )
    {
      t.count = 0;
      t.root = inv_inst_tree_add(&t, OP_CONST, 4, values[k], -1, -1);
      add_alternative(a, &t);
    }
  }
}

/* the operand converted to `kind` from a narrower integer kind (a conversion node prints
   its operand's text; the rule's size and extension show the conversion) */
static int with_conversions;   /* a second pass: conversion nodes among the operands */
static int templates_matched;  /* rules whose template printed the text (the last search) */

static void add_conversions(const char *text, int kind, Alternatives *a)
{
  static const int narrower[] = {2, 0x22, 3, 0x23, 4, 0x24, 0x82, 0xa2, 0x83, 0xa3, 0x84, 0xa4};
  static Alternatives inner;
  int k, x;
  if ( !with_conversions )
    return;
  for ( k = 0; k < 12; ++k )
  {
    if ( kind_signature(narrower[k]) == kind_signature(kind) )
      continue;
    operand_or_load(text, narrower[k], &inner);
    for ( x = 0; x < inner.count; ++x )
    {
      InvTree t;
      int c;
      t.count = 0;
      c = graft(&t, &inner.tree[x], inner.tree[x].root);
      t.root = inv_inst_tree_add(&t, OP_CONVERT, kind, 0, c, -1);
      if ( t.root >= 0 )
        inner.loaded[x] ? add_loaded(a, &t) : add_alternative(a, &t);
    }
  }
}

/* --- the operand grammar: operand texts parsed by the rule lists ------------------ */

extern char *__cdecl ccm_register_text(unsigned char index) __asm__("FUN_00466793");

/* the kinds a node of a rule may have: the hint if its class is in the rule's mask, else
   one representative per class of the mask (from the kinds tried) */
#define HINT_NONE -1
#define HINT_ADDRESS_PART -2   /* a part of an address: int or a pointer */
static int rule_kinds(unsigned int mask, int hint, int *out, int max)
{
  static const int representatives[] = {4, 0x24, 2, 0x22, 3, 0x23, INV_POINTER | 4, 5, 0x25, 6, 7, 10, 14};
  int n = 0, k, c, q;
  if ( hint >= 0 && (c = kind_class(hint)) >= 0 && ((mask >> c) & 1) )
  {
    out[n++] = hint;
    if ( (hint & INV_POINTER) && max > 1 && ((mask >> kind_class(INV_POINTER | 4)) & 1) && kind_signature(hint) != kind_signature(INV_POINTER | 4) )
      out[n++] = INV_POINTER | 4;   /* a pointer by its class representative too */
    return n;
  }
  if ( hint == HINT_ADDRESS_PART )
  {
    if ( (c = kind_class(4)) >= 0 && ((mask >> c) & 1) )
      out[n++] = 4;
    if ( (c = kind_class(INV_POINTER | 4)) >= 0 && ((mask >> c) & 1) )
      out[n++] = INV_POINTER | 4;
    if ( n )
      return n;
  }
  if ( max > 3 )
    max = 3;
  for ( k = 0; k < (int)(sizeof(representatives) / sizeof(representatives[0])) && n < max; ++k )
  {
    c = kind_class(representatives[k]);
    if ( c < 0 || !((mask >> c) & 1) )
      continue;
    for ( q = 0; q < n && kind_class(out[q]) != c; ++q )
      ;
    if ( q == n )
      out[n++] = representatives[k];
  }
  return n;
}

static int match(const char *t, const char *x, Binding *b);

/* the subtrees the rules of `list` print as exactly `text` (strict: every node is a
   rule's node, its class in the rule's mask, every leaf the text of a $0 or a register
   rule); kinds by the hint where the masks allow */
static void grammar_parse(InvRule **list, const char *text, int kind, Alternatives *out, int depth)
{
  int r;
  if ( !list || depth > 6 || !text[0] )
    return;
  for ( r = 0; list[r] && out->count < MAX_ALTERNATIVES; ++r )
  {
    InvRule *rule = list[r];
    const char *t = rule->template_10;
    int op = rule->node_opcode_05, kinds[6], nk, k, x, y;
    static Binding bindings[8];
    Binding *b = &bindings[depth];
    if ( op == OP_REG )
    {
      const char *name = (!t || !t[0]) ? ccm_register_text(rule->opcode_aux_06) : 0;
      int j;
      if ( !name )
        continue;
      for ( j = 0; name[j] && name[j] == text[j]; ++j )
        ;
      if ( name[j] || text[j] )
        continue;
      nk = rule_kinds(rule->type_class_mask_00, kind, kinds, 6);
      for ( k = 0; k < nk; ++k )
      {
        InvTree tr;
        tr.count = 0;
        tr.root = inv_inst_tree_add(&tr, OP_REG, kinds[k], rule->opcode_aux_06, -1, -1);
        add_alternative(out, &tr);
      }
      continue;
    }
    if ( !t )
      continue;
    b->left[0] = b->right[0] = b->zero[0] = 0;
    b->has_left = b->has_right = 0;
    b->left_now = b->right_now = 0;
    b->left_region[0][0] = b->left_region[1][0] = b->right_region[0][0] = b->right_region[1][0] = 0;
    for ( k = 0; k < 9; ++k )
      b->temp[k][0] = 0;
    if ( !match(t, text, b) )
      continue;
    nk = rule_kinds(rule->type_class_mask_00, (op == OP_CONST || op == OP_SYMBOL) && kind == HINT_ADDRESS_PART ? 4 : kind,
                    kinds, 6);
    if ( op == OP_TRANSPARENT )
    {
      /* the same node, printed through the rule's left list */
      static Alternatives inner[8];
      if ( !b->has_left )
        continue;
      inner[depth].count = 0;
      grammar_parse(rule->left_rules_08, b->left, kind, &inner[depth], depth + 1);
      for ( x = 0; x < inner[depth].count; ++x )
      {
        int c = kind_class(inner[depth].tree[x].node[inner[depth].tree[x].root].kind);
        if ( c >= 0 && ((rule->type_class_mask_00 >> c) & 1) )
          add_alternative(out, &inner[depth].tree[x]);
      }
      continue;
    }
    if ( op == OP_CONST || op == OP_SYMBOL || op == OP_SYMBOL_PCREL )
    {
      /* a leaf: its value from the $0 text */
      static Alternatives leaf;
      const char *v = b->zero;
      for ( k = 0; k < nk; ++k )
      {
        int q, value;
        leaf.count = 0;
        if ( op == OP_CONST )
        {
          InvTree tr;
          int frame = starts(v, "%-_998") ? 6 : starts(v, "%+") ? 2 : 0;
          if ( !number(v + frame, &value) )
          {
            if ( frame && !v[frame] )
              value = 0;
            else
              continue;
          }
          tr.count = 0;
          tr.root = inv_inst_tree_add(&tr, OP_CONST, kinds[k], value, -1, -1);
          tr.node[tr.root].flags = frame ? 8 : 0;
          add_alternative(out, &tr);
          if ( !frame && value >= 0 && value < 32 )
          {
            /* $% / $~ print a constant's lowest set bit (of it or its complement) */
            tr.node[tr.root].value = (int)(1u << value);
            add_alternative(out, &tr);
            tr.node[tr.root].value = (int)~(1u << value);
            add_alternative(out, &tr);
          }
        }
        else
        {
          char symbol[INV_LINE + 1];
          symbol[0] = '#';
          for ( q = 0; v[q] && q < INV_LINE - 1; ++q )
            symbol[q + 1] = v[q];
          symbol[q + 1] = 0;
          operand(symbol, kinds[k], &leaf);   /* "#_name": the symbol's entries */
          for ( q = 0; q < leaf.count; ++q )
            if ( leaf.tree[q].node[leaf.tree[q].root].opcode == OP_SYMBOL )
              add_alternative(out, &leaf.tree[q]);
        }
      }
      continue;
    }
    if ( op == OP_STACK_VALUE )
      continue;
    {
      /* a node of its own: the children parsed by the rule's lists */
      static Alternatives lefts[8], rights[8];
      int left_hint = HINT_NONE, right_hint = HINT_NONE;
      if ( op == OP_INDIRECT )
        /* the address of the accessed kind: a pointer to it */
        left_hint = kind >= 0 && !(kind & (INV_POINTER | INV_TYPE)) ? INV_POINTER | (kind & 0xff) : kind >= 0 ? INV_POINTER | 4 : HINT_NONE;
      else if ( op == OP_ADD || op == OP_SUB )
        left_hint = right_hint = HINT_ADDRESS_PART;
      else
        left_hint = right_hint = kind;
      lefts[depth].count = rights[depth].count = 0;
      if ( b->has_left )
        grammar_parse(rule->left_rules_08, b->left, left_hint, &lefts[depth], depth + 1);
      if ( b->has_right )
        grammar_parse(rule->right_rules_0c, b->right, right_hint, &rights[depth], depth + 1);
      if ( (b->has_left && !lefts[depth].count) || (b->has_right && !rights[depth].count) )
        continue;
      for ( k = 0; k < nk; ++k )
        for ( x = 0; x < (b->has_left ? lefts[depth].count : 1); ++x )
          for ( y = 0; y < (b->has_right ? rights[depth].count : 1); ++y )
          {
            InvTree tr;
            int li = -1, ri = -1;
            tr.count = 0;
            if ( b->has_left )
              li = graft(&tr, &lefts[depth].tree[x], lefts[depth].tree[x].root);
            if ( b->has_right )
              ri = graft(&tr, &rights[depth].tree[y], rights[depth].tree[y].root);
            tr.root = inv_inst_tree_add(&tr, op, kinds[k], 0, li, ri);
            if ( tr.root >= 0 )
              add_alternative(out, &tr);
            if ( tr.root >= 0 && li >= 0 && ri >= 0
                 && (op == OP_ADD || op == OP_MUL || op == OP_AND || op == OP_XOR || op == OP_OR) )
            {
              /* the matcher retries a commutative node with its children swapped
                 (0045e840): the same text from the other order */
              tr.node[tr.root].left = ri;
              tr.node[tr.root].right = li;
              add_alternative(out, &tr);
            }
          }
    }
  }
}

/* an operand by the grammar of the rule's list (strict); the loads an earlier line made
   of its registers; the hand-written forms only when the grammar gives nothing */
static void operands_both_kinds(const char *text, int kind, Alternatives *a);

int inv_use_grammar = 1;   /* 0: the hand-written operand forms only (comparisons) */

static void operand_by_grammar(InvRule **list, const char *text, int kind, Alternatives *a)
{
  static Alternatives loaded;
  int x;
  a->count = 0;
  if ( list && inv_use_grammar )
    grammar_parse(list, text, kind, a, 0);
  if ( !a->count )
  {
    operands_both_kinds(text, kind, a);
    return;
  }
  operand_or_load(text, kind, &loaded);
  for ( x = 0; x < loaded.count; ++x )
    if ( loaded.loaded[x] )
      add_loaded(a, &loaded.tree[x]);
  {
    /* a base register an earlier load copied from another address register (MOVE.L
       A7,A0 before pushes through A0): the text with the original base, parsed too */
    int k, j, p;
    for ( k = loads - 1; k >= 0; --k )
    {
      char replaced[INV_LINE];
      if ( load[k].target[0] != 'A' || load[k].source[0] != 'A' || load[k].source[2] )
        continue;
      for ( p = -1, j = 0; text[j]; ++j )
        if ( text[j] == '(' && text[j + 1] == load[k].target[0] && text[j + 2] == load[k].target[1] )
          p = j + 1;
      if ( p < 0 )
        continue;
      for ( j = 0; text[j] && j < INV_LINE - 1; ++j )
        replaced[j] = text[j];
      replaced[j] = 0;
      replaced[p + 1] = load[k].source[1];
      grammar_parse(list, replaced, kind, a, 0);
    }
  }
}

/* the operand typed like the node, and typed int (a tree's nodes need not share a kind) */
static void operands_both_kinds(const char *text, int kind, Alternatives *a)
{
  static Alternatives other;
  int x;
  operand_or_load(text, kind, a);
  if ( kind == 4 )
    return;
  operand_or_load(text, 4, &other);
  for ( x = 0; x < other.count; ++x )
    if ( other.loaded[x] )
      add_loaded(a, &other.tree[x]);
    else
      add_alternative(a, &other.tree[x]);
}

/* ccm_edit_displacement inverted (see edited): the text before an edit of `edit` bytes,
   or the text itself when no edit of that size made it */
static const char *unedit(const char *text, int edit, char *out)
{
  char digits[32];
  int d, k, p, plain;
  if ( !edit )
    return text;
  format_number(digits, (unsigned int)edit, 0);
  for ( d = 0; digits[d]; ++d )
    ;
  /* "N(An)" from "(An)" */
  for ( k = 0; k < d && text[k] == digits[k]; ++k )
    ;
  if ( k == d && edit_insert_point(text + d, &plain) == 0 && plain )
  {
    lib_sprintf(out, "%s", text + d);
    return out;
  }
  /* "+N" right before the first element's end */
  p = edit_insert_point(text, &plain);
  if ( plain || p < d + 1 || text[p - d - 1] != '+' )
    return text;
  for ( k = 0; k < d && text[p - d + k] == digits[k]; ++k )
    ;
  if ( k < d )
    return text;
  lib_sprintf(out, "%.*s%s", p - d - 1, text, text + p);
  return out;
}

/* type class of a kind, from the compiler's backend_type_class (00486135), computed
   once in a child process (a kind it cannot classify only ends the child); -1 unknown */
extern int __cdecl backend_type_class(InvType *type) __asm__("FUN_00486135");
extern int __cdecl backend_type_size_bytes(InvType *type) __asm__("FUN_004866cd");
int pipe(int *fds);
int read(int fd, void *buffer, unsigned int size);
int write(int fd, const void *buffer, unsigned int size);
int close(int fd);
static int kind_sizes[128 + INV_TYPES];   /* backend_type_size_bytes of each kind */

/* (a declared type's size for kind_class: inv_backend_type_size_bytes_units, -1 where the code would report (a function,
   an incomplete tag: the child's diagnostic hook ended it, traced in the core)) */
extern int __cdecl type_base_code_it(InvType *type) __asm__("FUN_0048593d");
static int size_without_error(InvType *t)
{
  int units = inv_backend_type_size_bytes_units(t);
  return units ? units : -1;
}
char *getenv(const char *name);
static int kind_class(int kind)
{
  static int table[128 + INV_TYPES], ready[128 + INV_TYPES];
  int k = (kind & INV_TYPE) ? 128 + (kind & (INV_TYPES - 1)) : (kind & 63) | ((kind & INV_POINTER) ? 64 : 0);
  int fds[2], pid, status, value = -1;
  if ( ready[k] )
    return table[k];
  ready[k] = 1;
  table[k] = -1;
  if ( k < 128 && (k & 15) >= 1 && (k & 15) <= 8 )
  {
    /* a basic kind (void .. long double, a pointer to one): the class and the size in the process (no table word, no
       error path: 00486135 and 004866cd read only the kind byte and the one derivation) */
    InvType t = *type_of((k & 63) | ((k & 64) ? INV_POINTER : 0));
    table[k] = backend_type_class(&t);
    kind_sizes[k] = (t.kind_qualifiers & 15) == 1 && !t.derivation_count ? 0 : backend_type_size_bytes(&t);
    return table[k];
  }
  if ( k >= 128 || (k & 64) )
  {
    /* a declared type, or a pointer to another basic kind (a function's: kind 10): backend_type_class (00486135)
       reads a size only for base code 9 and a pointer's (no error path), fails (a table failure) on an unknown base
       code; the size without the error path */
    InvType t = k >= 128 ? type_registry[k - 128] : *type_of((k & 63) | INV_POINTER);
    int base = type_base_code_it(&t), size = size_without_error(&t);
    if ( ((base >= 1 && base <= 11) || base == 256 || base == 512 || base == 768) && !(base == 9 && size < 0) )
    {
      table[k] = backend_type_class(&t);
      kind_sizes[k] = (t.kind_qualifiers & 15) == 1 && !t.derivation_count ? 0 : size;
      return table[k];
    }
  }
  if ( pipe(fds) )
    return -1;
  ++inv_inst_fork_counts[INV_FORK_KIND_CLASS];
  pid = fork();
  if ( pid == 0 )
  {
    InvType t;
    inv_inst_child_begin_keep(fds[1]);
    int value;
    t = k >= 128 ? type_registry[k - 128] : *type_of((k & 63) | ((k & 64) ? INV_POINTER : 0));
    value = backend_type_class(&t);
    write(fds[1], &value, sizeof(value));   /* the class first: the size may fault (void) */
    value = (t.kind_qualifiers & 15) == 1 && !t.derivation_count ? 0 : backend_type_size_bytes(&t);
    write(fds[1], &value, sizeof(value));
    _exit(0);
  }
  close(fds[1]);
  {
    int values[2], got = 0, n;
    while ( pid > 0 && got < (int)sizeof(values) && (n = read(fds[0], (char *)values + got, sizeof(values) - got)) > 0 )
      got += n;
    if ( got >= (int)sizeof(int) )
      table[k] = values[0], kind_sizes[k] = got == (int)sizeof(values) ? values[1] : -1;   /* -1: no size (a function) */
  }
  close(fds[0]);
  if ( pid > 0 )
    waitpid(pid, &status, 0);
  if ( getenv("INV_KIND_TRACE") )
  {
    /* (diagnostics: the type, the class and size the child wrote, its end: an exit code or a signal) */
    char text[200];
    InvType t = k >= 128 ? type_registry[k - 128] : *type_of((k & 63) | ((k & 64) ? INV_POINTER : 0));
    int n = lib_sprintf(text, "KIND %x kq %02x count %d index %d table %x: class %d size %d end %s %d\n", kind, t.kind_qualifiers,
                        t.derivation_count, t.derivation_index, (unsigned int)t.derivation_table, table[k], kind_sizes[k],
                        (status & 0x7f) ? "signal" : "exit", (status & 0x7f) ? status & 0x7f : (status >> 8) & 0xff);
    write(2, text, (unsigned int)n);
  }
  return table[k];
}

/* a kind's type class with its size: kinds of equal signatures print alike (the
   rules are chosen by class; structures of one class differ by size) */
static int strip_kind(int kind);

static int kind_signature(int kind)
{
  int c = kind_class(kind), k = (kind & INV_TYPE) ? 128 + (kind & (INV_TYPES - 1)) : (kind & 63) | ((kind & INV_POINTER) ? 64 : 0);
  if ( (c < 0 || kind_sizes[k] < 0) && (kind & INV_TYPE) && inv_inst_kind_type(kind)->derivation_count )
  {
    /* no class or no size (a function type): by what it derives to (the result) */
    int inner = strip_kind(kind), s = inner >= 0 ? kind_signature(inner) : -1;
    if ( s < 0 && inner >= 0 && !inv_inst_kind_type(inner)->derivation_count )
      s = kind_signature(inv_inst_kind_type(inner)->kind_qualifiers);
    return s < 0 ? -1 : 0x40000000 | s;
  }
  return c < 0 ? -1 : c | kind_sizes[k] << 8;
}

/* node opcodes a rule list accepts (transparent rules, opcode 40, match the same node
   against their left list) */
static void list_opcodes(InvRule **list, unsigned int *set, int depth)
{
  int k;
  if ( !list || depth > 4 )
    return;
  for ( k = 0; list[k]; ++k )
  {
    int op = list[k]->node_opcode_05;
    set[op >> 5] |= 1u << (op & 31);
    if ( op == OP_TRANSPARENT )
      list_opcodes(list[k]->left_rules_08, set, depth + 1);
  }
}

/* the type classes a rule list takes (its rules' masks, through transparent rules) */
static unsigned int list_classes(InvRule **list, int depth)
{
  unsigned int classes = 0;
  int k;
  if ( !list || depth > 4 )
    return 0;
  for ( k = 0; list[k]; ++k )
  {
    classes |= list[k]->type_class_mask_00;
    if ( list[k]->node_opcode_05 == OP_TRANSPARENT )
      classes |= list_classes(list[k]->left_rules_08, depth + 1);
  }
  return classes;
}

/* Static acceptance by an operand rule list (the part of
   backend_match_operand_rule_list 0045e840 that needs no allocation state): a rule of
   the node's opcode (or a transparent one, opcode 40, over the same node) whose type
   class mask has the node's class, a register rule (opcode 10) of the register itself,
   the children accepted by the rule's own lists.  Constant ranges, operand measures and
   structure selectors are not checked (over-approximation: only impossible trees go). */
static int grammar_accepts(InvRule **list, const InvTree *t, int i, int depth)
{
  const InvTreeNode *n;
  int k, c;
  if ( !list || i < 0 )
    return !list && i < 0;
  if ( depth > 8 )
    return 1;
  n = &t->node[i];
  c = kind_class(n->kind);
  if ( c < 0 )
    return 1;
  for ( k = 0; list[k]; ++k )
  {
    InvRule *r = list[k];
    if ( !((r->type_class_mask_00 >> c) & 1) )
      continue;
    if ( r->node_opcode_05 == OP_TRANSPARENT )
    {
      if ( grammar_accepts(r->left_rules_08, t, i, depth + 1) )
        return 1;
      continue;
    }
    if ( r->node_opcode_05 != n->opcode )
      continue;
    if ( n->opcode == OP_REG )
    {
      if ( r->opcode_aux_06 == n->value )
        return 1;
      continue;
    }
    if ( n->opcode == OP_CONST || n->opcode == OP_SYMBOL || n->opcode == OP_SYMBOL_PCREL || n->opcode == OP_STACK_VALUE )
      return 1;
    if ( (n->left < 0 || !r->left_rules_08 || grammar_accepts(r->left_rules_08, t, n->left, depth + 1))
         && (n->right < 0 || !r->right_rules_0c || grammar_accepts(r->right_rules_0c, t, n->right, depth + 1)) )
      return 1;
  }
  return 0;
}

static int accepted(const InvTree *t, const unsigned int *set)
{
  int op = t->node[t->root].opcode;
  return (set[op >> 5] >> (op & 31)) & 1;
}

/* results of earlier calls by their text (the same instruction recurs; a block's segmentation reads each position
   from several starts): glibc's hash table from the exact key (the context, the search mode, the lines) to all the
   trees found */
#define MEMO 65536
typedef struct
{
  int count;
  InvTree tree[];
} MemoTrees;
static InvHashTable memo;

static unsigned int text_hash(const char *t)
{
  unsigned int h = 2166136261u;
  while ( *t )
    h = (h ^ (unsigned char)*t++) * 16777619u;
  return h;
}

static int inv_inst_search(char (*lines)[INV_LINE], int count, InvTree *trees, int max);
static int kind_qualifier;   /* qualifier bits added to the kinds tried (a second pass) */

/* Dictionary of shapes: an emission's text with its operands' particulars replaced
   (numbers -> N, registers other than A7 -> D? A?, symbols -> _S) keys the rules, load
   counts and tree shapes (opcodes, flags, type classes; leaf values free) that printed
   such a text before.  A text of a known form is first searched within those shapes
   only (a few forward checks instead of the whole grammar); if none prints it, the
   whole search runs and adds its shapes. */
#define SHAPE_ENTRIES 1024
#define SHAPE_TREES 48
static struct shape_entry
{
  char key[512];
  int used, count, conversions;
  InvRule *rule[SHAPE_TREES];
  int start[SHAPE_TREES];
  InvTree shape[SHAPE_TREES];
} *shapes;                /* SHAPE_ENTRIES entries, on the heap (allocate_tables) */
static int shape_slot = -1;        /* the entry the current search is restricted to */
static InvRule *found_rule[128];   /* the rule and load count of each tree found */
static unsigned int found_signature[128];   /* and its signature hash */
static int found_start[128];
int inv_shape_hits, inv_shape_misses;
static int scope_kinds(int *out, int max, int functions);

static int result_kind(int function);

/* the structure types among the current function's declarations and the functions'
   results (type class 19: a structure result lives in a frame temporary) */
int inv_inst_scope_structures(int *out, int max)
{
  static int all[64 + 512], functions[512];
  int n = scope_kinds(all, 64, 0), k, m = 0, fn = scope_kinds(functions, 512, 1);
  for ( k = 0; k < fn && n < 64 + 512; ++k )
  {
    int result = result_kind(functions[k]), q;
    if ( result < 0 )
      continue;
    for ( q = 0; q < n && all[q] != result; ++q )
      ;
    if ( q == n )
      all[n++] = result;
  }
  for ( k = 0; k < n && m < max; ++k )
    if ( kind_class(all[k]) == 19 )
    {
      int byte = inv_inst_kind_type(all[k])->kind_qualifiers, q;
      out[m++] = all[k];
      for ( q = 0; q < m && out[q] != byte; ++q )
        ;
      if ( q == m && m < max )
        out[m++] = byte;   /* by its kind byte alone (a tree may carry the tag elsewhere) */
    }
  return m;
}
int inv_scope_generation;   /* advanced per statement: the identifier table may change */
int inv_whole_search;   /* set: no dictionary, no memo (a statement found nothing) */

static int lib_strcmp_inv(const char *a, const char *b)
{
  while ( *a && *a == *b )
    ++a, ++b;
  return *a != *b;
}

static int word_character(char c)
{
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '.';
}

static int shape_key(char (*lines)[INV_LINE], int count, char *key, int size)
{
  int n = 0, k, j;
  for ( k = 0; k < count; ++k )
    for ( j = 0; lines[k][j] && n < size - 3; )
    {
      const char *p = lines[k] + j;
      int after_word = j > 0 && word_character(p[-1]);
      if ( (p[0] == 'D' || p[0] == 'A') && p[1] >= '0' && p[1] <= '7' && !word_character(p[2]) && !after_word
           && !(p[0] == 'A' && p[1] == '7') )
      {
        /* scratch registers D0/D1/A0/A1 apart from the variables' (register masks) */
        key[n++] = p[0];
        key[n++] = p[1] <= '1' ? 's' : 'v';
        j += 2;
        continue;
      }
      if ( p[0] == '_' && p[1] == '_' && !after_word )
      {
        /* a runtime helper's name: kept (each helper is a rule of its own) */
        for ( ; word_character(lines[k][j]) && n < size - 3; ++j )
          key[n++] = lines[k][j];
        continue;
      }
      if ( p[0] == '_' && !after_word )
      {
        key[n++] = '_';
        key[n++] = 'S';
        for ( ++j; word_character(lines[k][j]) && lines[k][j] != '.'; ++j )
          ;
        continue;
      }
      if ( p[0] >= '0' && p[0] <= '9' && !after_word )
      {
        /* a number by its range (rules differ by it: CLR, MOVEQ/ADDQ, byte, word) */
        char digits[32];
        int d = 0, v = 0, negative = j > 0 && p[-1] == '-';
        if ( p[0] == '0' && p[1] == 'x' )
          digits[d++] = lines[k][j++], digits[d++] = lines[k][j++];
        for ( ; ((lines[k][j] >= '0' && lines[k][j] <= '9') || (lines[k][j] >= 'A' && lines[k][j] <= 'F')) && d < 30; ++j )
          digits[d++] = lines[k][j];
        digits[d] = 0;
        number(digits, &v);
        if ( negative )
          v = -v;
        key[n++] = v == 0 ? '0' : v >= 1 && v <= 8 ? 'q' : v >= -128 && v <= 127 ? 'b' : v >= 0 && v <= 255 ? 'u'
                 : v >= -32768 && v <= 32767 ? 'w' : v >= 0 && v <= 65535 ? 'v' : 'N';
        continue;
      }
      key[n++] = p[0];
      ++j;
    }
  key[n] = 0;
  return n < size - 3;
}

/* same opcodes, flags and type classes; leaf values free */
static int same_shape(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i];
  y = &b->node[j];
  if ( x->opcode != y->opcode || x->flags != y->flags || kind_signature(x->kind) != kind_signature(y->kind) )
    return 0;
  return same_shape(a, x->left, b, y->left) && same_shape(a, x->right, b, y->right);
}

static int shape_allowed_rule(InvRule *rule, int start)
{
  int k;
  if ( shape_slot < 0 )
    return 1;
  for ( k = 0; k < shapes[shape_slot].count; ++k )
    if ( shapes[shape_slot].rule[k] == rule && shapes[shape_slot].start[k] == start )
      return 1;
  return 0;
}

static int shape_allowed_tree(InvRule *rule, int start, const InvTree *t)
{
  int k;
  if ( shape_slot < 0 )
    return 1;
  for ( k = 0; k < shapes[shape_slot].count; ++k )
    if ( shapes[shape_slot].rule[k] == rule && shapes[shape_slot].start[k] == start
         && same_shape(&shapes[shape_slot].shape[k], shapes[shape_slot].shape[k].root, t, t->root) )
      return 1;
  return 0;
}

static void shape_record(int slot, const char *key, const InvTree *trees, int found)
{
  int k, j;
  if ( !shapes[slot].used || lib_strcmp_inv(shapes[slot].key, key) )
  {
    for ( j = 0; key[j] && j < (int)sizeof(shapes[slot].key) - 1; ++j )
      shapes[slot].key[j] = key[j];
    shapes[slot].key[j] = 0;
    shapes[slot].used = 1;
    shapes[slot].count = 0;
    shapes[slot].conversions = 0;
  }
  for ( k = 0; k < found && k < 128; ++k )
  {
    for ( j = 0; j < shapes[slot].count; ++j )
      if ( shapes[slot].rule[j] == found_rule[k] && shapes[slot].start[j] == found_start[k]
           && same_shape(&shapes[slot].shape[j], shapes[slot].shape[j].root, &trees[k], trees[k].root) )
        break;
    if ( j == shapes[slot].count && j < SHAPE_TREES )
    {
      shapes[slot].rule[j] = found_rule[k];
      shapes[slot].start[j] = found_start[k];
      shapes[slot].shape[j] = trees[k];
      ++shapes[slot].count;
    }
  }
}

void inv_inst_shape_dump(char (*lines)[INV_LINE], int count);

int inv_debug;   /* print the rules matched and the checks (diagnostics) */
static void debug_say(const char *text)
{
  extern int write(int fd, const void *buffer, unsigned int size);
  int n = 0;
  while ( text[n] )
    ++n;
  write(2, text, n);
}

/* the dictionary's entry for a text (diagnostics) */
void inv_inst_shape_dump(char (*lines)[INV_LINE], int count)
{
  static char form[512], d[1200], tt[1024];
  int slot, k;
  if ( !shape_key(lines, count, form, sizeof(form)) )
    return;
  slot = (int)(text_hash(form) % SHAPE_ENTRIES);
  lib_sprintf(d, "  form \"%s\": %s\n", form, shapes[slot].used && !lib_strcmp_inv(shapes[slot].key, form) ? "known" : "unknown");
  debug_say(d);
  for ( k = 0; shapes[slot].used && !lib_strcmp_inv(shapes[slot].key, form) && k < shapes[slot].count; ++k )
  {
    inv_inst_tree_text(&shapes[slot].shape[k], shapes[slot].shape[k].root, tt, sizeof(tt));
    lib_sprintf(d, "    shape %s (rule %p, %d loads)\n", tt, (void *)shapes[slot].rule[k], shapes[slot].start[k]);
    debug_say(d);
  }
}

/* --- The table inverse (P12_INST_TABLE=1; not the default yet: without the forward checks its parses are not exact,
   0 of the 25 functions; the old search with its checks stays the default until the table inverse is not worse) ---

   inst 0044db64 takes the rule list of the node's opcode and prints the first rule whose type-class mask holds the
   node's class (backend_type_class 00486135) and whose operand lists match; every kind of one signature (class and
   size: kind_signature) prints alike, so the text gives a node's kind only up to that set.  The table inverse parses
   the text with the rule table (rules_by_opcode DAT_004bd260: each instruction template, its operand rule lists,
   analysis/phase12/inst-table/rules.txt) as the search did, but runs no tree through inst: each structural parse is
   one tree whose node kinds are the sets of every kind of their signature (INV_KIND_SET, the representative first),
   the parses that differ in kinds only merged into one (their sets joined).  The declared types choose a set's member
   (the core: declared types, inverse_chain.inv.c's choose), not a compilation.  Cost: the parse (the template match
   per rule of the mnemonic, the operand grammar) and O(nodes x |kinds|) for the sets; no fork. */
char *getenv(const char *name);
int inv_inst_search_mode = -1;   /* -1 unread, 0 the table (P12_INST_TABLE=1, work in progress: 0/25), 1 the old search */
int inv_inst_no_rule;            /* emissions no rule's template parses (a barrier: "no rule") */

static int search_mode(void)
{
  if ( inv_inst_search_mode < 0 )
    inv_inst_search_mode = getenv("P12_INST_TABLE") == 0;
  return inv_inst_search_mode;
}

int inv_inst_table_mode(void)
{
  return !search_mode();
}

/* a tree with every kind set's first member (the representative inst's parse put first) */
void inv_inst_table_representatives(InvTree *t)
{
  int k;
  for ( k = 0; k < t->count; ++k )
    if ( t->node[k].kind >= 0 && (t->node[k].kind & INV_KIND_SET) )
    {
      const int *members;
      if ( inv_inst_kind_set_members(t->node[k].kind, &members) > 0 )
        t->node[k].kind = members[0];
    }
}

/* the kinds a signature's set holds: the usual kinds, the scope's declared types, the qualified usual kinds */
static int kind_universe(int *out, int max)
{
  static const int base[] = {4, 0x24, 2, 0x22, 3, 0x23, INV_POINTER | 4, 10, 0x2a, 5, 0x25, 14, 0x2e, 6, 7,
                             INV_POINTER | 2, INV_POINTER | 3, INV_POINTER | 5, INV_POINTER | 0x22,
                             INV_POINTER | 0x23, INV_POINTER | 0x24, INV_POINTER | 0x25, INV_POINTER | 6, INV_POINTER | 7};
  static const int qualifiers[] = {0x80, 0x40, 0xc0};
  int n = 0, k, q;
  for ( k = 0; k < (int)(sizeof(base) / sizeof(base[0])) && n < max; ++k )
    out[n++] = base[k];
  n += scope_kinds(out + n, max - n, 0);
  for ( q = 0; q < 3; ++q )
    for ( k = 0; k < (int)(sizeof(base) / sizeof(base[0])) && n < max; ++k )
      out[n++] = base[k] | qualifiers[q];
  return n;
}

/* the set of every kind of `kind`'s signature, `kind` first (cached per kind and scope generation) */
static int signature_set(int kind)
{
  static int cache_kind[1024], cache_set[1024], cache_generation = -1, universe[256], universe_count;
  int slot, sig, members[64], n = 0, k;
  if ( kind < 0 || (kind & (INV_KIND_SET | INV_KIND_RETYPED)) || (sig = kind_signature(kind)) < 0 )
    return kind;
  if ( cache_generation != inv_scope_generation )
  {
    for ( k = 0; k < 1024; ++k )
      cache_kind[k] = -1;
    universe_count = kind_universe(universe, 256);
    cache_generation = inv_scope_generation;
  }
  slot = (int)(((unsigned int)kind * 2654435761u) >> 22);
  for ( k = 0; k < 1024 && cache_kind[(slot + k) & 1023] != -1; ++k )
    if ( cache_kind[(slot + k) & 1023] == kind )
      return cache_set[(slot + k) & 1023];
  members[n++] = kind;
  for ( k = 0; k < universe_count && n < 64; ++k )
    if ( universe[k] != kind && kind_signature(universe[k]) == sig )
      members[n++] = universe[k];
  {
    int set = n > 1 ? inv_inst_kind_set(members, n) : kind, q = (slot + k) & 1023;
    for ( k = 0; k < 1024 && cache_kind[(slot + k) & 1023] != -1; ++k )
      ;
    q = (slot + k) & 1023;
    if ( k < 1024 )
      cache_kind[q] = kind, cache_set[q] = set;
    return set;
  }
}

/* two trees alike but for their kinds (opcodes, flags, values, shape) */
static int alike_but_kinds(const InvTree *a, int i, const InvTree *b, int j)
{
  const InvTreeNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i], y = &b->node[j];
  if ( x->opcode != y->opcode || x->flags != y->flags || x->value != y->value || x->value2 != y->value2 || x->converted != y->converted )
    return 0;
  return alike_but_kinds(a, x->left, b, y->left) && alike_but_kinds(a, x->right, b, y->right);
}

/* the union of two kinds or sets, a's members first */
static int kind_union(int a, int b)
{
  int members[96], n = 0, k, q;
  const int *ma, *mb;
  int na = a >= 0 && (a & INV_KIND_SET) ? inv_inst_kind_set_members(a, &ma) : 0, nb = b >= 0 && (b & INV_KIND_SET) ? inv_inst_kind_set_members(b, &mb) : 0;
  if ( a == b )
    return a;
  if ( na )
    for ( k = 0; k < na && n < 96; ++k )
      members[n++] = ma[k];
  else
    members[n++] = a;
  for ( k = 0; k < (nb ? nb : 1); ++k )
  {
    int m = nb ? mb[k] : b;
    for ( q = 0; q < n && members[q] != m; ++q )
      ;
    if ( q == n && n < 96 )
      members[n++] = m;
  }
  return inv_inst_kind_set(members, n);
}

static void join_kinds(InvTree *into, int i, const InvTree *t, int j)
{
  if ( i < 0 || j < 0 )
    return;
  into->node[i].kind = kind_union(into->node[i].kind, t->node[j].kind);
  join_kinds(into, into->node[i].left, t, t->node[j].left);
  join_kinds(into, into->node[i].right, t, t->node[j].right);
}

/* inst 0044db64 visits the rules of the node's opcode list in table order and emits the first whose type-class mask
   holds the node's class (backend_type_class), whose selector set holds a class-19 node's selector, and whose operand
   lists match both operands (backend_match_operand_rule_list 0045e840); so a parse by `rule` of the list `op` is inst's
   choice for its tree only when no earlier rule of that list fits it (grammar_accepts: the operand lists' grammar).
   A parse matched through another opcode's list (crunch's right-hand rule list) or of an unknown class stays.
   O(rules before it x the operands' grammar). */
static int first_fit(int op, const InvRule *rule, const InvTree *t)
{
  InvRule **list = op >= 0 && op < 98 ? rules_by_opcode[op] : 0;
  const InvTreeNode *n;
  int k, c;
  if ( !list || t->root < 0 )
    return 1;
  n = &t->node[t->root];
  if ( n->opcode != op || (c = kind_class(n->kind)) < 0 || c == 19 )
    return 1;
  for ( k = 0; list[k] && list[k] != rule; ++k )
  {
    const InvRule *e = list[k];
    if ( !((e->type_class_mask_00 >> c) & 1) )
      continue;
    if ( (n->left < 0 || !e->left_rules_08 || grammar_accepts(e->left_rules_08, t, n->left, 0))
         && (n->right < 0 || !e->right_rules_0c || grammar_accepts(e->right_rules_0c, t, n->right, 0)) )
      return 0;   /* an earlier rule fits: inst prints that one for this tree */
  }
  return 1;
}

/* the generating direction's first fit (inst 0044db64 emits the first rule of the list that fits the node, see
   first_fit): an earlier rule printing at once with both operands as they are takes its classes off the root (a
   temporary selector's rule: none).  O(rules before it x the operands' grammar) */
static void first_fit_classes(const InvRule *const *list, int p, const InvRule *rule, InvGenTree *t, const InvGenNode *node, int binary)
{
  int e;
  if ( rule->temporary_selector_07 )
    return;
  for ( e = 0; e < p && t->node[t->root].classes; ++e )
  {
    const InvRule *earlier = list[e];
    if ( earlier->temporary_selector_07 || !(earlier->type_class_mask_00 & t->node[t->root].classes) )
      continue;
    if ( (t->node[node->left].classes & ~inv_backend_match_operand_rule_list_accepts(earlier->left_rules_08, t, node->left))
         || (binary && (t->node[node->right].classes & ~inv_backend_match_operand_rule_list_accepts(earlier->right_rules_0c, t, node->right))) )
      continue;
    t->node[t->root].classes &= ~earlier->type_class_mask_00;
  }
}

/* a parse's tree with every kind its signature's set, joined into an alike tree found before or added */
static int table_add(InvTree *trees, int found, int max, const InvTree *parse)
{
  static InvTree t;
  int k, j;
  t = *parse;
  for ( k = 0; k < t.count; ++k )
    t.node[k].kind = signature_set(t.node[k].kind);
  for ( j = 0; j < found; ++j )
    if ( alike_but_kinds(&trees[j], trees[j].root, &t, t.root) )
    {
      join_kinds(&trees[j], trees[j].root, &t, t.root);
      return found;
    }
  if ( found < max )
    trees[found++] = t;
  return found;
}

int inv_inst(char (*lines)[INV_LINE], int count, InvTree *trees, int max)
{
  char key[1024];
  int k, n = 0, found, whole = 0;
  InvHashEntry item, *hit;
  {
    extern int inv_context_set, inv_context_taken, inv_context_frame_size, inv_context_frame_mode;
    /* the allocation context is part of the key: it decides which trees print the text; so is the search mode */
    n = inv_context_set ? snprintf(key, sizeof(key), "%x/%d/%d|", inv_context_taken, inv_context_frame_size, inv_context_frame_mode) : 0;
    if ( inv_context_shifted )
      n += snprintf(key + n, sizeof(key) - n, "s%x|", inv_context_shifted);   /* the shifted variables' scratch registers too */
    n += snprintf(key + n, sizeof(key) - n, "%c|", inv_whole_search ? 'w' : 'd');
  }
  for ( k = 0; k < count && n < (int)sizeof(key) - 1; ++k )
    n += snprintf(key + n, sizeof(key) - n, "%s", lines[k]);
  item.key = key;
  item.data = 0;
  whole = n < (int)sizeof(key) - 1;
  if ( whole && !inv_debug && hsearch_r(item, 0, &hit, &memo) && hit )
  {
    const MemoTrees *m = (const MemoTrees *)hit->data;
    k = m->count < max ? m->count : max;
    memcpy(trees, m->tree, k * sizeof(*trees));
    return k;
  }
  /* plain kinds first; only if none prints the text, the qualified ones (volatile
     0x80 changes code: MOVE.B #0,x instead of CLR.B x; const 0x40).  Within the shapes
     of the text's form first (dictionary), then over the whole grammar. */
  {
    static const int qualifiers[] = {0, 0x80, 0x40, 0xc0};
    static char form[512];
    int q, pass, slot = -1, known = 0, converted;
    if ( shape_key(lines, count, form, sizeof(form)) )
    {
      slot = (int)(text_hash(form) % SHAPE_ENTRIES);
      known = shapes[slot].used && shapes[slot].count && !lib_strcmp_inv(shapes[slot].key, form) && !inv_whole_search;
    }
    if ( !search_mode() )
    {
      /* the table: the whole grammar, then with conversions among the operands; every qualifier's parses joined */
      static InvTree parses[128];
      int got, x;
      found = 0;
      for ( pass = 1; pass < 3 && !found; ++pass )
      {
        with_conversions = pass == 2;
        shape_slot = -1;
        for ( q = 0; q < 4; ++q )
        {
          kind_qualifier = qualifiers[q];
          templates_matched = 0;
          got = inv_inst_search(lines, count, parses, 128);
          for ( x = 0; x < got; ++x )
            found = table_add(trees, found, max, &parses[x]);
        }
      }
      with_conversions = 0;
      kind_qualifier = 0;
      if ( !found )
        ++inv_inst_no_rule;
      slot = -1;   /* (no dictionary entry from a parse no compilation checked) */
    }
    else
    for ( found = 0, pass = known ? 0 : 1; pass < 3 && !found; ++pass )
    {
      /* the dictionary's shapes; the whole grammar; the whole grammar with conversion
         nodes among the operands.  Qualifiers and conversions change the kinds only: if
         no template printed the text, no later pass can */
      shape_slot = pass == 0 ? slot : -1;
      with_conversions = pass == 2 || inv_whole_search || (pass == 0 && shapes[slot].conversions);
      for ( q = 0; q < 4 && !found; ++q )
      {
        kind_qualifier = qualifiers[q];
        templates_matched = 0;
        found = inv_inst_search(lines, count, trees, max);
        if ( !templates_matched )
          break;
      }
      if ( !found && !templates_matched && pass >= 1 )
        break;
      if ( pass == 0 )
        found ? ++inv_shape_hits : ++inv_shape_misses;
    }
    converted = found && with_conversions;
    with_conversions = 0;
    shape_slot = -1;
    kind_qualifier = 0;
    if ( slot >= 0 && found )
    {
      shape_record(slot, form, trees, found);
      if ( converted )
        shapes[slot].conversions = 1;   /* this form needed the conversions pass */
    }
  }
  if ( whole && !inv_debug )
  {
    MemoTrees *m = (MemoTrees *)malloc(sizeof(MemoTrees) + found * sizeof(InvTree));
    if ( m )
    {
      m->count = found;
      memcpy(m->tree, trees, found * sizeof(*trees));
      item.key = strdup(key);
      item.data = m;
      if ( !item.key || !hsearch_r(item, 1, &hit, &memo) )
        free(item.key), free(m);   /* (the table full: not kept) */
    }
  }
  return found;
}

/* A frame offset printed after pushes through a copy of A7 carries a push-depth
   correction, "%-4-_998d(A0)": state of the emission, not of the tree.  At a '%'
   returns how many characters of the correction to skip (the templates are matched
   against the text without it; the checks compare the lines as printed). */
static int frame_correction(const char *text)
{
  int k = 2;
  if ( text[0] != '%' || text[1] != '-' || text[2] == '_' )
    return 0;
  while ( (text[k] >= '0' && text[k] <= '9') || (text[k] >= 'A' && text[k] <= 'F') || text[k] == 'x' )
    ++k;
  return starts(text + k, "-_998") ? k - 1 : 0;
}

/* the candidates of one search, in order, each once (a hash set) */
#define PENDING_SLOTS 8192
static InvTree *pending;   /* 4 * INV_INST_BUDGET + 1 trees, on the heap */

/* the large tables on the heap, zeroed like static storage: the test binary is linked at
   the compiler's fixed addresses, whose .bss must end below the program interpreter */
void *calloc(unsigned int count, unsigned int size);
__attribute__((constructor)) static void allocate_tables(void)
{
  hcreate_r(MEMO, &memo);
  shapes = calloc(SHAPE_ENTRIES, sizeof(*shapes));
  pending = calloc(4 * INV_INST_BUDGET + 1, sizeof(*pending));
}
static InvRule *pending_rule[4 * INV_INST_BUDGET + 1];
static int pending_start[4 * INV_INST_BUDGET + 1], pending_count;
static int pending_list[4 * INV_INST_BUDGET + 1], current_list = -1;   /* the opcode list a parse's rule was found in */
static int pending_virtual[4 * INV_INST_BUDGET + 1];   /* the register a virtual one printed as, or -1 */
static unsigned int pending_hash[4 * INV_INST_BUDGET + 1], pending_stamp[PENDING_SLOTS], search_stamp;
static int pending_slot[PENDING_SLOTS];

/* 1 added, 0 already there, -1 full */
static int add_pending(const InvTree *tr, InvRule *rule, int start)
{
  unsigned int h = tree_hash(tr, tr->root, 0);
  int slot = (int)(h % PENDING_SLOTS);
  for ( ; pending_stamp[slot] == search_stamp; slot = (slot + 1) % PENDING_SLOTS )
    if ( pending_hash[pending_slot[slot]] == h
         && inv_inst_tree_equal(&pending[pending_slot[slot]], pending[pending_slot[slot]].root, tr, tr->root) )
      return 0;
  if ( pending_count >= 4 * INV_INST_BUDGET )
    return -1;
  pending_stamp[slot] = search_stamp;
  pending_slot[slot] = pending_count;
  pending_hash[pending_count] = h;
  pending_rule[pending_count] = rule;
  pending_list[pending_count] = current_list;
  pending_start[pending_count] = start;
  pending_virtual[pending_count] = -1;
  pending[pending_count++] = *tr;
  return 1;
}

/* The rule table inverted for line counts: each instruction template's first line up to
   its first directive (literal text) and its number of lines.  A line that starts like a
   template's first line may begin an emission of that many lines. */
#define TEMPLATE_INDEX 1024
static struct
{
  char prefix[48];
  int length, lines;
} template_index[TEMPLATE_INDEX];
static int template_count = -1;

static void build_template_index(void)
{
  int op, r, k;
  template_count = 0;
  for ( op = 0; op < 98; ++op )
  {
    InvRule **list = rules_by_opcode[op];
    for ( r = 0; list && list[r] && template_count < TEMPLATE_INDEX; ++r )
    {
      const char *t = list[r]->template_10;
      int n = 0, lines = 1, j, dup;
      if ( !t || t[0] != '\t' )
        continue;
      for ( k = 0; t[k] && t[k] != '$' && t[k] != '{' && t[k] != '\n' && n < 47; ++k )
        template_index[template_count].prefix[n++] = t[k];
      template_index[template_count].prefix[n] = 0;
      for ( k = 0; t[k]; ++k )
        lines += t[k] == '\n';
      for ( j = 0, dup = 0; j < template_count && !dup; ++j )
        dup = template_index[j].lines == lines && template_index[j].length == n
              && !lib_strcmp_inv(template_index[j].prefix, template_index[template_count].prefix);
      if ( dup || n < 3 )
        continue;
      template_index[template_count].length = n;
      template_index[template_count++].lines = lines;
    }
  }
}

/* the line counts of the templates whose first line `line` starts like, longest first */
int inv_inst_template_lengths(const char *line, int *lengths, int max)
{
  int k, n = 0, j, q;
  if ( template_count < 0 )
    build_template_index();
  for ( k = 0; k < template_count; ++k )
  {
    const char *p = template_index[k].prefix;
    for ( j = 0; p[j] && line[j] == p[j]; ++j )
      ;
    if ( p[j] || template_index[k].lines < 2 )
      continue;
    for ( q = 0; q < n && lengths[q] != template_index[k].lines; ++q )
      ;
    if ( q == n && n < max )
      lengths[n++] = template_index[k].lines;
  }
  for ( k = 1; k < n; ++k )      /* longest first */
    for ( j = k; j > 0 && lengths[j] > lengths[j - 1]; --j )
      q = lengths[j], lengths[j] = lengths[j - 1], lengths[j - 1] = q;
  return n;
}

/* a runtime helper's template ("\t$x$N__muld$y$J3"): its argument count, else 0 */
static int helper_template(const char *t)
{
  int k, named = 0;
  for ( k = 0; t[k]; ++k )
  {
    if ( t[k] == '$' && t[k + 1] == 'N' )
      named = 1;
    if ( named && t[k] == '$' && t[k + 1] == 'J' && t[k + 2] >= '1' && t[k + 2] <= '9' )
      return t[k + 2] - '0';
  }
  return 0;
}

/* an argument push as an operand: the memory at the pushed address (PEA X: X's memory
   forms; MOVE.L Rn,-(A7): the memory Rn points to) */
static void push_alternatives(const Load *push, int kind, Alternatives *a)
{
  static Alternatives inner;
  int k, x, akinds[4];
  a->count = 0;
  if ( push->kind == -1 )
  {
    operand_or_load(push->source, kind, &inner);
    for ( x = 0; x < inner.count; ++x )
      if ( inner.tree[x].node[inner.tree[x].root].opcode == OP_INDIRECT )
        add_alternative(a, &inner.tree[x]);
    return;
  }
  for ( k = 0; k < address_kinds(kind, akinds); ++k )
  {
    operand_or_load(push->source, akinds[k], &inner);
    for ( x = 0; x < inner.count; ++x )
    {
      InvTree t;
      int v;
      if ( inner.tree[x].node[inner.tree[x].root].opcode == OP_INDIRECT )
        continue;            /* a pointer read from memory: not modelled */
      t.count = 0;
      v = graft(&t, &inner.tree[x], inner.tree[x].root);
      t.root = inv_inst_tree_add(&t, OP_INDIRECT, kind, 0, v, -1);
      if ( t.root >= 0 )
        add_alternative(a, &t);
    }
  }
}

static int inv_inst_search(char (*lines)[INV_LINE], int count, InvTree *trees, int max)
{
  static char check[16][INV_LINE], text[16 * INV_LINE];
  pending_count = 0;
  static Alternatives first, second;
  /* the kinds most frequent in real trees first (the first of each class is kept) */
  static const int kinds[] = {4, 0x24, 2, 0x22, 3, 0x23, INV_POINTER | 4, 10, 0x2a, 5, 0x25, 14, 0x2e, 6, 7,
                              INV_POINTER | 2, INV_POINTER | 3, INV_POINTER | 5, INV_POINTER | 0x22,
                              INV_POINTER | 0x23, INV_POINTER | 0x24, INV_POINTER | 0x25, INV_POINTER | 6,
                              INV_POINTER | 7};
  static char left_text[INV_LINE], right_text[INV_LINE];
  static int all_kinds[sizeof(kinds) / sizeof(kinds[0]) + 64];
  int start, k, j, op, found = 0, ki, x, y, length, end = count, has_right, kind_count, pushes = 0, push_index[8];
  if ( count < 1 || count > 16 )
    return 0;
  ++search_stamp;
  /* the usual kinds, then the declared types of the function's own identifiers
     (structures, function pointers: no basic kind prints them) */
  for ( kind_count = 0; kind_count < (int)(sizeof(kinds) / sizeof(kinds[0])); ++kind_count )
    all_kinds[kind_count] = kinds[kind_count];
  if ( !kind_qualifier )
  {
    /* and the functions' result types (a structure result lives in a frame temporary);
       the identifier table changes between statements only: computed once per statement */
    static int cached[64], cached_count, cached_generation = -1;
    int q;
    if ( cached_generation != inv_scope_generation )
    {
      static int functions[512];
      int fn = scope_kinds(functions, 512, 1), f;
      cached_count = scope_kinds(cached, 32, 0);
      for ( f = 0; f < fn && cached_count < 64; ++f )
      {
        int result = result_kind(functions[f]), sig = result >= 0 ? kind_signature(result) : -1;
        if ( sig < 0 || inv_inst_kind_type(result)->derivation_count )
          continue;
        for ( q = 0; q < cached_count && kind_signature(cached[q]) != sig; ++q )
          ;
        for ( k = 0; q == cached_count && k < (int)(sizeof(kinds) / sizeof(kinds[0])); ++k )
          if ( kind_signature(kinds[k]) == sig )
            q = -1;
        if ( q == cached_count )
          cached[cached_count++] = result;
      }
      cached_generation = inv_scope_generation;
    }
    for ( q = 0; q < cached_count; ++q )
      all_kinds[kind_count++] = cached[q];
  }
  /* inst's read-modify-write fallback: the last line stores a register an earlier
     load filled from the same operand ("MOVE.L X,D0 / op D0 / MOVE.L D0,X") */
  if ( count >= 3 )
  {
    Load last;
    if ( load_line(lines[count - 1], &last) == 0 && starts(lines[count - 1], "\tMOVE.") )
    {
      /* the store's target is memory: parse it as "\tMOVE.s\tRk,X" */
      const char *l = lines[count - 1];
      int c;
      for ( c = 8; l[c] && l[c] != ','; ++c )
        ;
      if ( l[c] == ',' && c == 10 && (l[8] == 'D' || l[8] == 'A') )
      {
        for ( k = 0; k + 1 < count; ++k )
        {
          Load first_load;
          int i2, same = 1;
          if ( !load_line(lines[k], &first_load) || first_load.target[0] != l[8] || first_load.target[1] != l[9] )
            continue;
          for ( i2 = 0; same && (first_load.source[i2] || (l[c + 1 + i2] && l[c + 1 + i2] != '\n')); ++i2 )
            same = first_load.source[i2] == l[c + 1 + i2];
          if ( same )
            end = count - 1;
        }
      }
    }
  }
  /* lines [0, start) are operand loads, [start, end) one rule's template, [end, count)
     the store-back */
  for ( start = 0; start < end; ++start )
  {
    loads = 0;
    pushes = 0;
    for ( k = 0; k < start; ++k )
    {
      if ( loads >= 8 )
        break;
      if ( load_line(lines[k], &load[loads]) )
        ++loads;
      else if ( push_line(lines[k], &load[loads]) )
        push_index[pushes++] = loads++;   /* a helper call's argument */
      else
        break;
    }
    if ( k < start )
      break;
    length = 0;
    for ( k = start; k < end; ++k )
      for ( j = 0; lines[k][j] && length < (int)sizeof(text) - 1; ++j )
      {
        text[length++] = lines[k][j];
        j += frame_correction(lines[k] + j);
      }
    text[length] = 0;
    for ( op = 0; op < 98; ++op )
    {
      InvRule **list = rules_by_opcode[op];
      int r;
      if ( !list )
        continue;
      current_list = op;
      for ( r = 0; list[r]; ++r )
      {
        Binding b;
        const char *t = list[r]->template_10;
        if ( !t || t[0] != '\t' )
          continue;            /* an instruction template starts with its tab */
        if ( !shape_allowed_rule(list[r], start) )
          continue;            /* not among the dictionary's shapes for this form */
        if ( pushes && !helper_template(t) )
          continue;            /* argument pushes go with a runtime helper's call only */
        b.left[0] = b.right[0] = 0;
        b.has_left = b.has_right = 0;
        b.left_edit = b.right_edit = 0;
        b.left_now = b.right_now = 0;
        for ( k = 0; k < 9; ++k )
          b.temp[k][0] = 0;
        b.left_region[0][0] = b.left_region[1][0] = b.right_region[0][0] = b.right_region[1][0] = 0;
        if ( !match(t, text, &b) )
          continue;
        ++templates_matched;
        if ( inv_debug )
        {
          char d[1024];
          lib_sprintf(d, "    rule %p op %d mask %x: left \"%s\" right \"%s\"\n", (void *)list[r], op,
                      list[r]->type_class_mask_00, b.has_left ? b.left : "-", b.has_right ? b.right : "-");
          debug_say(d);
        }
        if ( helper_template(t) )
        {
          /* a runtime helper call: the operands are the pushed arguments, the last pushed
             first (C order: dst, then the sources) */
          int arguments = helper_template(t), ki2;
          if ( arguments != pushes )
            continue;
          for ( ki2 = 0; ki2 < kind_count; ++ki2 )
          {
            int kind = all_kinds[ki2] | kind_qualifier, earlier, a0, a1, a2, n0, n1, n2, xop = -1, hop;
            static Alternatives args[3];
            if ( kind_class(kind) < 0 || !((list[r]->type_class_mask_00 >> kind_class(kind)) & 1) )
              continue;
            for ( earlier = 0; earlier < ki2 && kind_signature(all_kinds[earlier] | kind_qualifier) != kind_signature(kind); ++earlier )
              ;
            if ( earlier < ki2 )
              continue;
            /* the rule's own opcode; the operator of the right side is the list's (crunch's
               right-hand rule list: an assignment of a + b matched by the rules of +) */
            hop = list[r]->node_opcode_05;
            if ( hop == OP_ASSIGN && arguments == 3 )
              xop = op != OP_ASSIGN ? op : list[r]->right_rules_0c && list[r]->right_rules_0c[0] ? list[r]->right_rules_0c[0]->node_opcode_05 : -1;
            for ( a0 = 0; a0 < arguments; ++a0 )
              push_alternatives(&load[push_index[arguments - 1 - a0]], kind, &args[a0]);
            n0 = args[0].count;
            n1 = arguments > 1 ? args[1].count : 1;
            n2 = arguments > 2 ? args[2].count : 1;
            for ( a0 = 0; a0 < n0; ++a0 )
              for ( a1 = 0; a1 < n1; ++a1 )
                for ( a2 = 0; a2 < n2; ++a2 )
                {
                  InvTree tr;
                  int i0, i1 = -1, i2 = -1;
                  tr.count = 0;
                  i0 = graft(&tr, &args[0].tree[a0], args[0].tree[a0].root);
                  if ( arguments > 1 )
                    i1 = graft(&tr, &args[1].tree[a1], args[1].tree[a1].root);
                  if ( arguments > 2 )
                    i2 = graft(&tr, &args[2].tree[a2], args[2].tree[a2].root);
                  if ( hop == OP_ASSIGN && arguments == 3 && xop > 0 )
                    tr.root = inv_inst_tree_add(&tr, OP_ASSIGN, kind, 0, i0, inv_inst_tree_add(&tr, xop, kind, 0, i1, i2));
                  else if ( hop == OP_ASSIGN && arguments == 2 )
                  {
                    /* a conversion between the floating kinds: the source typed the other */
                    tr.node[i1].kind = kind_class(kind) == kind_class(6) ? 7 : 6;
                    tr.root = inv_inst_tree_add(&tr, OP_ASSIGN, kind, 0, i0, inv_inst_tree_add(&tr, OP_CONVERT, kind, 0, i1, -1));
                  }
                  else if ( hop >= OP_ADD_ASSIGN && hop <= OP_MOD_ASSIGN && arguments == 2 )
                    tr.root = inv_inst_tree_add(&tr, hop, kind, 0, i0, i1);
                  else if ( hop == OP_TEST && arguments == 1 )
                    tr.root = inv_inst_tree_add(&tr, OP_TEST, kind, 0, i0, -1);
                  else if ( hop == OP_ASSIGN && arguments == 1 )
                  {
                    /* a conversion through D0: a floating result stored at the pushed
                       address from the integer in D0, or an integer result in D0 from the
                       floating value at the pushed address */
                    static const int integers[] = {2, 0x22, 3, 0x23, 4, 0x24, 5, 0x25};
                    int floating = kind_class(kind) == kind_class(6) || kind_class(kind) == kind_class(7), q, added;
                    for ( q = 0; q < (floating ? 8 : 2); ++q )
                    {
                      InvTree cv = tr;
                      int src;
                      if ( floating )
                      {
                        src = inv_inst_tree_add(&cv, OP_REG, integers[q], 0, -1, -1);
                        cv.root = inv_inst_tree_add(&cv, OP_ASSIGN, kind, 0, i0, inv_inst_tree_add(&cv, OP_CONVERT, kind, 0, src, -1));
                      }
                      else
                      {
                        cv.node[i0].kind = q ? 7 : 6;
                        src = inv_inst_tree_add(&cv, OP_REG, kind, 0, -1, -1);
                        cv.root = inv_inst_tree_add(&cv, OP_ASSIGN, kind, 0, src, inv_inst_tree_add(&cv, OP_CONVERT, kind, 0, i0, -1));
                      }
                      if ( cv.root < 0 || !shape_allowed_tree(list[r], start, &cv) )
                        continue;
                      if ( (added = add_pending(&cv, list[r], start)) < 0 )
                        goto collected;
                    }
                    continue;
                  }
                  else
                    continue;
                  if ( tr.root < 0 || !shape_allowed_tree(list[r], start, &tr) )
                    continue;
                  if ( add_pending(&tr, list[r], start) < 0 )
                    goto collected;
                }
          }
          continue;
        }
        unsigned int left_set[4] = {0, 0, 0, 0}, right_set[4] = {0, 0, 0, 0};
        list_opcodes(list[r]->left_rules_08, left_set, 0);
        list_opcodes(list[r]->right_rules_0c, right_set, 0);
        /* a call's kind is its function's result type */
        int call_kinds[MAX_ALTERNATIVES], call_count = 0;
        if ( op == OP_CALL && b.has_left )
        {
          operands_both_kinds(b.left, 4, &first);
          if ( b.left[0] == '(' && address_register(b.left + 1) < 0 )
          {
            /* "(An)": a function pointer in a register, typed as one of the function's
               own identifiers (a register variable) */
            char reg[4];
            int base, sk, sn;
            static int skinds[512];
            reg[0] = b.left[1], reg[1] = b.left[2], reg[2] = 0;
            base = address_register(reg);
            {
              static int generation = -1, count_cached;
              if ( generation != inv_scope_generation )
                count_cached = scope_kinds(skinds, 512, 1), generation = inv_scope_generation;
              sn = base >= 0 && b.left[3] == ')' && !b.left[4] ? count_cached : 0;
            }
            static int seen[64];
            int seen_count = 0;
            for ( sk = 0; sk < sn; ++sk )
            {
              int pointer = pointer_kind(inv_inst_kind_type(skinds[sk])), rg, result = result_kind(skinds[sk]), q, sig;
              InvTree ft;
              if ( pointer < 0 || result < 0 )
                continue;
              /* one function type per result signature: the call prints alike (a result
                 without derivations by its plain kind when the derived form has none) */
              sig = kind_signature(result);
              if ( sig < 0 && !inv_inst_kind_type(result)->derivation_count )
                sig = kind_signature(inv_inst_kind_type(result)->kind_qualifiers);
              for ( q = 0; q < seen_count && seen[q] != sig; ++q )
                ;
              if ( inv_debug )
              {
                char d[200];
                const InvType *ft2 = inv_inst_kind_type(skinds[sk]);
                lib_sprintf(d, "      function type %x: %x %x %x %p -> result sig %x%s\n", skinds[sk], ft2->kind_qualifiers,
                            ft2->derivation_count, ft2->derivation_index, ft2->derivation_table, sig, q < seen_count ? " (seen)" : "");
                debug_say(d);
              }
              if ( q < seen_count || seen_count >= 64 )
                continue;
              seen[seen_count++] = sig;
              ft.count = 0;
              rg = inv_inst_tree_add(&ft, OP_REG, pointer, base, -1, -1);
              ft.root = inv_inst_tree_add(&ft, OP_INDIRECT, skinds[sk], 0, rg, -1);
              add_alternative(&first, &ft);
            }
            if ( sn )
            {
              /* a function pointer variable's own type in the register, its pointee read */
              static int pointers[64], pointees[64];
              int pn = function_pointer_kinds(pointers, pointees, 64), p;
              for ( p = 0; p < pn; ++p )
              {
                InvTree ft;
                int rg;
                ft.count = 0;
                rg = inv_inst_tree_add(&ft, OP_REG, pointers[p], base, -1, -1);
                ft.root = inv_inst_tree_add(&ft, OP_INDIRECT, pointees[p], 0, rg, -1);
                add_alternative(&first, &ft);
              }
            }
          }
          for ( x = 0; x < first.count && call_count < MAX_ALTERNATIVES; ++x )
          {
            const InvTreeNode *f = &first.tree[x].node[first.tree[x].root];
            int rk = f->opcode == OP_INDIRECT ? result_kind(f->kind) : -1, variant;
            for ( variant = 0; variant < 2 && rk >= 0; ++variant )
            {
              /* the result type as derived, and (no derivation left) as its plain kind */
              int ck = rk;
              if ( variant )
              {
                const InvType *r = inv_inst_kind_type(rk);
                if ( r->derivation_count )
                  break;
                ck = r->kind_qualifiers;
              }
              for ( y = 0; y < call_count && call_kinds[y] != ck; ++y )
                ;
              if ( y == call_count && !kind_qualifier && call_count < MAX_ALTERNATIVES )
                call_kinds[call_count++] = ck;
            }
          }
        }
        for ( ki = 0; ki < (op == OP_CALL ? call_count : kind_count); ++ki )
        {
          int kind = op == OP_CALL ? call_kinds[ki] : all_kinds[ki] | kind_qualifier, earlier;
          if ( kind_class(kind) < 0 || !((list[r]->type_class_mask_00 >> kind_class(kind)) & 1) )
            continue;          /* this rule cannot be the one inst chose for this type */
          for ( earlier = 0; op != OP_CALL && earlier < ki && kind_signature(all_kinds[earlier] | kind_qualifier) != kind_signature(kind); ++earlier )
            ;
          if ( op != OP_CALL && earlier < ki )
            continue;          /* an earlier kind of this class prints alike */
          if ( b.has_left && op == OP_CALL )
            ;                  /* computed above with the function types */
          else if ( b.has_left )
          {
            operand_by_grammar(list[r]->left_rules_08, b.left, kind, &first);
            if ( (left_set[0] >> 25) & 1 )
              add_conversions(b.left, kind, &first);
            if ( op == OP_EXTEND_IN_PLACE )
            {
              /* an extension in place: the register holds the narrower value */
              static const int narrower[] = {2, 0x22, 3, 0x23};
              static Alternatives source;
              int q, z;
              for ( q = 0; q < 4; ++q )
              {
                operand_or_load(b.left, narrower[q], &source);
                for ( z = 0; z < source.count; ++z )
                  add_alternative(&first, &source.tree[z]);
              }
            }
          }
          else if ( list[r]->left_rules_08 )
            implicit_constants(kind, &first);   /* the rule itself fixes the operand (CLR = 0) */
          else
            first.count = 1, first.tree[0].count = 0, first.tree[0].root = -1, first.loaded[0] = 0;
          if ( b.has_right )
          {
            operand_by_grammar(list[r]->right_rules_0c, b.right, kind, &second);
            if ( (right_set[0] >> 25) & 1 )
              add_conversions(b.right, kind, &second);
            if ( op == OP_CONVERT && list[r]->node_opcode_05 == OP_ASSIGN )
            {
              /* an assignment of a conversion matched by the conversion's own rules
                 (crunch's right-hand rule list): the converted source */
              second.count = 0;
              add_conversions(b.right, kind, &second);
            }
            else if ( op == OP_CONVERT )
            {
              /* a conversion's source has a kind of its own: each kind of a class the
                 rule's right list takes (inst matches the operand by its rules' masks) */
              static Alternatives source;
              unsigned int classes = list_classes(list[r]->right_rules_0c, 0);
              int q, z, e2;
              for ( q = 0; q < kind_count; ++q )
              {
                int sk = all_kinds[q] | kind_qualifier, c2 = kind_class(sk);
                if ( c2 < 0 || !((classes >> c2) & 1) || c2 == kind_class(kind) )
                  continue;
                for ( e2 = 0; e2 < q && kind_signature(all_kinds[e2] | kind_qualifier) != kind_signature(sk); ++e2 )
                  ;
                if ( e2 < q )
                  continue;
                operand_by_grammar(list[r]->right_rules_0c, b.right, sk, &source);
                for ( z = 0; z < source.count; ++z )
                  if ( source.loaded[z] )
                    add_loaded(&second, &source.tree[z]);
                  else
                    add_alternative(&second, &source.tree[z]);
              }
            }
          }
          else if ( b.right_region[0][0] )
            region_constant(b.right_region, kind, &second);
          else if ( list[r]->right_rules_0c && op != OP_PUSH && op != OP_TEST && op != OP_NEG_IN_PLACE && op != OP_COMPL_IN_PLACE )
            implicit_constants(kind, &second);
          has_right = b.has_right || b.right_region[0][0]
                      || (list[r]->right_rules_0c && op != OP_PUSH && op != OP_TEST && op != OP_NEG_IN_PLACE && op != OP_COMPL_IN_PLACE);
          if ( inv_debug )
          {
            char d[256];
            int ax, acc = 0, accr = 0;
            for ( ax = 0; ax < first.count; ++ax )
              acc += first.tree[ax].root >= 0 && (first.loaded[ax] || accepted(&first.tree[ax], left_set));
            for ( ax = 0; ax < second.count; ++ax )
              accr += second.loaded[ax] || accepted(&second.tree[ax], right_set);
            {
              int ga = 0, gr = 0, ax2;
              for ( ax2 = 0; ax2 < first.count; ++ax2 )
                ga += first.tree[ax2].root >= 0 && !first.loaded[ax2] && list[r]->left_rules_08
                      && grammar_accepts(list[r]->left_rules_08, &first.tree[ax2], first.tree[ax2].root, 0);
              for ( ax2 = 0; ax2 < second.count; ++ax2 )
                gr += !second.loaded[ax2] && list[r]->right_rules_0c
                      && grammar_accepts(list[r]->right_rules_0c, &second.tree[ax2], second.tree[ax2].root, 0);
              lib_sprintf(d, "      kind %x class %d: left %d (%d accepted, %d by grammar), right %d (%d accepted, %d by grammar)\n",
                          kind, kind_class(kind), first.count, acc, ga, has_right ? second.count : -1, accr, gr);
              debug_say(d);
              for ( ax2 = 0; ax2 < second.count && ax2 < 40 && op == OP_CONVERT; ++ax2 )
              {
                char tt[512];
                inv_inst_tree_text(&second.tree[ax2], second.tree[ax2].root, tt, sizeof(tt));
                lib_sprintf(d, "        right %s%s\n", tt, grammar_accepts(list[r]->right_rules_0c, &second.tree[ax2], second.tree[ax2].root, 0) ? " (grammar)" : "");
                debug_say(d);
              }
            }
          }
          for ( x = 0; x < first.count; ++x )
            for ( y = 0; y < (has_right ? second.count : 1); ++y )
            {
              InvTree tr;
              int li = -1, ri = -1, n;
              if ( (first.tree[x].root >= 0 && !first.loaded[x] && !accepted(&first.tree[x], left_set))
                   || (has_right && !second.loaded[y] && !accepted(&second.tree[y], right_set)) )
                continue;
              if ( (first.tree[x].root >= 0 && !first.loaded[x] && list[r]->left_rules_08
                    && !grammar_accepts(list[r]->left_rules_08, &first.tree[x], first.tree[x].root, 0))
                   || (has_right && !second.loaded[y] && list[r]->right_rules_0c
                       && !grammar_accepts(list[r]->right_rules_0c, &second.tree[y], second.tree[y].root, 0)) )
                continue;      /* no rule of the operand's list takes it (by opcode, class, register) */
              if ( op == OP_CALL && first.tree[x].root >= 0 )
              {
                /* a call is typed by its own function's result */
                const InvTreeNode *f = &first.tree[x].node[first.tree[x].root];
                int rk = f->opcode == OP_INDIRECT ? result_kind(f->kind) : -1;
                if ( rk >= 0 && rk != kind && (inv_inst_kind_type(rk)->derivation_count || inv_inst_kind_type(rk)->kind_qualifiers != kind) )
                  continue;
              }
              tr.count = 0;
              if ( first.tree[x].root >= 0 )
                li = graft(&tr, &first.tree[x], first.tree[x].root);
              if ( has_right )
                ri = graft(&tr, &second.tree[y], second.tree[y].root);
              tr.root = inv_inst_tree_add(&tr, op == OP_CONVERT && list[r]->node_opcode_05 == OP_ASSIGN ? 51 : op, kind, 0, li, ri);
              if ( tr.root < 0 || !shape_allowed_tree(list[r], start, &tr) )
                continue;
              /* the candidates in order, each once (checked below in windows) */
              if ( add_pending(&tr, list[r], start) < 0 )
                goto collected;
              if ( tr.node[tr.root].opcode == OP_ASSIGN && li >= 0 && tr.node[li].opcode == OP_REG
                   && (tr.node[li].value == 0 || tr.node[li].value == 1 || tr.node[li].value == 8 || tr.node[li].value == 9) )
              {
                /* crunch materializes into a virtual register (-1) and inst picks the
                   scratch register it prints: the same assignment so */
                InvTree virt = tr;
                int printed = tr.node[li].value, added;
                virt.node[li].value = -1;
                if ( (added = add_pending(&virt, list[r], start)) < 0 )
                  goto collected;
                if ( added > 0 )
                  pending_virtual[pending_count - 1] = printed;
              }
            }
        }
      }
    }
  }
collected:
  if ( !search_mode() )
  {
    /* the table: every structural parse (no tree run through inst) that inst's own choice gives, its virtual register
       set */
    for ( j = 0; j < pending_count && found < max && found < 128; ++j )
    {
      if ( !pending_start[j] && !first_fit(pending_list[j], pending_rule[j], &pending[j]) )
        continue;   /* (after operand loads inst saw the loaded registers, not these subtrees: crunch lowers them first) */
      trees[found] = pending[j];
      if ( pending_virtual[j] >= 0 )
      {
        InvTree *f = &trees[found];
        int q;
        for ( q = 0; q < f->count; ++q )
          if ( f->node[q].opcode == OP_REG && f->node[q].value == -1 )
            f->node[q].value = pending_virtual[j];
      }
      found_rule[found] = pending_rule[j], found_start[found] = pending_start[j], found_signature[found] = 0;
      ++found;
    }
    return found;
  }
  /* the checks, in windows of INV_PARALLEL candidates run at once: inst on each, then
     codexp (crunch's own call of inst: volatile stores, ...) for the statements inst
     alone does not print so.  Before each window the candidates of a type-class
     signature already found are passed over (they print alike), as one by one. */
  {
    static InvCheck checks[INV_PARALLEL], again[INV_PARALLEL];
    int next = 0, checked = 0;
    while ( next < pending_count )
    {
      int window[INV_PARALLEL], w = 0, c, extra = 0, second_pass[INV_PARALLEL];
      while ( next < pending_count && w < INV_PARALLEL )
      {
        unsigned int sh = tree_hash(&pending[next], pending[next].root, 1);
        for ( j = 0; j < found && (found_signature[j] != sh
                                   || !prints_alike(&trees[j], trees[j].root, &pending[next], pending[next].root)); ++j )
          ;
        if ( j == found )
          window[w++] = next;
        ++next;
      }
      if ( checked + w > INV_INST_BUDGET )
      {
        ++inv_budget_exhausted;
        w = INV_INST_BUDGET - checked;   /* the budget of forward checks for one emission */
        next = pending_count;
      }
      checked += w;
      for ( c = 0; c < w; ++c )
        checks[c].tree = &pending[window[c]], checks[c].codexp = 0;
      inv_inst_check_batch(checks, w);
      for ( c = 0; c < w; ++c )
        if ( (checks[c].count != count || !same_lines(checks[c].lines, lines, count))
             && statement_opcode(pending[window[c]].node[pending[window[c]].root].opcode) )
        {
          again[extra].tree = &pending[window[c]], again[extra].codexp = 1;
          second_pass[extra++] = c;
        }
      inv_inst_check_batch(again, extra);
      for ( c = 0; c < extra; ++c )
        checks[second_pass[c]] = again[c];
      for ( c = 0; c < w; ++c )
      {
        const InvTree *t = &pending[window[c]];
        if ( inv_debug )
        {
          char d[1200], tt[1024];
          inv_inst_tree_text(t, t->root, tt, sizeof(tt));
          lib_sprintf(d, "      check %s: %d lines%s%s", tt, checks[c].count, checks[c].count > 0 ? " | " : "\n",
                      checks[c].count > 0 ? checks[c].lines[0] : "");
          debug_say(d);
        }
        if ( checks[c].count != count || !same_lines(checks[c].lines, lines, count) )
          continue;
        /* one tree per type-class signature: kinds of one class print alike, and the
           variants would crowd out the other shapes */
        {
          unsigned int sh = tree_hash(t, t->root, 1);
          for ( j = 0; j < found && (found_signature[j] != sh || !prints_alike(&trees[j], trees[j].root, t, t->root)); ++j )
            ;
          if ( j == found && found < max && found < 128 )
          {
            found_rule[found] = pending_rule[window[c]], found_start[found] = pending_start[window[c]];
            found_signature[found] = sh;
            trees[found] = *t;
            if ( pending_virtual[window[c]] >= 0 )
            {
              /* for the symbolic execution: the register it printed */
              InvTree *f = &trees[found];
              int q;
              for ( q = 0; q < f->count; ++q )
                if ( f->node[q].opcode == OP_REG && f->node[q].value == -1 )
                  f->node[q].value = pending_virtual[window[c]];
            }
            ++found;
          }
        }
      }
    }
  }
  return found;
}

/* ccm_edit_displacement's model and inverse, for their test */
const char *inv_inst_edit_displacement(const char *text, int edit, char *out)
{
  return edited(text, edit, out);
}
const char *inv_inst_unedit_displacement(const char *text, int edit, char *out)
{
  return unedit(text, edit, out);
}

/* Trace inverse of inst (0044db64), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the nodes' words (a journal: the
   tree before, the constructors' and clones' results as made, crunch's trees at entry and
   after, the trees after the expansion, strip_operators, the loads, materializations and
   bit-field rewrites) and the inst state (the registers taken, the stack adjustment), the
   matcher's published words from its records (backend_match_operand_rule_list: the operand
   text, mask, header words, pending node, rule and score, the auxiliary operand's): the
   wanted register (the wanted rule's +6 for an assignment to a register or a register
   class of the opcode), the operand match flags (32 but for 34, 64, 65, 66), the type class
   (backend_type_class; 19 its selector); an assignment of a free register node to a
   register node of no register becomes the right node (copy_words48, its type kept); a push
   with a stack adjustment tries the PEA rule; each rule of the list (its class mask, its
   selector set by strchr, not register 1 for a restricted condition, a right rule for the
   right operand's opcode) matches the left operand (its text saved: backend_save_operand_text,
   its header words copied; else a pending load scored) and a right one, counts its
   temporaries (backend_count_required_temporaries of the masks) and either emits (the headers
   copied, close_call_spills, backend_expand_rule_template, save_registers/restore_registers
   around rputs, check_output_stream, the destination's reuse invalidated: ccm_bind_special_
   temporary, backend_invalidate_register_mask, invalidate_reuse_through, invalidate_memory_class
   of the type class, trkadd; the texts released, the trees' registers released; the node a
   register store's right node, a push 14, a condition or data 5, else the stripped left
   operand) or competes for the best (fewest temporaries, then the scores); after the rules
   the normalization fallback (the operand crunched, inst again), the opcode 66 rewrite, the
   compound assignment split, the bit-field test and assignment, the direct operands
   materialized (inst again), the left register operand cloned into an assignment; with a
   best rule the pending loads (backend_clone_expression_form of the operands to keep, the
   scores swapped by value, load), inst of the best rule alone with flag 4, the saved
   destination restored, the registers' dependencies invalidated, the register stores
   (ccm_make_register_store, find_register_node) and the node crunched again.  So the
   journal, the state and the trace give the value, the registers taken after and the node's
   words after (inv_inst_member: 1, 0, or -1 for the debug dump, the internal errors, the trap
   stubs select_push_operand_rule and prepend_register_store, and a node the journal does not
   give). */
extern char opt_37_it __asm__("DAT_004be677");
extern char opt_55_it __asm__("DAT_004be695");
extern short register_type_class_masks_it[] __asm__("DAT_004bc590");
extern short opcode_register_classes_it[] __asm__("DAT_004bd4d0");
extern unsigned int register_masks_it[24] __asm__("DAT_004bc490");
extern unsigned char opcode_class_flags_it[98] __asm__("DAT_004bd5a0");
extern char frame_pointer_mode_it __asm__("DAT_004bd6a1");
/* the frame's registers, never a temporary: A7, and A6 under a frame link (frame_pointer_mode 3: dofunc 00445424 keeps
   the frame register in registers_taken, at 770-772) */
static unsigned int frame_registers(void)
{
  return 1u << 15 | (frame_pointer_mode_it == 3 ? 1u << 14 : 0);
}
extern const char *type_selector_sets_it[] __asm__("PTR_DAT_004acff0");
extern InvRule *pea_push_rule_list_it __asm__("PTR_DAT_004b22a0");
extern unsigned int left_header_it[2] __asm__("DAT_004bcd08");
extern unsigned int right_header_it[2] __asm__("DAT_004bccf8");
extern unsigned int operand_header_words_it[2] __asm__("DAT_004bdc5c");
extern char output_storage_it __asm__("DAT_004bcd20");
extern FILE *asm_output_it __asm__("DAT_004a26c0");

typedef struct { unsigned int pointer; InvNode node; } ItNode;
typedef struct { unsigned int text, node, rule, score; } ItMatch;   /* (a best match: text, pending node and rule, packed score) */
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  ItNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int taken, stack_adjustment;
  unsigned int operand_mask, pending_node, pending_rule, pending_score, operand_text, header[2];   /* (the matcher's published words) */
  unsigned int aux_mask, aux_node, aux_text, aux_rule, aux_score;
} ItState;

static int it_compare(const void *a, const void *b)
{
  unsigned int x = ((const ItNode *)a)->pointer, y = ((const ItNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void it_kept(void *node)
{
  (void)node;
}

static int it_set(ItState *s, unsigned int pointer, const InvNode *node)
{
  ItNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, it_compare)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node;
  return 1;
}

static InvNode *it_node(ItState *s, unsigned int pointer)
{
  ItNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, it_compare)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (its entries in record order) */
static int it_applied(ItState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !it_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

/* the next record of the kind (of the first argument unless any); the journal applied after it */
static const InvDriverCall *it_take(ItState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !it_applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

/* a node's opcode, -1000 for one the journal does not give */
static int it_opcode(ItState *s, unsigned int pointer)
{
  const InvNode *n = it_node(s, pointer);
  return n ? (signed char)n->opcode_0a : -1000;
}

/* crunch's tree at entry (the journal's next entries, in its walk's order) the nodes' words as made */
static int it_entry_tree(ItState *s, unsigned int pointer)
{
  const InvNode *n;
  int flags, status;
  unsigned int left, right, third;
  if ( !pointer )
    return 1;
  if ( !(n = it_node(s, pointer)) )
    return -1;
  if ( s->applied >= s->journal_count || s->journal[s->applied].record != s->k || s->journal[s->applied].pointer != pointer
       || memcmp(&s->journal[s->applied].node, n, sizeof(*n)) )
    return 0;
  ++s->applied, flags = opcode_class_flags_it[(signed char)n->opcode_0a];
  if ( flags & 0x10 )
    return 1;
  left = n->left_1c, right = n->right_20, third = n->third_24;
  if ( (status = it_entry_tree(s, left)) != 1 || (flags & 0x20) )
    return status;
  if ( (status = it_entry_tree(s, right)) != 1 || (flags & 0x40) )
    return status;
  return it_entry_tree(s, third);
}

/* a node crunched (the rule, the flags, the context opcode; a slot: its word before and after) */
static int it_crunched(ItState *s, unsigned int node, unsigned int rule, unsigned int flags, unsigned int context, int slotted, unsigned int *slot)
{
  const InvDriverCall *c;
  const InvNode *n;
  int status;
  if ( !(c = it_take(s, INV_DRIVER_CRUNCH, node, 0, &status)) )
    return status;
  if ( c->b != rule || c->c != flags || c->d || c->e != context || (!slotted && c->out) || (slotted && !c->out) )
    return 0;
  if ( !(n = it_node(s, node)) )
    return -1;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_CRUNCH_STATE || s->calls[s->k].a != (unsigned int)(int)(signed char)n->opcode_0a )
    return 0;
  c = &s->calls[s->k++];
  if ( c->b != n->left_1c || c->c != n->right_20 || (slotted ? c->out != *slot : c->out || c->value) )
    return 0;
  if ( slotted )
    *slot = c->value;
  if ( (status = it_entry_tree(s, node)) != 1 )
    return status;
  return it_applied(s) ? 1 : -1;
}

/* the operands matched: the value, the published words */
static int it_matched(ItState *s, unsigned int list, unsigned int node, unsigned int mask, int wanted, unsigned int flags, int *matched)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = it_take(s, INV_DRIVER_MATCH_RULES, list, 0, &status)) )
    return status;
  if ( c->b != node || c->c != mask || c->d != (unsigned int)wanted || c->e != flags )
    return 0;
  *matched = c->value != 0;
  if ( !(c = it_take(s, INV_DRIVER_MATCH_PUBLISHED, 0, 1, &status)) )
    return status;
  s->operand_mask = c->a, s->pending_node = c->b, s->pending_rule = c->c, s->pending_score = c->d, s->operand_text = c->e, s->header[0] = c->out;
  if ( !(c = it_take(s, INV_DRIVER_MATCH_AUXILIARY, 0, 1, &status)) )
    return status;
  s->aux_mask = c->a, s->aux_node = c->b, s->aux_text = c->c, s->aux_rule = c->d, s->aux_score = c->e, s->header[1] = c->out;
  return 1;
}

/* a text released */
static int it_released(ItState *s, unsigned int text)
{
  int status;
  return it_take(s, INV_DRIVER_RELEASE_TEXT, text, 0, &status) ? 1 : status;
}

/* a record of the first argument (a tree, a mask): its value */
static int it_called(ItState *s, int kind, unsigned int a, unsigned int *value)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = it_take(s, kind, a, 0, &status)) )
    return status;
  if ( value )
    *value = c->value;
  return 1;
}

/* the node's words those of another node, its type kept (copy_words8 out, copy_words48, copy_words8 back) */
static int it_replaced(ItState *s, unsigned int node, unsigned int source)
{
  const InvDriverCall *c;
  const InvNode *n = it_node(s, node), *m;
  unsigned int saved, words[2];
  int status;
  if ( !n )
    return -1;
  if ( !(c = it_take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
    return status;
  if ( c->b != node || c->c != ((const unsigned int *)n)[0] || c->d != ((const unsigned int *)n)[1] )
    return 0;
  saved = c->a, words[0] = c->c, words[1] = c->d;
  if ( !(c = it_take(s, INV_DRIVER_COPY48, node, 0, &status)) )
    return status;
  if ( c->b != source )
    return 0;
  if ( !(m = it_node(s, source)) )
    return -1;
  *it_node(s, node) = *m;
  if ( !(c = it_take(s, INV_DRIVER_COPY8, node, 0, &status)) )
    return status;
  if ( c->b != saved || c->c != words[0] || c->d != words[1] )
    return 0;
  memcpy(it_node(s, node), words, sizeof(words));
  return 1;
}

static int it_loaded(ItState *s, const ItMatch *m)
{
  const InvDriverCall *c;
  int status;
  if ( !(c = it_take(s, INV_DRIVER_LOAD, m->rule, 0, &status)) )
    return status;
  return c->b == m->node && !c->c;
}

static int it_inst(ItState *s, InvRule *const *rule_list, unsigned int node, const InvRule *wanted_rule, unsigned int flags, int *value);

/* the emission of a rule: the instruction printed, the destination's reuse invalidated, the
   texts and trees released, the node replaced or rewritten */
static int it_emitted(ItState *s, const InvRule *rule, unsigned int node, int opcode, unsigned int left_node, unsigned int right_node, unsigned int flags,
                      unsigned int masks, unsigned int left_text, unsigned int right_text, const unsigned int *left_words, const unsigned int *right_words,
                      int *value)
{
  const InvDriverCall *c;
  const InvNode *ln, *rn;
  unsigned int preserved, class_flags = opcode_class_flags_it[opcode], request_value = flags & 1, assignment_return = flags & 0x10;
  int status;
  if ( !(c = it_take(s, INV_DRIVER_COPY8, (unsigned int)left_header_it, 0, &status)) )
    return status;
  if ( c->c != left_words[0] || c->d != left_words[1] )
    return 0;
  if ( !(c = it_take(s, INV_DRIVER_COPY8, (unsigned int)right_header_it, 0, &status)) )
    return status;
  if ( right_words && (c->c != right_words[0] || c->d != right_words[1]) )
    return 0;
  if ( (status = it_called(s, INV_DRIVER_CLOSE_CALL_SPILLS, node, 0)) != 1 )
    return status;
  if ( !(c = it_take(s, INV_DRIVER_RULE_EXPAND, (unsigned int)rule, 0, &status)) )
    return status;
  if ( c->b != node || c->c != masks || c->d != left_text || ((class_flags & 0x40) && c->e != right_text) )
    return 0;
  preserved = c->value;
  if ( preserved && (status = it_called(s, INV_DRIVER_SAVE_REGISTERS, preserved, 0)) != 1 )
    return status;
  if ( !(c = it_take(s, INV_DRIVER_RPUTS, (unsigned int)&output_storage_it, 0, &status)) )
    return status;
  if ( c->b != (unsigned int)asm_output_it )
    return 0;
  if ( preserved && (status = it_called(s, INV_DRIVER_RESTORE_REGISTERS, preserved, 0)) != 1 )
    return status;
  if ( (status = it_called(s, INV_DRIVER_CHECK_OUTPUT, (unsigned int)asm_output_it, 0)) != 1 )
    return status;
  if ( class_flags & 0x84 )
  {
    if ( !(ln = it_node(s, left_node)) )
      return -1;
    if ( (signed char)ln->opcode_0a == 10 )
    {
      if ( ln->left_1c >= 24 )
        return -1;
      if ( opcode == 51 )
      {
        if ( !(c = it_take(s, INV_DRIVER_BIND_SPECIAL, ln->left_1c, 0, &status)) )
          return status;
        if ( c->b != right_node )
          return 0;
      }
      else if ( (status = it_called(s, INV_DRIVER_INVALIDATE_MASK, register_masks_it[ln->left_1c], 0)) != 1 )
        return status;
    }
    else
    {
      unsigned int memory_class;
      if ( (signed char)ln->opcode_0a == 19 && (ln->flags_08 & 3) )
        status = it_called(s, INV_DRIVER_INVALIDATE_REUSE, left_node, 0);
      else if ( ln->flags_08 & 4 )
        status = it_called(s, INV_DRIVER_INVALIDATE_MEMORY, ln->unknown_2c, 0);
      else if ( (status = it_called(s, INV_DRIVER_TYPE_CLASS, left_node, &memory_class)) == 1 )
        status = it_called(s, INV_DRIVER_INVALIDATE_MEMORY, memory_class, 0);
      if ( status != 1 )
        return status;
      if ( opcode == 51 )
      {
        if ( !(rn = it_node(s, right_node)) )
          return -1;
        if ( (signed char)rn->opcode_0a == 10 )
        {
          if ( !(c = it_take(s, INV_DRIVER_TRKADD, rn->left_1c, 0, &status)) )
            return status;
          if ( c->b != left_node )
            return 0;
        }
      }
    }
  }
  if ( class_flags & 0x40 )
  {
    if ( (status = it_released(s, right_text)) != 1 )
      return status;
    if ( opcode == 51 && !assignment_return && (!request_value || !rule->opcode_aux_06) )
    {
      int right_opcode = it_opcode(s, right_node);
      if ( right_opcode == -1000 )
        return -1;
      if ( right_opcode == 10 || right_opcode == 8 )
      {
        unsigned int bit_field;
        if ( (status = it_called(s, INV_DRIVER_IS_BIT_FIELD, left_node, &bit_field)) != 1 )
          return status;
        if ( !(ln = it_node(s, left_node)) )
          return -1;
        if ( !bit_field && (signed char)ln->opcode_0a != 10 && ((signed char)ln->opcode_0a != 19 || !(ln->flags_08 & 1)) )
        {
          if ( (status = it_released(s, left_text)) != 1 || (status = it_called(s, INV_DRIVER_RELEASE_TREE, left_node, 0)) != 1
               || (status = it_replaced(s, node, right_node)) != 1 )
            return status;
          return *value = 1, 1;
        }
      }
    }
    if ( (status = it_called(s, INV_DRIVER_RELEASE_TREE, right_node, 0)) != 1 )
      return status;
  }
  if ( (status = it_released(s, left_text)) != 1 )
    return status;
  if ( opcode == 33 )
  {
    if ( s->stack_adjustment
         && ((status = it_called(s, INV_DRIVER_INVALIDATE_MASK, s->stack_adjustment, 0)) != 1 || (status = it_called(s, INV_DRIVER_INVALIDATE_FLAGGED, 8, 0)) != 1) )
      return status;
    if ( (status = it_called(s, INV_DRIVER_RELEASE_TREE, left_node, 0)) != 1 )
      return status;
    it_node(s, node)->opcode_0a = 14;
  }
  else if ( opcode == 64 || opcode == 65 )
  {
    InvNode *n;
    if ( (status = it_called(s, INV_DRIVER_RELEASE_TREE, left_node, 0)) != 1 )
      return status;
    n = it_node(s, node), n->opcode_0a = 5, n->left_1c = 0;
  }
  else if ( opcode == 34 || opcode == 66 || (request_value && rule->opcode_aux_06) )
  {
    InvNode *n;
    if ( (status = it_called(s, INV_DRIVER_RELEASE_TREE, left_node, 0)) != 1 )
      return status;
    if ( !rule->opcode_aux_06 )
      return -1;   /* (inst data: an internal error) */
    n = it_node(s, node), n->opcode_0a = 5, n->left_1c = rule->opcode_aux_06;
  }
  else if ( (status = it_called(s, INV_DRIVER_STRIP_OPERATORS, left_node, 0)) != 1 || (status = it_replaced(s, node, left_node)) != 1 )
    return status;
  return *value = 0, 1;
}

static short it_low(unsigned int score)
{
  return (short)(score & 0xffff);
}

static unsigned int it_with_low(unsigned int score, int low)
{
  return (score & 0xffff0000u) | ((unsigned int)low & 0xffff);
}

/* no best rule: the opcode 66 rewrite, the compound split, the bit fields, the direct operands
   materialized (inst again), the left register operand cloned into an assignment */
static int it_rewritten(ItState *s, InvRule *const *rule_list, unsigned int node, const InvRule *wanted_rule, int opcode, unsigned int left_node,
                        unsigned int right_node, unsigned int flags, unsigned int remaining, int *value)
{
  const InvDriverCall *c;
  const InvNode *rn, *ln;
  unsigned int class_flags = opcode_class_flags_it[opcode], request_value = flags & 1, aux = flags & 2, assignment_return = flags & 0x10, got;
  int status, materialized = 0, ignored;
  *value = 0;
  if ( opcode == 66 )
  {
    it_node(s, node)->opcode_0a = 83;
    return it_crunched(s, node, 0, request_value | 8, 0, 0, 0);
  }
  if ( (status = it_called(s, INV_DRIVER_SPLIT_COMPOUND, node, &got)) != 1 || got )
    return status;
  if ( !(c = it_take(s, INV_DRIVER_TEST_BIT_FIELD, node, 0, &status)) )
    return status;
  if ( c->b != request_value )
    return 0;
  if ( c->value )
    return 1;
  if ( (status = it_called(s, INV_DRIVER_ASSIGN_BIT_FIELD, node, &got)) != 1 || got )
    return status;
  if ( class_flags & 0x40 )
  {
    if ( !(rn = it_node(s, right_node)) )
      return -1;
    if ( aux )
    {
      unsigned int operand;
      if ( opcode_class_flags_it[(signed char)rn->opcode_0a] & 0x40 )
      {
        operand = rn->right_20;
        if ( it_opcode(s, operand) == -1000 )
          return -1;
        if ( (status = it_called(s, INV_DRIVER_DIRECT_OPERAND, (unsigned int)it_opcode(s, operand), &got)) != 1 )
          return status;
        if ( got )
        {
          if ( !(c = it_take(s, INV_DRIVER_MATERIALIZE, operand, 0, &status)) )
            return status;
          if ( c->b )
            return 0;
          materialized = 1;
        }
      }
      if ( !(rn = it_node(s, right_node)) )
        return -1;
      operand = rn->left_1c;
      if ( it_opcode(s, operand) == -1000 )
        return -1;
      if ( !materialized )
      {
        if ( (status = it_called(s, INV_DRIVER_DIRECT_OPERAND, (unsigned int)it_opcode(s, operand), &got)) != 1 )
          return status;
        if ( got )
        {
          if ( !(c = it_take(s, INV_DRIVER_MATERIALIZE, operand, 0, &status)) )
            return status;
          if ( c->b )
            return 0;
          materialized = 1;
        }
      }
    }
    else
    {
      if ( (status = it_called(s, INV_DRIVER_DIRECT_OPERAND, (unsigned int)(int)(signed char)rn->opcode_0a, &got)) != 1 )
        return status;
      if ( got )
      {
        if ( !(c = it_take(s, INV_DRIVER_MATERIALIZE, right_node, 0, &status)) )
          return status;
        if ( c->b )
          return 0;
        materialized = 1;
      }
    }
  }
  if ( !(ln = it_node(s, left_node)) )
    return -1;
  if ( !materialized )
  {
    int left_opcode = (signed char)ln->opcode_0a;
    if ( (status = it_called(s, INV_DRIVER_DIRECT_OPERAND, (unsigned int)left_opcode, &got)) != 1 )
      return status;
    if ( got )
    {
      if ( (class_flags & 0x84) && left_opcode == 10 && ln->left_1c != 0xffffffffu )
      {
        unsigned int clone, type, rewritten;
        InvNode *n;
        if ( !(c = it_take(s, INV_DRIVER_CLONE, left_node, 0, &status)) )
          return status;
        if ( c->b )
          return 0;
        clone = c->value;
        if ( it_opcode(s, left_node) == 10 )
        {
          if ( !(c = it_take(s, INV_DRIVER_MATERIALIZE, left_node, 0, &status)) )
            return status;
          if ( c->b )
            return 0;
        }
        if ( !(n = it_node(s, node)) )
          return -1;
        if ( !(c = it_take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
          return status;
        if ( c->b != node || c->c != ((const unsigned int *)n)[0] || c->d != ((const unsigned int *)n)[1] )
          return 0;
        type = c->a;
        if ( !(c = it_take(s, INV_DRIVER_MAKE_NODE, (unsigned int)opcode, 0, &status)) )
          return status;
        if ( c->b != left_node || c->c != right_node || c->d != type )
          return 0;
        rewritten = c->value;
        n = it_node(s, node), n->opcode_0a = 51, n->left_1c = clone, n->right_20 = rewritten;
        if ( (status = it_inst(s, rule_list, rewritten, 0, remaining & ~1u, &ignored)) != 1 )
          return status;
        return it_crunched(s, node, (unsigned int)wanted_rule, assignment_return, 0, 0, 0);
      }
      if ( !(c = it_take(s, INV_DRIVER_MATERIALIZE, left_node, 0, &status)) )
        return status;
      if ( c->b )
        return 0;
      materialized = 1;
    }
  }
  if ( !materialized )
    return -1;   /* (the coding error) */
  return it_inst(s, rule_list, node, wanted_rule, remaining, &ignored);
}

static int it_inst(ItState *s, InvRule *const *rule_list, unsigned int node, const InvRule *wanted_rule, unsigned int flags, int *value)
{
  const InvDriverCall *c;
  const InvNode *n, *ln, *rn;
  InvRule *const *cursor;
  const InvRule *best = 0;
  ItMatch best_left = {0, 0, 0, 0}, best_right = {0, 0, 0, 0}, best_aux = {0, 0, 0, 0};
  unsigned int aux = flags & 2, request_value = flags & 1, assignment_return = flags & 0x10, allow_normalization = flags & 0x100, remaining = flags & ~0x100u;
  unsigned int left_node, right_node, class_flags, bit, got, left_score = 0, right_score = 0, pending_left_node = 0, pending_left_rule = 0;
  unsigned int pending_right_node = 0, pending_right_rule = 0, left_words[2] = {0, 0}, right_words[2] = {0, 0};
  int opcode, wanted_register = -1, operand_match_flags, restricted, selector, status, best_count = 0, right_known = 0;
  *value = 0;
  if ( opt_37_it )
    return -1;   /* (the debug dump) */
  if ( !rule_list )
    return -1;   /* (inst 0: an internal error) */
  if ( !(n = it_node(s, node)) )
    return -1;
  opcode = (signed char)n->opcode_0a, class_flags = opcode_class_flags_it[opcode];
  left_node = n->left_1c, right_node = n->right_20;
  if ( wanted_rule )
  {
    int to_register = 0;
    if ( opcode == 51 )
    {
      if ( it_opcode(s, left_node) == -1000 )
        return -1;
      to_register = it_opcode(s, left_node) == 10;
    }
    if ( to_register || (register_type_class_masks_it[wanted_rule->opcode_aux_06] & opcode_register_classes_it[opcode]) )
      wanted_register = wanted_rule->opcode_aux_06;
  }
  operand_match_flags = opcode == 34 || opcode == 64 || opcode == 65 || opcode == 66 ? 0 : 32;
  restricted = (opcode == 64 || opcode == 65) && !(n->third_24 & 1);
  if ( (status = it_called(s, INV_DRIVER_TYPE_CLASS, node, &got)) != 1 )
    return status;
  if ( got >= 32 )
    return -1;
  bit = 1u << got, selector = 0;
  if ( got == 19 )
  {
    if ( (status = it_called(s, INV_DRIVER_QUERY_SELECTOR, node, &got)) != 1 )
      return status;
    selector = (int)got;
  }
  if ( opcode == 51 )
  {
    if ( !(ln = it_node(s, left_node)) )
      return -1;
    if ( (signed char)ln->opcode_0a == 10 && ln->left_1c == 0xffffffffu )
    {
      if ( !(rn = it_node(s, right_node)) )
        return -1;
      if ( (signed char)rn->opcode_0a == 10 )
      {
        if ( rn->left_1c >= 24 )
          return -1;
        if ( !(register_masks_it[rn->left_1c] & s->taken) )
          return (status = it_replaced(s, node, right_node)) != 1 ? status : (*value = 1, 1);
      }
    }
  }
  if ( opcode == 33 && s->stack_adjustment && !opt_55_it )
  {
    int matched;
    if ( !(n = it_node(s, node)) )
      return -1;
    if ( (status = it_called(s, INV_DRIVER_SIMPLE_OPERAND, n->left_1c, &got)) != 1 )
      return status;
    if ( got && (status = it_matched(s, (unsigned int)&pea_push_rule_list_it, node, 0, -1, 0, &matched)) != 1 )
      return status;
  }
  for ( cursor = rule_list; *cursor; ++cursor )
  {
    const InvRule *rule = *cursor;
    unsigned int left_text = 0, right_text = 0, left_mask, right_mask = 0;
    int matched, needed;
    if ( !(rule->type_class_mask_00 & bit) || (selector && !strchr(type_selector_sets_it[rule->type_selector_04], selector)) )
      continue;
    if ( restricted && rule->opcode_aux_06 == 1 )
      continue;
    if ( class_flags & 0x40 )
    {
      InvRule *const *probe;
      int right_opcode = it_opcode(s, right_node);
      if ( right_opcode == -1000 )
        return -1;
      for ( probe = (InvRule *const *)rule->right_rules_0c; *probe; ++probe )
        if ( (signed char)(*probe)->node_opcode_05 == right_opcode || (*probe)->node_opcode_05 == 40 || (*probe)->node_opcode_05 == 10 || (*probe)->node_opcode_05 == 14 )
          break;
      if ( !*probe )
        continue;
    }
    if ( (status = it_matched(s, (unsigned int)rule->left_rules_08, left_node, 0, wanted_register, (unsigned int)operand_match_flags, &matched)) != 1 )
      return status;
    if ( matched )
    {
      if ( (status = it_called(s, INV_DRIVER_SAVE_TEXT, s->operand_text, &left_text)) != 1 )
        return status;
      left_mask = s->operand_mask;
      if ( !(c = it_take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
        return status;
      if ( c->b != (unsigned int)operand_header_words_it || c->c != s->header[0] || c->d != s->header[1] )
        return 0;
      left_words[0] = c->c, left_words[1] = c->d;
      left_score = it_with_low(left_score, 1);
    }
    else
    {
      if ( !s->pending_node )
        continue;
      if ( s->pending_node == left_node && (class_flags & 0x84) )
      {
        const InvNode *p = it_node(s, s->pending_node);
        if ( !p )
          return -1;
        if ( p->opcode_0a == 14 )
          continue;
      }
      left_text = 0, left_mask = s->operand_mask, pending_left_node = s->pending_node, pending_left_rule = s->pending_rule, left_score = s->pending_score;
      if ( s->pending_node == left_node && operand_match_flags )
      {
        if ( !it_low(left_score) )
          left_score = it_with_low(left_score, -1);
        if ( pending_left_rule == (unsigned int)wanted_rule )
          left_score = it_with_low(left_score, it_low(left_score) + 1);
      }
    }
    right_mask = 0;
    if ( class_flags & 0x40 )
    {
      if ( (status = it_matched(s, (unsigned int)rule->right_rules_0c, right_node, left_mask, -1, aux | (unsigned int)operand_match_flags, &matched)) != 1 )
        return status;
      if ( matched )
      {
        if ( (status = it_called(s, INV_DRIVER_SAVE_TEXT, s->operand_text, &right_text)) != 1 )
          return status;
        right_mask = s->operand_mask;
        if ( !(c = it_take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
          return status;
        if ( c->b != (unsigned int)operand_header_words_it || c->c != s->header[0] || c->d != s->header[1] )
          return 0;
        right_words[0] = c->c, right_words[1] = c->d, right_known = 1;
        right_score = it_with_low(right_score, 1);
      }
      else
      {
        if ( !s->pending_node )
        {
          if ( left_text && (status = it_released(s, left_text)) != 1 )
            return status;
          continue;
        }
        right_text = 0, right_mask = s->operand_mask, pending_right_node = s->pending_node, pending_right_rule = s->pending_rule, right_score = s->pending_score;
      }
    }
    if ( !aux || !s->aux_node )
      s->aux_mask = 0;
    if ( !(c = it_take(s, INV_DRIVER_COUNT_REQUIRED, rule->temporary_selector_07, 0, &status)) )
      return status;
    if ( c->b != (right_mask | left_mask | s->aux_mask) )
      return 0;
    needed = (int)c->value;
    if ( needed == -1 || (needed && (remaining & 0x40)) )
    {
      if ( left_text && (status = it_released(s, left_text)) != 1 )
        return status;
      if ( (class_flags & 0x40) && right_text && (status = it_released(s, right_text)) != 1 )
        return status;
      continue;
    }
    if ( left_text && (!(class_flags & 0x40) || right_text) && (!needed || (remaining & 4)) && (rule->temporary_selector_07 != 255 || (remaining & 0x44)) )
      return it_emitted(s, rule, node, opcode, left_node, right_node, flags, right_mask | left_mask | s->aux_mask, left_text, right_text, left_words,
                        right_known && (class_flags & 0x40) ? right_words : 0, value);
    if ( left_text && (status = it_released(s, left_text)) != 1 )
      return status;
    if ( (class_flags & 0x40) && right_text && (status = it_released(s, right_text)) != 1 )
      return status;
    if ( !best || needed < best_count
         || (needed == best_count && (rule->temporary_selector_07 != 255 || (remaining & 4))
             && (it_low(best_left.score) < it_low(left_score)
                 || (it_low(best_left.score) == it_low(left_score) && (class_flags & 0x40)
                     && (it_low(best_right.score) < it_low(right_score)
                         || (it_low(best_right.score) == it_low(right_score) && aux && it_low(s->aux_score) > it_low(best_aux.score)))))) )
    {
      best = rule, best_count = needed;
      best_left.text = left_text, best_right.text = right_text, best_left.node = pending_left_node, best_right.node = pending_right_node;
      best_left.rule = pending_left_rule, best_right.rule = pending_right_rule, best_left.score = left_score, best_right.score = right_score;
      if ( aux )
        best_aux.text = s->aux_text, best_aux.node = s->aux_node, best_aux.rule = s->aux_rule, best_aux.score = s->aux_score;
    }
  }
  if ( remaining & 0x40 )
    return -1;   /* (the coding error) */
  if ( allow_normalization )
  {
    int fallback = !best || best->node_opcode_05 == 10;
    if ( !fallback && best->node_opcode_05 == 33 )
    {
      if ( (status = it_called(s, INV_DRIVER_TREE_HAS_19, node, &got)) != 1 )
        return status;
      fallback = !got;
    }
    if ( fallback )
    {
      int ignored;
      n = it_node(s, node);
      if ( opcode == 33 )
      {
        unsigned int operand = n->left_1c;
        int operand_opcode = it_opcode(s, operand);
        if ( operand_opcode == -1000 )
          return -1;
        if ( !(opcode_class_flags_it[operand_opcode] & 0x10) && operand_opcode != 19 )
        {
          if ( s->stack_adjustment )
          {
            if ( (status = it_called(s, INV_DRIVER_SIMPLE_OPERAND, operand, &got)) != 1 )
              return status;
            if ( got )
              return -1;   /* (select_push_operand_rule: a trap stub) */
          }
          if ( (status = it_crunched(s, operand, 0, 0, 33, 0, 0)) != 1 )
            return status;
          return it_inst(s, rule_list, node, wanted_rule, remaining, value);
        }
      }
      else if ( opcode == 51 )
      {
        unsigned int operand = n->right_20, slot = n->left_1c;
        int operand_opcode = it_opcode(s, operand);
        if ( operand_opcode == -1000 )
          return -1;
        if ( !(opcode_class_flags_it[operand_opcode] & 0x10) && operand_opcode != 19 )
        {
          if ( (status = it_crunched(s, operand, 0, 0, 51, 1, &slot)) != 1 )
            return status;
          if ( !(n = it_node(s, node)) )
            return -1;
          if ( (status = it_crunched(s, n->left_1c, 0, 16, 51, 0, 0)) != 1 )
            return status;
          (void)ignored;
          return it_inst(s, rule_list, node, wanted_rule, remaining, value);
        }
      }
      else
        return -1;   /* (inst - notcrunched: an internal error) */
    }
  }
  if ( !best )
    return it_rewritten(s, rule_list, node, wanted_rule, opcode, left_node, right_node, flags, remaining, value);
  {
    int replace_assignment = 0, left_register = 0, right_register = 0, aux_register = 0, replaced;
    unsigned int saved_destination = 0, saved_left = 0, saved_right = 0, saved_aux = 0, loaded = 0, aux_score = s->aux_score, store_node = 0;
    InvRule *single[2];
    short type_selector;
    if ( (class_flags & 0x84) && !best_left.text && best_left.node == left_node )
    {
      if ( (status = it_called(s, INV_DRIVER_TEMPORARY_REGISTER, left_node, &got)) != 1 )
        return status;
      if ( !got )
        best_left.score = (best_left.score & 0xffff) | 0x10000, replace_assignment = 1;
    }
    if ( !best_left.text && ((const InvRule *)best_left.rule)->node_opcode_05 == 14 && (class_flags & 0x84) )
    {
      if ( !(n = it_node(s, node)) )
        return -1;
      if ( !(c = it_take(s, INV_DRIVER_CLONE, n->left_1c, 0, &status)) )
        return status;
      if ( c->b )
        return 0;
      saved_destination = c->value;
    }
    aux_score = it_with_low(aux_score, 0), right_score = it_with_low(right_score, 0), left_score = it_with_low(left_score, 0);
    if ( !best_left.text )
      left_score = it_with_low(left_score, ((const InvRule *)best_left.rule)->node_opcode_05 == 14 ? ((const InvRule *)best_left.rule)->opcode_aux_06 + 1 : -1);
    if ( (class_flags & 0x40) && !best_right.text )
    {
      right_score = it_with_low(right_score, ((const InvRule *)best_right.rule)->node_opcode_05 == 14 ? ((const InvRule *)best_right.rule)->opcode_aux_06 + 1 : -1);
      if ( aux && best_aux.node )
        aux_score = it_with_low(aux_score, ((const InvRule *)best_aux.rule)->node_opcode_05 == 14 ? ((const InvRule *)best_aux.rule)->opcode_aux_06 + 1 : -1);
    }
    if ( it_low(left_score) && (best_left.score >> 16) )
    {
      if ( !(c = it_take(s, INV_DRIVER_CLONE, best_left.node, 0, &status)) )
        return status;
      if ( c->b )
        return 0;
      saved_left = c->value, left_register = ((const InvRule *)best_left.rule)->opcode_aux_06;
      if ( left_register >= 24 )
        return -1;
      loaded = register_masks_it[left_register];
      if ( replace_assignment && opcode == 51 )
      {
        InvNode *m;
        if ( (status = it_called(s, INV_DRIVER_RELEASE_TREE, best_left.node, 0)) != 1 )
          return status;
        if ( !(m = it_node(s, best_left.node)) )
          return -1;
        m->opcode_0a = 10, m->left_1c = 0xffffffffu;
      }
    }
    if ( it_low(right_score) && (best_right.score >> 16) )
    {
      if ( !(c = it_take(s, INV_DRIVER_CLONE, best_right.node, 0, &status)) )
        return status;
      if ( c->b )
        return 0;
      saved_right = c->value, right_register = ((const InvRule *)best_right.rule)->opcode_aux_06;
      if ( right_register >= 24 )
        return -1;
      loaded |= register_masks_it[right_register];
    }
    if ( it_low(aux_score) && (best_aux.score >> 16) )
    {
      if ( !(c = it_take(s, INV_DRIVER_CLONE, best_aux.node, 0, &status)) )
        return status;
      if ( c->b )
        return 0;
      saved_aux = c->value, aux_register = ((const InvRule *)best_aux.rule)->opcode_aux_06;
      if ( aux_register >= 24 )
        return -1;
      loaded |= register_masks_it[aux_register];
    }
    if ( it_low(left_score) > 0 && it_low(right_score) > 0 && it_low(left_score) < it_low(right_score) )
    {
      ItMatch t = best_left;
      short low = it_low(left_score);
      left_score = it_with_low(left_score, it_low(right_score)), right_score = it_with_low(right_score, low);
      best_left = best_right, best_right = t;
    }
    if ( it_low(left_score) > 0 && it_low(aux_score) > 0 && it_low(aux_score) > it_low(left_score) )
    {
      ItMatch t = best_left;
      short low = it_low(left_score);
      left_score = it_with_low(left_score, it_low(aux_score)), aux_score = it_with_low(aux_score, low);
      best_left = best_aux, best_aux = t;
    }
    if ( it_low(right_score) > 0 && it_low(aux_score) > 0 && it_low(aux_score) > it_low(right_score) )
    {
      ItMatch t = best_right;
      short low = it_low(right_score);
      right_score = it_with_low(right_score, it_low(aux_score)), aux_score = it_with_low(aux_score, low);
      best_right = best_aux, best_aux = t;
    }
    if ( (opcode == 64 || opcode == 65) && (right_score & 0x8000) && (left_score & 0x8000) )
    {
      ItMatch t = best_left;
      short low = it_low(left_score);
      left_score = it_with_low(left_score, it_low(right_score)), right_score = it_with_low(right_score, low);
      best_left = best_right, best_right = t;
    }
    type_selector = it_low(aux_score);
    if ( it_low(aux_score) && (status = it_loaded(s, &best_aux)) != 1 )
      return status;
    if ( it_low(right_score) && (status = it_loaded(s, &best_right)) != 1 )
      return status;
    if ( it_low(left_score) && (status = it_loaded(s, &best_left)) != 1 )
      return status;
    if ( type_selector && ((const InvRule *)best_aux.rule)->node_opcode_05 == 10 && (status = it_loaded(s, &best_aux)) != 1 )
      return status;
    if ( it_low(right_score) && ((const InvRule *)best_right.rule)->node_opcode_05 == 10 && (status = it_loaded(s, &best_right)) != 1 )
      return status;
    if ( it_low(left_score) && ((const InvRule *)best_left.rule)->node_opcode_05 == 10 && (status = it_loaded(s, &best_left)) != 1 )
      return status;
    s->taken |= loaded;
    single[0] = (InvRule *)best, single[1] = 0;
    if ( loaded )
      remaining &= ~1u;
    if ( (status = it_inst(s, single, node, wanted_rule, remaining | 4, &replaced)) != 1 )
      return status;
    if ( !replaced && saved_destination && opcode != 33 && it_opcode(s, node) != 5 && (status = it_replaced(s, node, saved_destination)) != 1 )
      return status;
    s->taken &= ~loaded;
    if ( (status = it_called(s, INV_DRIVER_INVALIDATE_DEPENDENCY, loaded, 0)) != 1 )
      return status;
    if ( replace_assignment )
    {
      if ( !(c = it_take(s, INV_DRIVER_MAKE_REGISTER_STORE, saved_left, 0, &status)) )
        return status;
      if ( c->b != (unsigned int)left_register )
        return 0;
      store_node = c->value;
      if ( !(c = it_take(s, INV_DRIVER_COPY48, node, 0, &status)) )
        return status;
      if ( c->b != store_node || !it_node(s, store_node) )
        return c->b != store_node ? 0 : -1;
      *it_node(s, node) = *it_node(s, store_node), store_node = 0;
    }
    else if ( saved_left )
    {
      unsigned int found;
      if ( !(c = it_take(s, INV_DRIVER_FIND_REGISTER, node, 0, &status)) )
        return status;
      if ( c->b != (unsigned int)left_register )
        return 0;
      if ( !(found = c->value) )
        return -1;   /* (prepend_register_store: a trap stub) */
      if ( !(c = it_take(s, INV_DRIVER_MAKE_REGISTER_STORE, saved_left, 0, &status)) )
        return status;
      if ( c->b != (unsigned int)left_register )
        return 0;
      store_node = c->value;
      if ( !(c = it_take(s, INV_DRIVER_COPY48, found, 0, &status)) )
        return status;
      if ( c->b != store_node || !it_node(s, store_node) )
        return c->b != store_node ? 0 : -1;
      *it_node(s, found) = *it_node(s, store_node), store_node = found;
    }
    if ( saved_right || saved_aux )
      return -1;   /* (prepend_register_store: a trap stub) */
    if ( loaded )
    {
      if ( store_node && (status = it_crunched(s, store_node, 0, 0, 0, 0, 0)) != 1 )
        return status;
      if ( (status = it_crunched(s, node, (unsigned int)wanted_rule, assignment_return, 0, 0, 0)) != 1 )
        return status;
    }
    (void)right_register, (void)aux_register;
    *value = replaced;
    return 1;
  }
}

int inv_inst_member(const void *rule_list, const void *node, const void *wanted_rule, unsigned int flags, int value, const InvInstState *before,
                    const InvInstState *after, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls, int count, void *work,
                    unsigned int work_size)
{
  ItState s;
  int status, got = 0;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(ItNode)), s.calls = calls, s.count = count;
  s.taken = before->registers_taken, s.stack_adjustment = before->stack_adjustment;
  status = !it_applied(&s) ? -1 : it_inst(&s, (InvRule *const *)rule_list, (unsigned int)node, (const InvRule *)wanted_rule, flags, &got);
  if ( status == 1 )
    status = s.k == count && got == value && s.taken == after->registers_taken && after->stack_adjustment == before->stack_adjustment
             && memcmp(node, it_node(&s, (unsigned int)node), sizeof(InvNode)) == 0;
  tdestroy(s.root, it_kept);
  return status;
}

/* A compiler node as a tree (the description inv_inst_tree_build builds back): opcodes, kinds, leaf values;
   0 with a reason if a node is outside the model.  Kinds: a basic type's kind byte, a pointer to one
   (INV_POINTER), another derived or tagged type by a representative of its backend_type_class (a pointer to a
   basic type or a basic type), else the type itself registered (inv_inst_type_kind); with
   inv_inst_tree_of_node_exact_types every derived or tagged type registered.  (test_real_codexp's converter,
   shared: the core reads the reuse list's values with it.) */
char *getenv(const char *name);
int inv_inst_tree_of_node_keep_flag4;   /* set: a node's flag 4 (address arithmetic: the converter marked it) is kept */
static void tree_of_node_flag(InvNode *n, InvTree *t, int index)
{
  if ( inv_inst_tree_of_node_keep_flag4 && index >= 0 )
  {
    t->node[index].flags |= n->flags_08 & (getenv("INV_ALL_FLAGS") ? 0xffff : 0x134);   /* 4: the address conversion; 0x100: a cast; 0x10/0x20: scrub's auto-increment */
    if ( n->flags_08 & 4 )
      t->node[index].converted = (int)n->unknown_2c;
  }
}
int inv_inst_tree_of_node_exact_types;   /* set: every derived or tagged type as the compiler's own */
int inv_inst_tree_of_node_virtual;   /* set: a virtual register (-1) converts (the trace) */
int inv_inst_tree_of_node_represented, inv_inst_tree_of_node_derived_class[32];   /* (statistics: derived types by a representative, or not) */

int inv_inst_tree_of_node(InvNode *n, InvTree *t, int *index, int *reason)
{
  int op = (signed char)n->opcode_0a, l = -1, r = -1;
  int kind = n->type.kind_qualifiers;
  if ( inv_inst_tree_of_node_exact_types && (n->type.derivation_count || n->type.derivation_index || n->type.derivation_table)
       && !(n->type.derivation_count == 1 && n->type.derivation_index == -4 && !n->type.derivation_table) )
  {
    if ( (kind = inv_inst_type_kind(&n->type)) < 0 )
      return *reason = 120, 0;
  }
  else if ( n->type.derivation_count == 1 && n->type.derivation_index == -4 )
    kind |= INV_POINTER;     /* pointer to a basic type */
  else if ( n->type.derivation_count || n->type.derivation_index )
  {
    /* another derived type (table-described pointer, array, pointer to pointer, a
       structure by its tag index): a representative of its type class, a pointer to
       a basic type or a basic type, if one exists */
    static const int representatives[] = {INV_POINTER | 4, INV_POINTER | 2, INV_POINTER | 3, INV_POINTER | 5,
                                          INV_POINTER | 6, INV_POINTER | 7, INV_POINTER | 0x24, INV_POINTER | 0x22,
                                          INV_POINTER | 0x23, INV_POINTER | 10, 7, 6, 5, 4, 3, 2, 0x25, 0x24, 0x23, 0x22};
    int c = backend_type_class(&n->type), k, count = sizeof(representatives) / sizeof(representatives[0]);
    int qualifiers = n->type.derivation_count ? 0 : kind & 0xc0;   /* a tagged type's own */
    if ( !n->type.derivation_count && inv_inst_kind_class(kind) == c )
      ;                      /* a tagged type of its kind byte's class (enum): the byte */
    else
    {
      for ( k = 0; k < count && inv_inst_kind_class(representatives[k] | qualifiers) != c; ++k )
        ;
      if ( k < count )
      {
        kind = representatives[k] | qualifiers;
        ++inv_inst_tree_of_node_represented;
      }
      else
      {
        /* no representative: the compiler's type itself (registered) */
        if ( c >= 0 && c < 32 )
          ++inv_inst_tree_of_node_derived_class[c];
        if ( (kind = inv_inst_type_kind(&n->type)) < 0 )
          return *reason = 120, 0;
      }
    }
  }
  if ( op == OP_VARIABLE )
  {
    /* a variable reference (the front end's; allocation makes it a register or a slot):
       its symbol entry */
    *index = inv_inst_tree_add(t, OP_VARIABLE, kind, (int)n->left_1c, -1, -1);
    tree_of_node_flag(n, t, *index);
    return *index >= 0;
  }
  if ( op == OP_REG )
  {
    if ( n->left_1c > 23 && inv_inst_tree_of_node_virtual && n->left_1c == 0xffffffffu )
    {
      *index = inv_inst_tree_add(t, OP_REG, kind, -1, -1, -1);
    tree_of_node_flag(n, t, *index);   /* a virtual register (trace only) */
      return *index >= 0;
    }
    if ( n->left_1c > 23 )
      return *reason = 121, 0;
    *index = inv_inst_tree_add(t, OP_REG, kind, (int)n->left_1c, -1, -1);
    tree_of_node_flag(n, t, *index);
    return *index >= 0;
  }
  if ( op == OP_CONST )
  {
    *index = inv_inst_tree_add(t, OP_CONST, kind, (int)n->left_1c, -1, -1);
    tree_of_node_flag(n, t, *index);
    if ( *index >= 0 )
    {
      t->node[*index].flags |= n->flags_08 & 8;   /* a frame offset */
      if ( (kind & 0xff & ~0xe0) == 6 || (kind & 0xff & ~0xe0) == 7 || (kind & 0xff & ~0xe0) == 8 )
        t->node[*index].value2 = (int)n->right_20;   /* a floating constant's second word */
    }
    return *index >= 0;
  }
  if ( op == OP_SYMBOL )
  {
    /* a symbol: its entry and offset */
    *index = inv_inst_tree_add(t, OP_SYMBOL, kind, (int)n->left_1c, -1, -1);
    tree_of_node_flag(n, t, *index);
    if ( *index >= 0 )
    {
      t->node[*index].value2 = (int)n->right_20;
    }
    return *index >= 0;
  }
  if ( op == OP_CALL )
  {
    /* a call: the function, the argument bytes it pops (the arguments are pushed by
       statements of their own) */
    if ( !n->left_1c || (n->right_20 && n->right_20 != n->left_1c) || !inv_inst_tree_of_node((InvNode *)n->left_1c, t, &l, reason) )
      return *reason ? 0 : (*reason = 31, 0);
    *index = inv_inst_tree_add(t, OP_CALL, kind, (int)n->third_24, l, -1);
    tree_of_node_flag(n, t, *index);
    if ( *index >= 0 )
      t->node[*index].value2 = inv_inst_tree_of_node_exact_types && n->right_20 ? 1 : 0;   /* +0x20 (the function again: a call split_calls split): no
                                                                       effect on the code; the front trees mark it */
    return *index >= 0;
  }
  if ( op == OP_ARGUMENT_SEQUENCE )
  {
    /* a sequence: the left (an argument push) before the right (a call); +0x24 bytes */
    if ( !n->left_1c || !n->right_20 || !inv_inst_tree_of_node((InvNode *)n->left_1c, t, &l, reason)
         || !inv_inst_tree_of_node((InvNode *)n->right_20, t, &r, reason) )
      return 0;
    *index = inv_inst_tree_add(t, OP_ARGUMENT_SEQUENCE, kind, (int)n->third_24, l, r);
    tree_of_node_flag(n, t, *index);
    return *index >= 0;
  }
  if ( op == OP_NEG || op == OP_COMPL || op == OP_INDIRECT || op == OP_ADDRESS || op == OP_CONVERT || op == OP_NEG_IN_PLACE || op == OP_COMPL_IN_PLACE || op == OP_PUSH || op == OP_TEST )
  {
    if ( !n->left_1c || !inv_inst_tree_of_node((InvNode *)n->left_1c, t, &l, reason) )
      return 0;
  }
  else if ( (op >= OP_ASSIGN && op <= OP_MOD_ASSIGN) || (op >= OP_RSHIFT_ASSIGN && op <= OP_MUL_WORDS) || (op >= OP_MOD && op <= OP_OR) )
  {
    if ( !n->left_1c || !n->right_20 || !inv_inst_tree_of_node((InvNode *)n->left_1c, t, &l, reason)
         || !inv_inst_tree_of_node((InvNode *)n->right_20, t, &r, reason) )
      return 0;
  }
  else if ( inv_inst_tree_of_node_exact_types && ((op >= OP_EQ && op <= OP_GE) || op == 49 || op == 50) )
  {
    /* the front end's comparisons and commas (front-end round trips only: inv_codexp
       does not model them) */
    if ( !n->left_1c || !n->right_20 || !inv_inst_tree_of_node((InvNode *)n->left_1c, t, &l, reason)
         || !inv_inst_tree_of_node((InvNode *)n->right_20, t, &r, reason) )
      return 0;
  }
  else if ( inv_inst_tree_of_node_exact_types && op == OP_LNOT )
  {
    /* make_logical_not's node: +0x24 is 1 for !x, 0 for !!x (a second ! flips it) */
    if ( !n->left_1c || !inv_inst_tree_of_node((InvNode *)n->left_1c, t, &l, reason) )
      return 0;
    *index = inv_inst_tree_add(t, op, kind, (int)n->third_24, l, -1);
    tree_of_node_flag(n, t, *index);
    return *index >= 0;
  }
  else
    return *reason = op < 0 || op > 117 ? 119 : op, 0;
  *index = inv_inst_tree_add(t, op, kind, 0, l, r);
    tree_of_node_flag(n, t, *index);
  return *index >= 0;
}

/* ---------------------------------------------------------------------------------------------------------------
   The generating inverse of inst (phase 12.2 task 7): the lines one inst call wrote (rputs 0046f698's text: braces
   dropped) -> the node trees it was called on (inv_inst_generate), its rule list given (the caller's records), the
   code's branches in order:
     the rules in order: a rule takes a node whose class its mask holds (a class-19 node's selector: open); a binary
       node (class flag 0x40) only when its right list has a rule of the right operand's opcode, 40, 10 or 14;
     both operands matched (backend_match_operand_rule_list, link 2: the expansion's $l / $r segments) and no
       temporaries needed (backend_count_required_temporaries, selector 0) and the selector not 255: the rule's
       expansion (link 1, ccm_expand_rule 0046ddc0) printed at once: around it the preserved registers' save and
       restore (save_registers 0041f21d / restore_registers 0041f7ad, the value's mask: inv_save_registers,
       inv_restore_registers) when the value is not 0; the first such rule is the one (an earlier rule taking the
       node's classes with both operands is not this one: their classes dropped);
     else the best rule after loads (load 0044d0f0 of the pending operands, then inst on the rule alone with flag 4):
       the expansion printed last, the loads' lines before it (inv_inst_generate_loads: the link of load);
     no rule: the normalization (crunch 00421eaf), the compound and bit-field splits, the materialized operands: lines
       of other links before a retry (outside this link: counted).
   The expansion's line count is its template's: one more per newline, a $C / $I part to its $Z either way, a $J
   stack text one more or none (the segments without newlines).  Time O(rules x parses x the operands' sets); memory
   the sets (malloc). */
static int template_line_counts(const char *t, int *counts, int max)
{
  int base = 1, optional[8], n_optional = 0, k, n = 0, sum;
  unsigned int choice;
  const char *p;
  for ( p = t; *p; ++p )
  {
    if ( *p == '\n' )
      ++base;
    else if ( *p == '$' && (p[1] == 'C' || p[1] == 'I') && n_optional < 8 )
    {
      /* a part the state may skip to its $Z: its newlines optional */
      const char *z = strstr(p + 2, "$Z");
      int inner = 0;
      const char *q;
      for ( q = p + 2; *q && q != z; ++q )
        inner += *q == '\n';
      optional[n_optional++] = inner, base += inner;
      if ( z )
        p = z + 1;
      else
        break;
    }
    else if ( *p == '$' && p[1] == 'J' && n_optional < 8 )
      optional[n_optional++] = -1;   /* (the stack text: one line more, or none) */
    if ( *p == '$' && p[1] )
      ++p;
  }
  for ( choice = 0; choice < 1u << n_optional; ++choice )
  {
    for ( sum = base, k = 0; k < n_optional; ++k )
      if ( optional[k] < 0 )
        sum += (choice >> k) & 1;
      else if ( (choice >> k) & 1 )
        sum -= optional[k];
    for ( k = 0; k < n && counts[k] != sum; ++k )
      ;
    if ( k == n && n < max )
      counts[n++] = sum;
  }
  return n;
}

/* the lines joined into one text (each but the last with its newline) */
static int join_lines(char (*lines)[INV_LINE], int from, int to, char *text, int size)
{
  int n = 0, k, l;
  for ( k = from; k < to; ++k )
  {
    l = (int)strcspn(lines[k], "\n");
    if ( n + l + 2 >= size )
      return -1;
    memcpy(text + n, lines[k], (unsigned int)l), n += l;
    if ( k + 1 < to )
      text[n++] = '\n';
  }
  text[n] = 0;
  return n;
}

int inv_inst_generate_direct_misses, inv_inst_generate_loaded;   /* (calls whose lines need the loads' link; counted) */

/* the register leaves a load assigned without code: a register leaf k outside the blocked registers (registers_taken:
   the variables') may have been REG -1, a temporary with no register yet, that the matcher's pending register rule
   gave k and load 0044d0f0 assigned (tmpreg, node->left = k, no lines); its variants (value -1, value2 k), at most
   2^3 per tree; 1 when one has such a leaf */
static int replaced_at_place(const InvGenTree *t, int leaf, const InvGenTree *u, const InvGenTree *x, InvGenTree *out);
int inv_gen_reuse;
/* and a register leaf k whose value the reuse list holds (inv_gen_reuse: inv_codexp_cached) may be that value: load's
   reuse_register_value (00485255) and crunch's find_reused_register (00484db6) replace a node by the register holding
   it, no code.  Each such leaf as it is, REG -1, or the value: up to 3 leaves, 3^3 variants */
/* the side of node k: 0 in the root's right operand (loaded and matched with the left's registers excluded), 1 the
   left's */
static int side_of(const InvGenTree *t, int k)
{
  const InvGenNode *root = &t->node[t->root];
  int i = k;
  while ( i >= 0 && i != root->left && i != root->right && i != t->root )
  {
    int p;
    for ( p = 0; p < t->count && t->node[p].left != i && t->node[p].right != i; ++p )
      ;
    i = p < t->count ? p : -1;
  }
  return i == root->right ? 0 : 1;
}
/* the registers a subtree's printed leaves name (the matcher's published operand mask) */
static unsigned int named_registers(const InvGenTree *t, int i)
{
  if ( i < 0 )
    return 0;
  return (t->node[i].opcode == 10 && t->node[i].value >= 0 && t->node[i].value < 24 ? register_masks_it[t->node[i].value] : 0) | named_registers(t, t->node[i].left)
         | named_registers(t, t->node[i].right);
}
/* a tree's unassigned temporaries given each register they may have.  O(3^temporaries x nodes), the temporaries at most
   a few (a template's) */
static int unassigned_variants(const InvGenTree *t, const InvGenState *state, InvGenTree *out, int max)
{
  unsigned int blocked = state->blocked | frame_registers();
  int leaves[3], n = 0, k, v, made = 0, ways = 1;
  for ( k = 0; k < t->count && n < 3; ++k )
    if ( t->node[k].opcode == 10 && t->node[k].value >= 0 && t->node[k].value < 16 && !(blocked & 1u << t->node[k].value) )
      leaves[n++] = k, ways *= 3;
    else if ( t->node[k].opcode == 10 && t->node[k].value >= 0 && t->node[k].value < 16 )
      ++inv_gen_ab_cuts[3];
  for ( v = 1; v < ways && made < max; ++v )
  {
    InvGenTree u, w;
    int code = v, ok = 1;
    inv_gen_copy(&u, t);
    for ( k = 0; k < n && ok; ++k, code /= 3 )
      if ( code % 3 == 1 )
      {
        /* REG -1: the matcher's pending choice gave it this register (its list's register rules, the state before:
           inv_backend_match_operand_rule_list_pending_register), per class */
        InvGenNode *leaf = &u.node[leaves[k]];
        if ( state->known && leaf->list )
        {
          InvGenState st = *state;
          unsigned int excluded = 0, kept = 0;
          int c;
          if ( side_of(t, leaves[k]) == 0 )
            excluded = named_registers(t, t->node[t->root].left) & ~state->blocked, st.wanted = -1;
          else if ( !inv_rules_off("inst_pending_left_after_right") )
            excluded = named_registers(t, t->node[t->root].right) & ~state->blocked, st.wanted = -1;   /* (the left
                    operand loaded after the right one, which holds its register: right_after_left below) */
          for ( c = 0; c < 32; ++c )
            if ( (leaf->classes & 1u << c) && inv_backend_match_operand_rule_list_pending_register(leaf->list, c, excluded, &st) == leaf->value )
              kept |= 1u << c;
          if ( !(leaf->classes = kept) )
          {
            ok = 0;
            break;
          }
        }
        leaf->value2 = leaf->value, leaf->value = -1;
      }
      else if ( code % 3 == 2 )
      {
        /* the reused value in the leaf's place (a read: not an assignment's destination, class flag 0x84) */
        int r = t->node[leaves[k]].value;
        InvGenTree x;
        if ( !inv_gen_reuse || !inv_codexp_cached_set[r]
             || (leaves[k] == t->node[t->root].left && t->node[t->root].opcode >= 0 && (opcode_class_flags_it[t->node[t->root].opcode & 0x7f] & 0x84)) )
        {
          ok = 0;
          break;
        }
        if ( inv_gen_reused_value(r, t->node[leaves[k]].classes, &x) < 0 )
        {
          ok = 0;
          break;
        }
        /* only when the leaf's list does not match the value as it is (else the matcher prints the value, no load) */
        if ( t->node[leaves[k]].list
             && !(x.node[x.root].classes &= ~inv_backend_match_operand_rule_list_accepts(t->node[leaves[k]].list, &x, x.root)) )
        {
          ok = 0;
          break;
        }
        w.count = 0, w.after = -1;
        if ( (w.root = replaced_at_place(t, leaves[k], &u, &x, &w)) < 0 )
          ok = 0;
        else
          inv_gen_keep_after(&w, &u), u = w;
      }
    if ( ok )
      out[made++] = u;
  }
  return made;
}

/* t with its node `leaf` replaced by subtree `root` of x (into out) */
static int replaced(const InvGenTree *t, int i, int leaf, const InvGenTree *x, InvGenTree *out)
{
  InvGenNode n;
  if ( i == leaf )
    return inv_gen_graft(out, x, x->root);
  n = t->node[i];
  if ( n.left >= 0 && (n.left = replaced(t, t->node[i].left, leaf, x, out)) < 0 )
    return -1;
  if ( n.right >= 0 && (n.right = replaced(t, t->node[i].right, leaf, x, out)) < 0 )
    return -1;
  return inv_gen_add(out, &n);
}
/* an operand the template does not print: what its list takes (link 2: a one-value constant rule's constant, else
   open), or a pending shape of its list */
static int unprinted_operand(const void *list, InvGenTree *out, int max)
{
  int n = inv_backend_match_operand_rule_list_unprinted(list, out, max);
  return n + inv_backend_match_operand_rule_list_pending(list, out + n, max - n);
}
/* the right operand under the auxiliary flag (flags 2): what its list takes as it is (inv_backend_match_operand_rule_list_
   unprinted), or the matcher's top-level shapes under that flag (no register or empty rule pending there; an inner
   binary rule's two operands pending, the right one the auxiliary) */
static int unprinted_auxiliary(const void *list, InvGenTree *out, int max)
{
  int n = inv_backend_match_operand_rule_list_unprinted(list, out, max);
  return n + inv_backend_match_operand_rule_list_pending_auxiliary(list, out + n, max - n);
}
/* the pending nodes with no load lines: a register one already in its register (REG k: load prints nothing for it);
   a pushed one needs its lines (0: none) */
static int resolve_pending(InvGenTree *t)
{
  int k;
  for ( k = 0; k < t->count; ++k )
    if ( t->node[k].opcode == -2 )
    {
      if ( t->node[k].value == 14 )
        return 0;
      t->node[k].opcode = 10;
    }
  return 1;
}

/* the path from t's root to node `leaf` (0 left, 1 right per step): its length */
static int path_to(const InvGenTree *t, int i, int leaf, int *path, int depth)
{
  int d;
  if ( i < 0 || depth > 30 )
    return -1;
  if ( i == leaf )
    return depth;
  if ( (d = path_to(t, t->node[i].left, leaf, path, depth + 1)) >= 0 )
    return path[depth] = 0, d;
  if ( (d = path_to(t, t->node[i].right, leaf, path, depth + 1)) >= 0 )
    return path[depth] = 1, d;
  return -1;
}
/* u with its node at the place of t's `leaf` replaced by x (into out) */
static int replaced_at_place(const InvGenTree *t, int leaf, const InvGenTree *u, const InvGenTree *x, InvGenTree *out)
{
  int path[32], d = path_to(t, t->root, leaf, path, 0), i = u->root, k;
  for ( k = 0; k < d && i >= 0; ++k )
    i = path[k] ? u->node[i].right : u->node[i].left;
  return i < 0 || d < 0 ? -1 : replaced(u, u->root, i, x, out);
}
/* the loads before the expansion (inst loads its best rule's pending operands: aux, right, left, then prints the rule
   alone): each operand at most one pending node (the matcher's best candidate), loaded by load (link 4) into its
   register, or pushed (an empty rule, 14: load makes it a push, inst of rules_by_opcode[33]): a register leaf k
   outside the blocked registers (its node loaded into k), or an open operand (the template does not print it: into a
   register its list takes, or pushed when its list has an empty rule).  One loaded node: every line its; two (the
   right operand's first: inst's order): the boundary the stream does not keep (the loads print one after another),
   at each line (both checked by their links, no forward run).  The loaded node in the leaf's place. */
typedef struct { int leaf, side; } LoadSlot;
/* (one slot's load: its node's preimages, under a known state those whose classes the matcher's pending choice gives
   this register, the other operand's registers busy by inst's order.  O(the load's preimages x 32 classes)) */
static int load_slot(const InvGenTree *t, LoadSlot slot, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *xs, int max)
{
  unsigned int blocked = state->blocked;
  const InvGenNode *n = &t->node[slot.leaf];
  int m = 0, total, r;
  if ( n->opcode == -2 && n->rule )
  {
    /* a pending node: the matcher (0045e840) chose its rule only for a node of a class the rule's mask holds */
    unsigned int mask = ((const InvRule *)n->rule)->type_class_mask_00;
    int got, k, kept = 0;
    if ( n->value != 14 )
    {
      int saved_opcode = inv_gen_part_parent_opcode;
      unsigned int saved_classes = inv_gen_part_parent_classes;
      inv_gen_part_parent_opcode = -2, inv_gen_part_parent_classes = mask;   /* (the load's operand: the pending rule's classes) */
      got = inv_load_generate(n->value, lines, count, state, xs, max, &total);
      inv_gen_part_parent_opcode = saved_opcode, inv_gen_part_parent_classes = saved_classes;
    }
    else
    {
      InvGenTree *pushes = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
      int np;
      got = 0;
      if ( pushes )
      {
        np = inv_inst_generate(rules_by_opcode[33], lines, count, state, pushes, INV_GEN_TREES, &total);
        for ( k = 0; k < np && got < max; ++k )
          if ( pushes[k].node[pushes[k].root].opcode == 33 && pushes[k].node[pushes[k].root].left >= 0 )
          {
            xs[got].count = 0, xs[got].after = -1, xs[got].root = inv_gen_graft(&xs[got], &pushes[k], pushes[k].node[pushes[k].root].left);
            if ( xs[got].root >= 0 && ++got < max && inv_crunch_tracked_variant(&xs[got - 1], lines, &xs[got]) )
              ++got;   /* (its index the register an earlier load of the expression left: crunch_tracked_in_lines) */
          }
        free(pushes);
      }
    }
    if ( n->value != 14 && !inv_rules_off("inst_pending_load_classes") )
      mask &= n->classes;   /* (the loaded node of the classes the operand list took for it, as crunch_helper_operand_class
                    narrows a helper's operand: __sltod's register a long's, its conversion `(long) (t * 3600.0)` no
                    char's; the recorded example's round trip, now that a register view's helper path gives the
                    conversion itself, crunch_helper_register_view) */
    for ( k = 0; k < got; ++k )
      if ( (xs[k].node[xs[k].root].classes &= mask) )
        xs[kept++] = xs[k];
    return kept;
  }
  if ( n->opcode == 10 || (n->opcode == -2 && n->value != 14) )
  {
    /* the loaded node's classes: those for which the matcher's pending choice is this register (the state before) */
    int saved_opcode = inv_gen_part_parent_opcode, got, k, kept = 0;
    unsigned int saved_classes = inv_gen_part_parent_classes;
    inv_gen_part_parent_opcode = -2, inv_gen_part_parent_classes = n->classes;   /* (the load's operand: the leaf's classes) */
    got = inv_load_generate(n->value, lines, count, state, xs, max, &total);
    inv_gen_part_parent_opcode = saved_opcode, inv_gen_part_parent_classes = saved_classes;
    const void *list = n->opcode == 10 ? n->list : 0;
    if ( !state->known || !list )
      return got;
    for ( k = 0; k < got; ++k )
    {
      InvGenState st = *state;
      unsigned int excluded = 0, classes = 0;
      int c;
      if ( slot.side == 0 )
        excluded = named_registers(t, t->node[t->root].left) & ~state->blocked, st.wanted = -1;
      else if ( !inv_rules_off("inst_pending_left_after_right") )
        excluded = named_registers(t, t->node[t->root].right) & ~state->blocked, st.wanted = -1;   /* (the left operand's
                    pending load comes after the right operand's, inst's order: auxiliary, right, left; the right one's
                    register busy then, `HG.w == drift.b[6]`: the byte's conversion crunched into D0 first, the word
                    loaded into D1 (rbusy 0x3), CMP.W D0,D1; traced: the original compiler trace
                    analysis/phase12/traces/left-after-right-v1.txt, the recorded example) */
      if ( !inv_rules_off("inst_pending_taken_bound") )
        st.blocked |= (unsigned int)registers_taken & 0xffffu & ~(1u << n->value);   /* (the statement's registers_taken
                    between the live registers the code shows and the function's: genblk 004479d4's get_ian_asn 00406540
                    reads bindings extend_lives 00451c6a lengthened, no SDS debug records row; the matcher 0045e840 skips each
                    blocked register rule, so the most blocked state but this register is the one that can choose it:
                    `MOVEQ #-2,D0 / ADD.L D7,D1 / ADD.L 0(A5,D1.L*4),D0`, D1 busy with the reused 1 and D2 a variable's,
                    the recorded example) */
      for ( c = 0; c < 32; ++c )
        if ( (xs[k].node[xs[k].root].classes & 1u << c) && inv_backend_match_operand_rule_list_pending_register(list, c, excluded, &st) == n->value )
          classes |= 1u << c;
      if ( (xs[k].node[xs[k].root].classes = classes) )
        xs[kept++] = xs[k];
    }
    return kept;
  }
  if ( n->opcode == -1 || n->opcode == -2 )
  {
    InvValueSet registers;
    const InvRule *const *list = n->opcode == -1 ? n->rule : 0;
    int push = n->opcode == -2;
    registers.count = 0, registers.except = 0;
    if ( list )
      inv_ccm_rule_list_accepts_register((unsigned char **)list, n->classes, 0, 1, &registers);
    for ( r = 0; r < registers.count && m < max; ++r )
      if ( !(blocked & 1u << registers.value[r]) )
        m += inv_load_generate(registers.value[r], lines, count, state, xs + m, max - m, &total);
    for ( r = 0; list && list[r]; ++r )
      push |= list[r]->node_opcode_05 == 14;
    if ( push && m < max )
    {
      /* pushed: PUSH(node) through the push rules; the node its operand */
      InvGenTree *pushes = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
      int k, np;
      if ( pushes )
      {
        np = inv_inst_generate(rules_by_opcode[33], lines, count, state, pushes, INV_GEN_TREES, &total);
        for ( k = 0; k < np && m < max; ++k )
          if ( pushes[k].node[pushes[k].root].opcode == 33 && pushes[k].node[pushes[k].root].left >= 0 )
            xs[m].count = 0, xs[m].after = -1, xs[m].root = inv_gen_graft(&xs[m], &pushes[k], pushes[k].node[pushes[k].root].left), m += xs[m].root >= 0;
        free(pushes);
      }
    }
  }
  return m;
}
/* a preimage and its register leaves' other states (unassigned_variants) into the set */
static void put_with_variants(InvGenSet *set, const InvGenTree *t, const InvGenState *state)
{
  InvGenTree *variants = malloc(sizeof(InvGenTree) * 27);
  int nv, v;
  inv_gen_put(set, t);
  if ( !variants )
    return;
  for ( nv = unassigned_variants(t, state, variants, 27), v = 0; v < nv; ++v )
    inv_gen_put(set, &variants[v]);
  free(variants);
}
/* the matcher's pending load is its fallback (backend_match_operand_rule_list 0045e840: a node no rule of the list takes
   as it is): a loaded node the leaf's list takes directly would have printed itself */
static int taken_directly(const InvGenTree *t, int leaf, const InvGenTree *x)
{
  const void *list = t->node[leaf].list;
  if ( x->node[x->root].opcode == 10 && x->node[x->root].value == 15 )
    return 0;   /* (A7: the context mask excludes it while pushes move it (backend_context_register_mask): copied first) */
  return list && (inv_backend_match_operand_rule_list_accepts(list, x, x->root) & x->node[x->root].classes) != 0;
}
/* a symbol's address loaded into a leaf a constant is added to: construct_72 0040d422 at 78-84 and 121-127 adds a
   constant to a symbol's address in the symbol's offset (the symbol returned), so no tree inst receives has that sum
   (the matcher's own cut where the base is known a symbol, gen_symbol_constant_sum); the load's line names the symbol
   as the parser left it, `MOVE.L #_GCorr1,A1` with `-4(A1,D7.L*4)` the index's constant scaled (`GCorr1[cnt - 1]`,
   not `(GCorr1 + -1)[cnt]`, which loads #_GCorr1-4; traced: the original compiler trace
   analysis/phase12/traces/zero-sum-v1.txt, the recorded example 38.0).  O(nodes) */
static int symbol_displaced(const InvGenTree *t, int leaf, const InvGenTree *x)
{
  const InvGenNode *v = &x->node[x->root], *p, *c;
  int k;
  if ( inv_rules_off("inst_loaded_symbol_constant_sum") )
    return 0;
  /* (the load's other readings of the same address, the decayed `&*s` and a cast `(T) s`: inst's indexed address modes
     take a displacement from the index's side only (rules 004aa478 `{$r}(,{$l})`, 004aa3c8 `{4*$r}(,{$l})`), so an
     integer sum of the cast address and a constant is computed in a register (`MOVEQ.L #4,D5 / ADD.L #_GCorr1,D5`,
     the recorded example's `(int) GCorr1 + 4`), and `&*s + c` folds as s does (switch inst_loaded_symbol_reading_sum)) */
  for ( k = 0; k < 4 && !inv_rules_off("inst_loaded_symbol_reading_sum"); ++k )
    if ( v->opcode == 25 && v->left >= 0 )
      v = &x->node[v->left];
    else if ( v->opcode == 20 && v->left >= 0 && x->node[v->left].opcode == 19 && x->node[v->left].left >= 0 )
      v = &x->node[x->node[v->left].left];
    else
      break;
  if ( v->opcode != 12 && v->opcode != 13 )
    return 0;
  for ( k = 0; k < t->count && t->node[k].left != leaf && t->node[k].right != leaf; ++k )
    ;
  if ( k == t->count || (p = &t->node[k])->opcode != 72 || p->left < 0 || p->right < 0 )
    return 0;
  c = &t->node[p->left == leaf ? p->right : p->left];
  return c->opcode == 8 && c->form == '0' && !(c->flags & 8) && c->left < 0;
}
/* inst 0044db64's loads of the best rule's pending operands (at 662-754): each scored (an empty rule's, the node pushed:
   its aux + 1; a register rule's: -1), the pushes sorted by the three swaps (left and right when the left one scores
   less, the auxiliary one and the left, then the right one, when it scores more; all three positive), a comparison's two
   register operands swapped (64, 65), and loaded in the order auxiliary, right, left (load 0044d0f0; the register ones
   again after, already in their registers: no lines).  The roles: the left operand's pending node (the root's left
   subtree), the right one's, the auxiliary one (marked 0x100: inv_backend_match_operand_rule_list_pending_auxiliary).
   The order's slots into `order`; their count (0: two of one role).  O(1) */
static int pending_load_order(const InvGenTree *t, const LoadSlot *slots, int n, int *order)
{
  int role[3] = {-1, -1, -1}, k, m = 0, swap, op = t->node[t->root].opcode;
  short score[3] = {0, 0, 0}, kept;
  for ( k = 0; k < n; ++k )
  {
    const InvGenNode *x = &t->node[slots[k].leaf];
    const InvRule *rule = x->rule;
    int r = slots[k].side ? 0 : (x->flags & 0x100) ? 2 : 1;
    if ( role[r] >= 0 )
      return 0;   /* (one pending node per operand: the matcher's best) */
    role[r] = k, score[r] = (short)(rule && rule->node_opcode_05 == 14 ? rule->opcode_aux_06 + 1 : -1);
  }
#define SWAP_ROLES(a, b) (kept = score[a], score[a] = score[b], score[b] = kept, swap = role[a], role[a] = role[b], role[b] = swap)
  if ( score[0] > 0 && score[1] > 0 && score[0] < score[1] )
    SWAP_ROLES(0, 1);
  if ( score[0] > 0 && score[2] > 0 && score[2] > score[0] )
    SWAP_ROLES(0, 2);
  if ( score[1] > 0 && score[2] > 0 && score[2] > score[1] )
    SWAP_ROLES(1, 2);
  if ( (op == 64 || op == 65) && score[1] < 0 && score[0] < 0 )
    SWAP_ROLES(0, 1);
#undef SWAP_ROLES
  for ( k = 2; k >= 0; --k )
    if ( role[k] >= 0 )
      order[m++] = role[k];
  return m;
}
/* the loads from line `at` in the order: slot order[i]'s lines [at, cut) (the boundaries the stream does not keep: at
   each line, each part checked by its link; a register load may print nothing, the pending REG -1 given its register:
   resolve_pending), the loaded node in the leaf's place of u (the tree so far); the last one to the end.  Its view after
   from the loaded tree (after_form: the destination as loaded).  O(lines^(loads-1) x the links' sets) */
static int after_form(InvGenTree *t, const InvRule *rule);
static void placed_loads(const InvGenTree *t, const LoadSlot *slots, const int *order, int i, int m, const InvGenTree *u, char (*lines)[INV_LINE], int at,
                         int count, const InvGenState *state, InvGenSet *set)
{
  const LoadSlot *slot;
  InvGenTree *xs;
  int cut, nx, j;
  if ( i == m )
  {
    InvGenTree v;
    inv_gen_copy(&v, u);
    if ( at == count && (v.after = after_form(&v, t->node[t->root].rule)) >= 0 && resolve_pending(&v) )
      put_with_variants(set, &v, state);
    return;
  }
  slot = &slots[order[i]];
  if ( t->node[slot->leaf].value != 14 )
    placed_loads(t, slots, order, i + 1, m, u, lines, at, count, state, set);
  if ( !(xs = malloc(sizeof(InvGenTree) * INV_GEN_TREES)) )
    return;
  for ( cut = at + 1; cut <= count; ++cut )
  {
    if ( i == m - 1 && cut != count )
      continue;
    nx = load_slot(t, *slot, lines + at, cut - at, state, xs, INV_GEN_TREES);
    if ( inv_debug )
    {
      char line[300];
      lib_sprintf(line, "inst gen:     load %d [%d, %d) -> %d\n", i, at, cut, nx);
      debug_say(line);
    }
    for ( j = 0; j < nx; ++j )
    {
      InvGenTree v;
      if ( taken_directly(t, slot->leaf, &xs[j]) || symbol_displaced(t, slot->leaf, &xs[j]) )
        continue;
      v.count = 0, v.after = -1;
      if ( (v.root = replaced_at_place(t, slot->leaf, u, &xs[j], &v)) >= 0 )
        placed_loads(t, slots, order, i + 1, m, &v, lines, cut, count, state, set);
    }
  }
  free(xs);
}
/* inst 0044db64 at 647-654: a node of class 0x84 whose left operand inst loads whole (the pending node the left one,
   no temporary register) sets replace_assignment_with_register, and after the template (790) the node becomes
   ccm_make_register_store(destination, the loaded register), crunched again: a store the lines go on with, which this
   generation does not model; so the left leaf loaded with a value other than a register is not taken.  O(1) */
static int destination_loaded(const InvGenTree *t, int leaf, const InvGenTree *x)
{
  const InvGenNode *root = &t->node[t->root];
  return leaf == root->left && root->opcode >= 0 && root->opcode < 98 && (opcode_class_flags_it[root->opcode] & 0x84) && x->root >= 0
         && x->node[x->root].opcode != 10;
}
/* inst 0044db64 at 691-700 and 783-806: a loaded node whose match has the high score (backend_match_operand_rule_list
   0045e840 at 258-271: the pending node an operand rule's left of a node of class 0x84, `($l:z)+`'s 52 under 72) is
   saved (saved_left_node) with its register (left_register); after the template find_register_node finds the register
   in the node and ccm_make_register_store(saved, register) replaces it, crunched (backend_normalize_and_lower_node):
   `MOVE.L (A3),A0` / `MOVE.L _g1,(A0)+` / `MOVE.L A0,(A3)` for `*p++ = g1`, and with A0 reused (reuse_register_value
   00485255: the store's trkadd) `MOVE.L _g2,(A0)+` / `MOVE.L A0,(A3)`.  The template's tree t: its left operand's inner
   node of class 0x84 whose left is a register (the leaf, the path to it from the root: *path's bits from the low end,
   1 the right).  The root's own left is replace_assignment_with_register's (destination_loaded refuses it).  The leaf's
   index, -1 none.  O(nodes) */
static int written_back_leaf(const InvGenTree *t, unsigned int *path, int *depth)
{
  int stack[INV_GEN_NODES], dep[INV_GEN_NODES], parent[INV_GEN_NODES], top = 0, i, d, p;
  const InvGenNode *root = &t->node[t->root];
  if ( t->root < 0 || root->left < 0 )
    return -1;
  stack[top] = root->left, dep[top] = 1, parent[top++] = t->root;
  while ( top )
  {
    const InvGenNode *n;
    --top, i = stack[top], d = dep[top], p = parent[top];
    n = &t->node[i];
    if ( p != t->root && i == t->node[p].left && n->opcode == 10 && n->value >= 0 && n->value < 16 && t->node[p].opcode >= 0 && t->node[p].opcode < 98
         && (opcode_class_flags_it[t->node[p].opcode] & 0x84) && d <= 31 )
    {
      /* (the path: from the leaf up through the parents found again) */
      int at = i, k;
      *path = 0, *depth = d;
      for ( k = d - 1; k >= 0 && at != t->root; --k )
      {
        int q;
        for ( q = 0; q < t->count && t->node[q].left != at && t->node[q].right != at; ++q )
          ;
        if ( q >= t->count )
          return -1;
        if ( t->node[q].right == at )
          *path |= 1u << k;
        at = q;
      }
      return i;
    }
    if ( top + 2 > INV_GEN_NODES )
      return -1;
    if ( n->left >= 0 )
      stack[top] = n->left, dep[top] = d + 1, parent[top++] = i;
    if ( n->right >= 0 )
      stack[top] = n->right, dep[top] = d + 1, parent[top++] = i;
  }
  return -1;
}
/* a template's text a written back leaf may print in: an operand rule of a node of class 0x84, the rule tables'
   `($l:z)+` (72 over 52's `$l`) and `-($l:z)` (52, 004aa010), $l a register a load takes (not the stack pointer, A7 or
   its placeholder &P&: a push's -(A7)).  O(the text) */
static int written_back_text(const char *text)
{
  const char *at;
  if ( strstr(text, ")+") )
    return 1;
  for ( at = text; (at = strstr(at, "-(")); at += 2 )
    if ( strncmp(at + 2, "A7)", 3) && strncmp(at + 2, "&P&)", 4) )
      return 1;
  return 0;
}
/* an operand assigning the stack pointer: a node of class 0x84 over REG 15 (A7).  The trees inst sees build one only
   as emit_stack_pop 00474913's root (`sp += n`, crunched on its own) and in convert_call_argument 0040c4c5's C++ class
   copy (the dialect's, refused in C); so an operand rule's `-($l:z)` with $l A7 (a push's `MOVE.L A5,-(A7)` read as
   an assignment through -(A7)) is no preimage (switch inst_stack_pointer_operand; traced: the original compiler trace
   sqrt_square.c, analysis/phase12/traces/sqrt-square-v1.txt, the recorded example 34.0's `MOVE.L A6,-(A7)` twice for __muld).
   O(nodes) */
static int stack_pointer_assigned(const InvGenTree *l)
{
  int k;
  if ( inv_rules_off("inst_stack_pointer_operand") )
    return 0;
  for ( k = 0; k < l->count; ++k )
  {
    const InvGenNode *p = &l->node[k];
    if ( p->opcode >= 0 && p->opcode < 98 && (opcode_class_flags_it[p->opcode] & 0x84) && p->left >= 0 && l->node[p->left].opcode == 10
         && l->node[p->left].value == 15 )
      return 1;
  }
  return 0;
}
/* an operand's node of class 0x84 whose left is a register (written_back_leaf's place, the operand alone): 1, else 0.
   O(nodes) */
static int written_back_place(const InvGenTree *l)
{
  int k;
  for ( k = 0; k < l->count; ++k )
  {
    const InvGenNode *p = &l->node[k];
    if ( p->opcode >= 0 && p->opcode < 98 && (opcode_class_flags_it[p->opcode] & 0x84) && p->left >= 0 && l->node[p->left].opcode == 10
         && l->node[p->left].value >= 0 && l->node[p->left].value < 16 )
      return 1;
  }
  return 0;
}
/* a preimage u of the template's tree t (its leaf loaded by lines, reused or kept) and the tail after the template: the
   leaf's place in u a register (no load: the register's own increment) or no such leaf, no tail; else (loaded or
   reused: the high score) the tail is crunch's lines of ASSIGN(the place's tree, REG the leaf's register), its view
   after the register (inst's after_form of a register stored to memory).  Traced: the original compiler trace
   analysis/phase12/traces/postinc-store-v1.txt.  O(nodes) plus the tail's crunch generation */
static int written_back_fits(const InvGenTree *t, int leaf, unsigned int path, int depth, const InvGenTree *u, char (*tail)[INV_LINE], int ntail,
                             const InvGenState *state)
{
  int at = u->root, k, m, total;
  InvGenTree after, *ys;
  InvGenNode r;
  for ( k = 0; k < depth && at >= 0; ++k )
    at = (path >> k & 1) ? u->node[at].right : u->node[at].left;
  if ( leaf < 0 || at < 0 || (u->node[at].opcode == 10 && u->node[at].value == t->node[leaf].value) )
    return !ntail;
  if ( !ntail || !(ys = malloc(sizeof(InvGenTree) * INV_GEN_TREES)) )
    return 0;
  memset(&r, 0, sizeof(r));
  r.opcode = 10, r.value = t->node[leaf].value, r.classes = u->node[at].classes, r.sign = -1, r.left = r.right = -1;
  after.count = 0, after.after = -1;
  after.root = inv_gen_add(&after, &r);
  m = inv_crunch_generate(tail, ntail, &after, after.root, state, ys, INV_GEN_TREES, &total);
  for ( k = 0; k < m; ++k )
  {
    const InvGenNode *s = &ys[k].node[ys[k].root];
    if ( s->opcode == 51 && s->right >= 0 && ys[k].node[s->right].opcode == 10 && ys[k].node[s->right].value == r.value
         && inv_gen_meets(&ys[k], s->left, u, at) )   /* (the store's destination the loaded node's clone: the same node) */
      break;
  }
  free(ys);
  return k < m;
}
/* a tree with the loads before its lines (link 4).  O(the loads' generation) */
static void loaded_variants(const InvGenTree *t, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenSet *set)
{
  unsigned int blocked = state->blocked | frame_registers();
  static int depth;
  InvGenTree *xs, *ys;
  LoadSlot slots[8];
  int n = 0, k, j, a, b, m, m2, cut, pending;
  char reached[INV_GEN_NODES];
  const InvGenNode *root = &t->node[t->root];
  if ( depth > 6 || !(xs = malloc(sizeof(InvGenTree) * INV_GEN_TREES * 2)) )
    return;
  ys = xs + INV_GEN_TREES;
  ++depth;
  {
    /* the nodes of the tree itself (not its view after, a copy in the same array): from the root.  O(nodes) */
    int stack[INV_GEN_NODES], top = 0;
    memset(reached, 0, sizeof(reached));
    stack[top++] = t->root;
    while ( top )
    {
      int i = stack[--top];
      if ( i < 0 || reached[i] )
        continue;
      reached[i] = 1;
      if ( t->node[i].left >= 0 )
        stack[top++] = t->node[i].left;
      if ( t->node[i].right >= 0 )
        stack[top++] = t->node[i].right;
    }
  }
  for ( k = 0, pending = 0; k < t->count; ++k )
    pending += reached[k] && t->node[k].opcode == -2;
  for ( k = 0; k < t->count && n < 8; ++k )
  {
    const InvGenNode *x = &t->node[k];
    if ( !reached[k] )
      continue;
    if ( pending ? x->opcode == -2 : ((x->opcode == 10 && x->value >= 0 && x->value < 16 && !(blocked & 1u << x->value)) || x->opcode == -1) )
    {
      /* its side: in the right operand's subtree (loaded first) or the left's */
      int i = k, side = 0;
      while ( i >= 0 && i != root->left && i != root->right )
      {
        int p;
        for ( p = 0; p < t->count && t->node[p].left != i && t->node[p].right != i; ++p )
          ;
        i = p < t->count ? p : -1;
      }
      side = i == root->right ? 0 : 1;
      slots[n].leaf = k, slots[n++].side = side;
    }
  }
  if ( pending )
  {
    /* the pending operands' loads in the code's order */
    int order[3], m3 = n <= 3 ? pending_load_order(t, slots, n, order) : 0;
    if ( inv_debug )
    {
      char line[700], tree[500];
      inv_gen_tree_text(t, t->root, tree, sizeof(tree));
      lib_sprintf(line, "inst gen:   loads %d of %d pending, lines %d: %s\n", m3, n, count, tree);
      debug_say(line);
    }
    if ( m3 == n )
    {
      InvGenTree u;
      inv_gen_copy(&u, t);
      u.after = -1;
      placed_loads(t, slots, order, 0, m3, &u, lines, 0, count, state, set);
    }
    free(xs);
    --depth;
    return;
  }
  for ( a = 0; a < n && pending <= 1; ++a )
  {
    /* one loaded node */
    m = load_slot(t, slots[a], lines, count, state, xs, INV_GEN_TREES);
    for ( j = 0; j < m; ++j )
    {
      InvGenTree u;
      u.count = 0, u.after = -1;
      if ( taken_directly(t, slots[a].leaf, &xs[j]) || destination_loaded(t, slots[a].leaf, &xs[j]) || symbol_displaced(t, slots[a].leaf, &xs[j]) )
        continue;
      if ( (u.root = replaced(t, t->root, slots[a].leaf, &xs[j], &u)) >= 0 && resolve_pending(&u) )
        inv_gen_keep_after(&u, t), put_with_variants(set, &u, state);
    }
  }
  for ( a = 0; a < n; ++a )
    for ( b = 0; b < n; ++b )
    {
      /* two: the right operand's (a) lines first, then the left's (b) */
      if ( slots[a].side != 0 || slots[b].side != 1 )
        continue;
      for ( cut = 1; cut < count; ++cut )
      {
        m = load_slot(t, slots[a], lines, cut, state, xs, INV_GEN_TREES);
        if ( !m )
          continue;
        m2 = load_slot(t, slots[b], lines + cut, count - cut, state, ys, INV_GEN_TREES);
        for ( j = 0; j < m; ++j )
          for ( k = 0; k < m2; ++k )
          {
            InvGenTree u, v;
            u.count = 0, u.after = -1;
            if ( taken_directly(t, slots[a].leaf, &xs[j]) || taken_directly(t, slots[b].leaf, &ys[k])
                 || symbol_displaced(t, slots[a].leaf, &xs[j]) || symbol_displaced(t, slots[b].leaf, &ys[k])
                 || destination_loaded(t, slots[a].leaf, &xs[j]) || destination_loaded(t, slots[b].leaf, &ys[k]) )
              continue;
            if ( (u.root = replaced(t, t->root, slots[a].leaf, &xs[j], &u)) < 0 )
              continue;
            v.count = 0, v.after = -1;
            /* (the left leaf's index in u: the same place, found again) */
            if ( (v.root = replaced_at_place(t, slots[b].leaf, &u, &ys[k], &v)) >= 0 && resolve_pending(&v) )
              inv_gen_keep_after(&v, t), put_with_variants(set, &v, state);
          }
      }
    }
  free(xs);
  --depth;
}

/* the node as inst leaves it (its caller's view after): a push (33) empty (14); a condition (64, 65) its condition
   code (5, carrier 0); 34, 66 the code in the rule's register (5, its aux); otherwise its left operand as printed
   (strip_operators 00421a29 and copy_node48: an assignment its destination, an operation the register it computed
   in); appended as a copy (the before tree's leaves may change) */
static int after_form(InvGenTree *t, const InvRule *rule)
{
  const InvGenNode *root = &t->node[t->root];
  InvGenNode n;
  if ( root->opcode == 33 || root->opcode == 64 || root->opcode == 65 || root->opcode == 34 || root->opcode == 66 )
  {
    memset(&n, 0, sizeof(n));
    n.opcode = root->opcode == 33 ? 14 : 5, n.classes = root->classes, n.sign = -1, n.left = n.right = -1;
    n.value = root->opcode == 34 || root->opcode == 66 ? rule->opcode_aux_06 : 0;
    return inv_gen_add(t, &n);
  }
  {
    /* (the copied operand keeps the node's own type: its header saved and put back over the copy, backend_copy_header8) */
    unsigned int classes = root->classes;
    int a;
    if ( root->opcode == 51 && root->right >= 0 && root->left >= 0 && (t->node[root->right].opcode == 10 || t->node[root->right].opcode == 8)
         && t->node[root->left].opcode != 10 )
      a = inv_gen_graft(t, t, root->right);   /* (node_replaced: an assignment of a register or constant to memory, a read 19 without
                                                 flag 1 included; the flag and the caller's value flags open: the left form is checked too) */
    else
      a = root->left >= 0 ? inv_gen_graft(t, t, root->left) : -1;
    if ( a >= 0 )
      t->node[a].classes = classes;
    return a;
  }
}

/* inst's normalization (flag 0x100: no rule matched and the node not crunched): a push (33) crunches its operand, an
   assignment (51) its right operand (context 51) and then its left one (flag 16), and inst runs again on the node: the
   lines before the expansion are those crunches (link 6, inv_crunch_generate), each operand's view after the inst tree's
   operand (the boundary of the two an assignment's: at each line, each part checked by link 6) */
static void normalized_variants(const InvGenTree *t, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenSet *set)
{
  const InvGenNode *root = &t->node[t->root];
  InvGenTree *xs, *ys;
  int m, m2, j, k, cut, total;
  if ( (root->opcode != 33 && root->opcode != 51) || root->left < 0 || !(xs = malloc(sizeof(InvGenTree) * INV_GEN_TREES * 2)) )
    return;
  ys = xs + INV_GEN_TREES;
  if ( root->opcode == 33 )
  {
    m = inv_crunch_generate(lines, count, t, root->left, state, xs, INV_GEN_TREES, &total);
    for ( j = 0; j < m; ++j )
    {
      InvGenTree u;
      u.count = 0, u.after = -1;
      if ( (u.root = replaced(t, t->root, root->left, &xs[j], &u)) >= 0 )
        inv_gen_keep_after(&u, t), inv_gen_put(set, &u);
    }
  }
  else if ( root->right >= 0 )
    for ( cut = 0; cut <= count; ++cut )
    {
      m = inv_crunch_generate(lines, cut, t, root->right, state, xs, INV_GEN_TREES, &total);
      if ( !m )
        continue;
      m2 = inv_crunch_generate(lines + cut, count - cut, t, root->left, state, ys, INV_GEN_TREES, &total);
      for ( j = 0; j < m; ++j )
        for ( k = 0; k < m2; ++k )
        {
          InvGenTree u, v;
          u.count = 0, u.after = -1;
          if ( (u.root = replaced(t, t->root, root->right, &xs[j], &u)) < 0 )
            continue;
          v.count = 0, v.after = -1;
          if ( (v.root = replaced_at_place(t, root->left, &u, &ys[k], &v)) >= 0 )
            inv_gen_keep_after(&v, t), inv_gen_put(set, &v);
        }
    }
  free(xs);
}

void *tsearch(const void *key, void **root, int (*compare)(const void *, const void *));
void *tfind(const void *key, void *const *root, int (*compare)(const void *, const void *));
void tdestroy(void *root, void (*free_node)(void *));
/* the results kept per (records, lines, count, busy registers) while one outermost generation runs (crunch's parts ask the same inst
   calls again for other views after): tsearch, dropped by inv_inst_generate_reset */
typedef struct
{
  const void *records, *first;   /* (the list and its first rule: load's one-rule lists share their stack address) */
  char (*lines)[INV_LINE];
  int count, mode, n, total;      /* (mode: the rule mode, DAT_004b81c4: select_rule_mode_tables 0046770c switches the
                                     lists the records point to) */
  unsigned int flags;             /* (inst's flags: 2 the auxiliary operand) */
  unsigned int busy;              /* (the state's busy registers: the loads' pending choice reads them) */
  InvGenState state;      /* (its blocked registers, known flag and wanted register: the pending choice reads them,
                             inv_backend_match_operand_rule_list_pending_register; inv_gen_state_order) */
  char *trees;                    /* (inv_gen_pack's: the trees up to their counts) */
} InstMemo;
extern int rule_mode_inst_generate __asm__("DAT_004b81c4");
static void *inst_memo;
/* (the memo's order: every input of the generation, the state's registers and wanted one included.  O(1)) */
static int compare_inst_memo(const void *a, const void *b)
{
  const InstMemo *x = a, *y = b;
  int order;
  if ( x->records != y->records )
    return x->records < y->records ? -1 : 1;
  if ( x->first != y->first )
    return x->first < y->first ? -1 : 1;
  if ( x->lines != y->lines )
    return x->lines < y->lines ? -1 : 1;
  if ( x->mode != y->mode )
    return x->mode - y->mode;
  if ( x->busy != y->busy )
    return x->busy < y->busy ? -1 : 1;
  if ( x->flags != y->flags )
    return x->flags < y->flags ? -1 : 1;
  if ( (order = inv_gen_state_order(&x->state, &y->state)) )
    return order;
  return x->count - y->count;
}
static void free_inst_memo(void *p)
{
  free(((InstMemo *)p)->trees), free(p);
}
void inv_inst_generate_reset(void)
{
  tdestroy(inst_memo, free_inst_memo), inst_memo = 0;
}
static int inst_generate_once(const void *records, unsigned int flags, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out,
                              int max, int *total);
int inv_inst_generate(const void *records, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out, int max, int *total)
{
  return inv_inst_generate_flags(records, 0, lines, count, state, out, max, total);
}
/* inst's preimages of the lines, memoized per (records, lines, count, mode, busy, flags) while one outermost generation
   runs (the memo packed: inv_gen_pack).  O(log memo + the trees' nodes) a hit, else inst_generate_once's cost */
int inv_inst_generate_flags(const void *records, unsigned int flags, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out,
                            int max, int *total)
{
  InstMemo key, **slot, *memo;
  int n, k;
  flags &= 2 | 0x40;   /* (the flags the inverse reads: the auxiliary operand, no last gasp) */
  key.records = records, key.first = records ? *(const void *const *)records : 0, key.lines = lines, key.count = count;
  key.mode = rule_mode_inst_generate, key.busy = state->busy, key.flags = flags;
  key.state = *state;
  inv_gen_enter();
  if ( (slot = tfind(&key, &inst_memo, compare_inst_memo)) )
  {
    ++inv_gen_calls[3];
    n = (*slot)->trees ? inv_gen_unpack((*slot)->trees, (*slot)->n, out, max) : 0;
    *total = (*slot)->total;
    inv_gen_leave();
    return n;
  }
  ++inv_gen_calls[2];
  n = inst_generate_once(records, flags, lines, count, state, out, max, total);
  inv_gen_leave();
  if ( (memo = malloc(sizeof(InstMemo))) )
  {
    *memo = key, memo->n = n, memo->total = *total;
    if ( (memo->trees = malloc(inv_gen_pack(out, n, 0) + 1)) )
      inv_gen_pack(out, n, memo->trees);
    slot = tsearch(memo, &inst_memo, compare_inst_memo);
    if ( !slot || *slot != memo )
      free(memo->trees), free(memo);
  }
  return n;
}

static void materialized_variants(const void *records, unsigned int flags, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenSet *set);
/* inst's preimages of the lines, every rule's template at every split (and before every tail of a written back load's
   store, written_back_fits).  O(lines x rules x line counts x parses x operand sets) */
static int inst_generate_once(const void *records, unsigned int flags, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenTree *out,
                              int max, int *total)
{
  const InvRule *const *list = records;
  /* (per call: the loads' links call this one again) */
  char *text = malloc(4096), (*scratch)[INV_LINE] = malloc(16 * INV_LINE);
  InvExpandPreimage *parses = malloc(sizeof(InvExpandPreimage) * INV_EXPAND_PARSES);
  InvGenSet *set = malloc(sizeof(InvGenSet)), *lefts = malloc(sizeof(InvGenSet)), *rights = malloc(sizeof(InvGenSet)), *staged = malloc(sizeof(InvGenSet));
  int p, n = 0, saved_mode = inv_sds_replace_rputs;
  *total = 0;
  if ( !text || !scratch || !parses || !set || !lefts || !rights || !staged || !list || count < 1 )
  {
    free(text), free(scratch), free(parses), free(set), free(lefts), free(rights), free(staged);
    return 0;
  }
  set->count = set->total = 0;
  inv_sds_replace_rputs = 1;
  for ( p = 0; list[p]; ++p )
  {
    const InvRule *rule = list[p];
    int counts[16], nc, c, wrapped, tail;
    if ( !rule->template_10 )
      continue;
    nc = template_line_counts(rule->template_10, counts, 16);
    for ( tail = 0; tail < count; ++tail )
    for ( wrapped = 0; wrapped < 2; ++wrapped )
      for ( c = 0; c < nc; ++c )
      {
        /* the expansion: the last lines (wrapped: between a save line and its restore line, the value their mask); a
           tail after it the store of a written back load (written_back_fits), a load before it */
        int last = count - tail - (wrapped ? 1 : 0), first = last - counts[c], length, np, q, mask = 0, restored = 0, fp = 0, loads;
        if ( first < (wrapped ? 1 : 0) || (tail && (wrapped || inv_rules_off("inst_written_back"))) )
          continue;
        if ( wrapped && (inv_restore_registers(lines[last], &restored, &fp) <= 0 || inv_save_registers(lines[first - 1], &mask) <= 0 || mask != restored) )
          continue;
        loads = first - (wrapped ? 1 : 0);   /* (lines before it: the pending operands' loads, link 4) */
        if ( (length = join_lines(lines, first, last, text, 4096)) < 0 )
          continue;
        if ( tail && !written_back_text(text) )
          continue;
        np = inv_backend_expand_rule_template_generate(rule, text, length, (unsigned int)mask, 0, parses, INV_EXPAND_PARSES, &q);
        if ( inv_debug && np )
        {
          char line[600];
          int m = lib_sprintf(line, "inst gen: rule %p op %d mask %x template [%.80s] parses %d\n", (void *)rule, rule->node_opcode_05, rule->type_class_mask_00,
                              rule->template_10, np);
          debug_say(line), (void)m;
        }
        for ( q = 0; q < np; ++q )
        {
          InvGenSegment ls[8], rs[8];
          char (*lscratch)[INV_LINE] = scratch, (*rscratch)[INV_LINE] = scratch + 8;
          const char *bases[INV_TEMPLATE_PARTS];
          int nl, nr, j, x, y, binary = (opcode_class_flags_it[rule->node_opcode_05 & 0x7f] & 0x40) != 0;
          for ( j = 0; j < parses[q].parse.count; ++j )
            bases[j] = text;
          nl = inv_gen_operand_segments(parses[q].parse.part, bases, parses[q].parse.count, 'l', ls, 8, lscratch);
          nr = inv_gen_operand_segments(parses[q].parse.part, bases, parses[q].parse.count, 'r', rs, 8, rscratch);
          lefts->count = rights->count = 0;
          lefts->count = nl ? inv_backend_match_operand_rule_list_generate(rule->left_rules_08, ls, nl, lefts->tree, INV_GEN_TREES, &x)
                            : unprinted_operand(rule->left_rules_08, lefts->tree, INV_GEN_TREES);
          if ( inv_debug )
          {
            char line[600];
            lib_sprintf(line, "inst gen:   left %d segments [%.*s] -> %d (lines %d, loads %d)\n", nl, nl ? ls[0].length : 0, nl ? ls[0].text : "",
                        lefts->count, count, loads);
            debug_say(line);
            for ( x = 0; x < lefts->count && getenv("INV_GEN_LEFTS"); ++x )
            {
              char tree[400];
              inv_gen_tree_text(&lefts->tree[x], lefts->tree[x].root, tree, sizeof(tree));
              lib_sprintf(line, "inst gen:     left tree %s\n", tree);
              debug_say(line);
            }
          }

          if ( tail )
          {
            /* (a tail only after a left operand with a written back leaf's place: none, no right operand's work) */
            for ( x = 0; x < lefts->count && !written_back_place(&lefts->tree[x]); ++x )
              ;
            if ( x == lefts->count )
              continue;
          }
          if ( binary )
          {
            rights->count = nr ? inv_backend_match_operand_rule_list_generate(rule->right_rules_0c, rs, nr, rights->tree, INV_GEN_TREES, &y)
                               : (flags & 2) ? unprinted_auxiliary(rule->right_rules_0c, rights->tree, INV_GEN_TREES)
                                             : unprinted_operand(rule->right_rules_0c, rights->tree, INV_GEN_TREES);
          }
          if ( inv_debug && binary )
          {
            char line[600];
            lib_sprintf(line, "inst gen:   right %d segments [%.*s] -> %d\n", nr, nr ? rs[0].length : 0, nr ? rs[0].text : "", rights->count);
            debug_say(line);
          }
          for ( x = 0; x < lefts->count; ++x )
            for ( y = 0; y < (binary ? rights->count : 1); ++y )
            {
              InvGenTree t;
              InvGenNode node;
              InvGenSet *into;
              unsigned int path = 0;
              int e, wb, depth = 0;
              /* (inst 0044db64 at 647-654: a node of class 0x84 whose best left match is the left node itself pending (no
                 text) and no temporary register sets replace_assignment_with_register, and after the template (790) the
                 node becomes ccm_make_register_store(destination, the loaded register), crunched again: a store the
                 lines go on with, which this generation does not model; so such a preimage is not taken (a pushed one,
                 14, inst at 280 refuses already).  Crunch's normalization loads the left of `x op y` before inst (a
                 temporary register, no pending load).  Traced: analysis/phase12/traces/and-cached-v1.txt, `*p &= c` is
                 AND.L D1,(A1)) */
              if ( (opcode_class_flags_it[rule->node_opcode_05 & 0x7f] & 0x84) && lefts->tree[x].root >= 0
                   && lefts->tree[x].node[lefts->tree[x].root].opcode == -2 && lefts->tree[x].node[lefts->tree[x].root].value != 14 )
                continue;
              if ( stack_pointer_assigned(&lefts->tree[x]) || (binary && stack_pointer_assigned(&rights->tree[y])) )
                continue;
              memset(&node, 0, sizeof(node));
              node.opcode = rule->node_opcode_05, node.classes = rule->type_class_mask_00, node.rule = rule, node.sign = -1;
              t.count = 0, t.after = -1;
              node.left = inv_gen_graft(&t, &lefts->tree[x], lefts->tree[x].root);
              node.right = binary ? inv_gen_graft(&t, &rights->tree[y], rights->tree[y].root) : -1;
              if ( node.left < 0 || (binary && node.right < 0) || (t.root = inv_gen_add(&t, &node)) < 0 )
                continue;
              t.after = after_form(&t, rule);
              /* (a written back leaf: the preimages staged, each kept when its tail fits) */
              wb = inv_rules_off("inst_written_back") ? -1 : written_back_leaf(&t, &path, &depth);
              if ( tail && wb < 0 )
                continue;
              into = wb >= 0 ? staged : set;
              if ( wb >= 0 )
                staged->count = staged->total = 0;
              if ( loads && !inv_rules_off("inst_first_fit_loaded") && (first_fit_classes(list, p, rule, &t, &node, binary), !t.node[t.root].classes) )
                ;   /* (an earlier rule fits with the operand loaded as the line has it: inst prints that one; traced:
                       the original compiler trace `*(T *) 0x21be90u = 0` with the address cached in D1 is
                       MOVE.L D1,A0 / CLR.B (A0), volatile's rule mode 1 MOVE.B #0,(A0): the recorded example) */
              else if ( loads )
              {
                /* the lines before: one register leaf loaded there (load's lines: link 4); the best rule's path */
                loaded_variants(&t, lines, loads, state, into);
                normalized_variants(&t, lines, loads, state, into);
              }
              else if ( resolve_pending(&t) )   /* (a pending push needs its lines) */
              {
                {
                  /* with its unassigned temporaries: the best rule's path after the loads (no first fit) */
                  InvGenTree *variants = malloc(sizeof(InvGenTree) * 27);
                  int nv = variants ? unassigned_variants(&t, state, variants, 27) : 0, v;
                  for ( v = 0; v < nv; ++v )
                    inv_gen_put(into, &variants[v]);
                  free(variants);
                }
                first_fit_classes(list, p, rule, &t, &node, binary);
                if ( t.node[t.root].classes )
                  inv_gen_put(into, &t);
              }
              if ( wb >= 0 )
                for ( e = 0; e < staged->count; ++e )
                {
                  int fits = written_back_fits(&t, wb, path, depth, &staged->tree[e], lines + count - tail, tail, state);
                  if ( inv_debug )
                  {
                    char line[700], tree[500];
                    inv_gen_tree_text(&staged->tree[e], staged->tree[e].root, tree, sizeof(tree));
                    lib_sprintf(line, "inst gen:   written back (tail %d, loads %d) %s: %s\n", tail, loads, fits ? "fits" : "refused", tree);
                    debug_say(line);
                  }
                  if ( fits )
                    inv_gen_put(set, &staged->tree[e]);
                }
            }
        }
      }
  }
  inv_sds_replace_rputs = saved_mode;
  if ( !(flags & 0x40) )
    materialized_variants(records, flags, lines, count, state, set);
  for ( p = 0; p < set->count && n < max; ++p )
    inv_gen_copy(&out[n++], &set->tree[p]);
  *total = set->total;
  free(text), free(scratch), free(parses), free(set), free(lefts), free(rights), free(staged);
  return n;
}

/* inst's last gasp (0044db64 at 572-643, after the rule loop found no best rule even with loads): one direct operand
   (CONST, REG, SYMBOL: is_direct_operand_opcode 0044f8a6) is moved to memory and inst runs again on the node with the
   same flags (0x100 dropped).  The operand, the first direct one in the code's order: under the auxiliary flag (2) the
   operation's (the root's right operand's) right operand when the operation is binary, then its left one, otherwise
   (a binary node) the root's right operand; then the root's left operand (an assignment to a variable's register goes
   another way, at 623: never entered on C1, not inverted).  backend_materialize_expression 0042101d: a frame slot of the
   operand's type (allocate_frame_slot 00434378), the operand a read of it (make_indirection, flag 1); REG -1 becomes
   that read with no code (a closed spill), any other operand is first stored there: crunch(ASSIGN(slot, operand), flags
   0x50) prints the store (an open spill), its lines before the retry's.  So a tree of the retry (the call's lines or a
   proper suffix of them) whose operand at such a position is a frame read (19 of A7 + a frame offset), every earlier
   position no direct operand, came from REG -1 there (no lines between: a closure on the set itself, the retries
   materialize in the order's sense, at most three) or from the operand the prefix's store stored (link 6 on the
   prefix, the slot its view after).  Traced: the original compiler trace
   analysis/phase12/traces/float-helpers-v1.txt (51(REG -1, 25(x)) under __stod's rule: `last gasp`, the retry pushes
   the slot); C1 example_symbol: `MOVE.L D7,{%-_998-0x24}(A7)` before the retry (an open spill).  O(lines x the suffix's
   set x positions) plus the links' calls (memoized) */
static int direct_operand(const InvGenNode *n)
{
  return n->opcode == 8 || n->opcode == 10 || n->opcode == 12 || n->opcode == 13;
}
static int spill_positions(const InvGenTree *t, unsigned int flags, int *at)
{
  const InvGenNode *r = &t->node[t->root];
  int n = 0;
  if ( r->opcode < 0 || r->opcode >= 98 )
    return 0;
  if ( (opcode_class_flags_it[r->opcode] & 0x40) && r->right >= 0 )
  {
    const InvGenNode *o = &t->node[r->right];
    if ( !(flags & 2) )
      at[n++] = r->right;
    else
    {
      if ( o->opcode >= 0 && o->opcode < 98 && (opcode_class_flags_it[o->opcode] & 0x40) && o->right >= 0 )
        at[n++] = o->right;
      if ( o->left >= 0 )
        at[n++] = o->left;
    }
  }
  if ( r->left >= 0 )
    at[n++] = r->left;
  return n;
}
/* a frame slot's read: 19 of frame_off 00455426's address, by the function's frame_pointer_mode (DAT_004bd6a1, dofunc
   00445424): A7 plus a frame offset (the constant's header flag 8) in modes 1 and 2, A6 plus a constant in mode 3 (a
   frame link) */
static int frame_slot(const InvGenTree *t, int i)
{
  const InvGenNode *n = &t->node[i], *a;
  int q;
  if ( n->opcode != 19 || n->left < 0 )
    return 0;
  a = &t->node[n->left];
  if ( a->opcode != 72 || a->left < 0 || a->right < 0 )
    return 0;
  for ( q = 0; q < 2; ++q )
  {
    const InvGenNode *base = &t->node[q ? a->right : a->left], *offset = &t->node[q ? a->left : a->right];
    if ( base->opcode == 10 && offset->opcode == 8
         && ((frame_pointer_mode_it >= 1 && frame_pointer_mode_it <= 2 && base->value == 15 && (offset->flags & 8))
             || (frame_pointer_mode_it == 3 && base->value == 14)) )
      return 1;
  }
  return 0;
}
int inv_inst_frame_slot(const InvGenTree *t, int i)
{
  return frame_slot(t, i);
}
/* an assignment's left operand in a variable's register: the way at 623, not the spill */
static int register_store_way(const InvGenTree *t, int i)
{
  const InvGenNode *r = &t->node[t->root];
  return i == r->left && (opcode_class_flags_it[r->opcode] & 0x84) && t->node[i].opcode == 10 && t->node[i].value != -1;
}
/* closed spills in the set's trees from `from` on: REG -1 in a slot's place, no lines (to a fixed point: at most one
   per position).  An earlier position's register may have been spilled too and its store dropped: the store's lines
   are a drop region (begin_drop_region 00466670 / end_drop_region 004666c1 around it, spill_record_set) that only
   close_call_spills 0048168b keeps (inst before a rule's expansion: a slot's read, 19 with flag 1, in the node it
   prints; keep_drop_region 00466712), and the retry's load of the slot reused the register (reuse_register_value
   00485255, the value trkadd recorded at the store) so no read of it was printed: the register stays at its place in
   the tree, the store gone from the final output (C1: `MOVE.L D7,{%-_998-0x24}(A7)` in the stream, not in the
   listing).  O(set x positions) */
static void closed_spills(InvGenSet *set, int from, unsigned int flags)
{
  int to, j, k, n, at[3], round;
  for ( round = 0; round < 3 && from < set->count; ++round )
  {
    for ( to = set->count, j = from; j < to; ++j )
    {
      InvGenTree t = set->tree[j];
      for ( n = spill_positions(&t, flags, at), k = 0; k < n; ++k )
      {
        InvGenTree v, x;
        InvGenNode r;
        const InvGenNode *o = &t.node[at[k]];
        if ( direct_operand(o) )
        {
          if ( o->opcode == 10 && o->value >= 0 && o->value < 16 && !register_store_way(&t, at[k]) )
            continue;   /* (spilled, the store dropped) */
          break;
        }
        if ( !frame_slot(&t, at[k]) )
          continue;
        memset(&r, 0, sizeof(r));
        r.opcode = 10, r.value = -1, r.classes = t.node[at[k]].classes, r.sign = -1, r.left = r.right = -1;
        x.count = 0, x.after = -1, x.root = inv_gen_add(&x, &r);
        v.count = 0, v.after = -1;
        if ( (v.root = replaced(&t, t.root, at[k], &x, &v)) >= 0 )
          inv_gen_keep_after(&v, &t), inv_gen_put(set, &v);
      }
    }
    from = to;
  }
}
/* an open spill of register r (crunch(ASSIGN(slot, REG r), 0x50): inst of 51's rules, its operands as they are): the
   prefix's trees ASSIGN(frame slot, REG r) (link 3); the slot's read into *slot.  1 when there is one.  O(link 3's
   call, memoized) */
static int stored_register(char (*lines)[INV_LINE], int count, int r, const InvGenState *state, InvGenTree *slot)
{
  InvGenTree *ys = malloc(sizeof(InvGenTree) * INV_GEN_TREES);
  int n, y, total, found = 0;
  if ( !ys )
    return 0;
  n = inv_inst_generate(rules_by_opcode[51], lines, count, state, ys, INV_GEN_TREES, &total);
  for ( y = 0; y < n && !found; ++y )
  {
    const InvGenNode *a = &ys[y].node[ys[y].root];
    if ( a->opcode == 51 && a->left >= 0 && a->right >= 0 && ys[y].node[a->right].opcode == 10 && ys[y].node[a->right].value == r
         && frame_slot(&ys[y], a->left) )
      slot->count = 0, slot->after = -1, found = (slot->root = inv_gen_graft(slot, &ys[y], a->left)) >= 0;
  }
  free(ys);
  return found;
}
int inv_inst_stored_register(char (*lines)[INV_LINE], int count, int r, const InvGenState *state, InvGenTree *slot)
{
  return stored_register(lines, count, r, state, slot);
}
static void materialized_variants(const void *records, unsigned int flags, char (*lines)[INV_LINE], int count, const InvGenState *state, InvGenSet *set)
{
  InvGenTree *xs = malloc(sizeof(InvGenTree) * INV_GEN_TREES * 2), *ys;
  InvGenSet *local = malloc(sizeof(InvGenSet));
  int s, nx, j, k, n, at[3], total;
  if ( !xs || !local )
  {
    free(xs), free(local);
    return;
  }
  ys = xs + INV_GEN_TREES;
  for ( s = 1; s < count; ++s )
  {
    /* an open spill: the store's lines [0, s), the retry's the rest; the store (inst of 51's rules on ASSIGN(slot, X))
       ends them, its destination the frame slot (frame_off's form: "%-_998-..(A7)", a frame link's "(A6)") */
    const char *comma = strrchr(lines[s - 1], ',');
    if ( !comma || !(strstr(comma, "%-_998") || (frame_pointer_mode_it == 3 && strstr(comma, "(A6)"))) )
      continue;
    ++inv_gen_calls[6];
    nx = inv_inst_generate_flags(records, flags, lines + s, count - s, state, xs, INV_GEN_TREES, &total);
    for ( j = 0; j < nx; ++j )
      for ( n = spill_positions(&xs[j], flags, at), k = 0; k < n; ++k )
      {
        int ny, y;
        if ( direct_operand(&xs[j].node[at[k]]) )
        {
          /* a register stored to the slot and read back through it: inst's store records the slot's value in the
             register (trkadd 0048474a: the store's right operand a register), the retry's load of the slot reuses it
             (reuse_register_value 00485255: the register's own move, no read of the slot); so the retry's tree shows
             the register at the place.  The retry's tree had the slot there (its later positions' closed spills
             come after this one: so on the tree with the slot), the register put back after */
          const InvGenNode *r = &xs[j].node[at[k]];
          InvGenTree slot, t1, back;
          int u;
          if ( r->opcode == 10 && r->value >= 0 && r->value < 16 && !register_store_way(&xs[j], at[k])
               && stored_register(lines, s, r->value, state, &slot) )
          {
            InvGenNode reg = *r;
            slot.node[slot.root].classes = r->classes;
            t1.count = 0, t1.after = -1;
            back.count = 0, back.after = -1, reg.left = reg.right = -1, back.root = inv_gen_add(&back, &reg);
            if ( (t1.root = replaced(&xs[j], xs[j].root, at[k], &slot, &t1)) >= 0 )
            {
              inv_gen_keep_after(&t1, &xs[j]);
              local->count = local->total = 0;
              inv_gen_put(local, &t1);
              closed_spills(local, 0, flags);
              for ( u = 0; u < local->count; ++u )
              {
                InvGenTree v;
                v.count = 0, v.after = -1;
                if ( (v.root = replaced_at_place(&xs[j], at[k], &local->tree[u], &back, &v)) >= 0 )   /* (the place's path: T''s) */
                  inv_gen_keep_after(&v, &local->tree[u]), inv_gen_put(set, &v);
              }
            }
          }
          break;
        }
        if ( !frame_slot(&xs[j], at[k]) )
          continue;
        ny = inv_crunch_generate(lines, s, &xs[j], at[k], state, ys, INV_GEN_TREES, &total);
        for ( y = 0; y < ny; ++y )
        {
          const InvGenNode *a = &ys[y].node[ys[y].root];
          InvGenTree v, x;
          if ( a->opcode != 51 || a->left < 0 || a->right < 0 || !inv_gen_meets(&ys[y], a->left, &xs[j], at[k]) || !direct_operand(&ys[y].node[a->right])
               || (ys[y].node[a->right].opcode == 10 && ys[y].node[a->right].value == -1) )
            continue;
          x.count = 0, x.after = -1;
          if ( (x.root = inv_gen_graft(&x, &ys[y], a->right)) < 0 || (x.node[x.root].opcode == 10 && register_store_way(&xs[j], at[k])) )
            continue;
          x.node[x.root].classes &= xs[j].node[at[k]].classes;
          v.count = 0, v.after = -1;
          if ( x.node[x.root].classes && (v.root = replaced(&xs[j], xs[j].root, at[k], &x, &v)) >= 0 )
            inv_gen_keep_after(&v, &xs[j]), inv_gen_put(set, &v);
        }
      }
  }
  free(xs), free(local);
  closed_spills(set, 0, flags);
}

/* The internal functions inst's templates call (the floating-point and long helpers): sds_replace 0046e0ad prints "$N"'s
   text to the next '$' (the called name) and "$J<d>" the stack note of the arguments' bytes, ccm_internal_object_unit
   (DAT_004bdb78, init_backend_tables 00439929) x d, which the callee takes off (".STK -n" with the internal stack
   adjustment, no pop); the result where the rule's left list puts it: a register rule's register (through a
   pass-through rule too), else memory through the destination's address (an argument pushed: its last, the left
   operand's push rule scoring highest at inst's loads); a test's or comparison's rule (34, 64) the condition codes
   (-2); a compound assignment's rule (52-56, 67-71: `d += x`, __added) the destination its left operand too, read
   before the result is written there (in_place).  From the rule tables (rules_by_opcode DAT_004bd260, every opcode's
   list; helper_template), sorted by name (qsort), looked up by bsearch.  O(rules log) once, O(log n) per name */
extern short internal_object_unit_it __asm__("DAT_004bdb78");
typedef struct { char name[40]; int bytes, result, in_place; unsigned int reads; } InstHelper;
static InstHelper inst_helpers[256];
static int inst_helper_count = -1;
static int compare_helper(const void *a, const void *b)
{
  return strcmp(((const InstHelper *)a)->name, ((const InstHelper *)b)->name);
}
/* the registers an operand list's register rules load (its rules' operand lists too): the operands inst loads into
   registers before the call (load 0044d0f0), which the callee reads */
static unsigned int helper_reads(InvRule **list, int depth)
{
  unsigned int m = 0;
  int j;
  for ( j = 0; list && list[j] && depth < 4; ++j )
    if ( list[j]->node_opcode_05 == 10 )
      m |= list[j]->opcode_aux_06 < 16 ? 1u << list[j]->opcode_aux_06 : 0;
    else
      m |= helper_reads(list[j]->left_rules_08, depth + 1) | helper_reads(list[j]->right_rules_0c, depth + 1);
  return m;
}
/* the register a destination list's register rule gives (a pass-through rule's list too), -1 none: memory */
static int helper_result(InvRule **list, int depth)
{
  int j, r;
  for ( j = 0; list && list[j] && depth < 4; ++j )
    if ( list[j]->node_opcode_05 == 10 )
      return list[j]->opcode_aux_06;
    else if ( list[j]->node_opcode_05 == 40 && (r = helper_result(list[j]->left_rules_08, depth + 1)) >= 0 )
      return r;
  return -1;
}
/* (the table built once from every opcode's rules, sorted by name.  O(rules + n log n)) */
static void build_helpers(void)
{
  int op, k, n = 0, j;
  for ( op = 0; op < 98; ++op )
    for ( k = 0; rules_by_opcode[op] && rules_by_opcode[op][k]; ++k )
    {
      const InvRule *rule = rules_by_opcode[op][k];
      const char *t = rule->template_10, *name, *end;
      int digits;
      if ( !t || !(digits = helper_template(t)) || !(name = strstr(t, "$N")) )
        continue;
      name += 2, end = strchr(name, '$');
      if ( !end || end - name <= 0 || end - name >= 40 )
        continue;
      for ( j = 0; j < n && (strncmp(inst_helpers[j].name, name, (unsigned int)(end - name)) || inst_helpers[j].name[end - name]); ++j )
        ;
      if ( j < n || n >= 256 )
        continue;
      memcpy(inst_helpers[n].name, name, (unsigned int)(end - name)), inst_helpers[n].name[end - name] = 0;
      inst_helpers[n].bytes = internal_object_unit_it * digits;
      inst_helpers[n].result = rule->node_opcode_05 == 34 || rule->node_opcode_05 == 64 ? -2 : helper_result(rule->left_rules_08, 0);
      inst_helpers[n].reads = helper_reads(rule->right_rules_0c, 0);
      inst_helpers[n].in_place = (rule->node_opcode_05 >= 52 && rule->node_opcode_05 <= 56) || (rule->node_opcode_05 >= 67 && rule->node_opcode_05 <= 71);
      ++n;
    }
  qsort(inst_helpers, (unsigned int)n, sizeof(InstHelper), compare_helper);
  inst_helper_count = n;
}
int inv_inst_helper(const char *name, int *bytes, int *result)
{
  return inv_inst_helper_reads(name, bytes, result, 0);
}
int inv_inst_helper_reads(const char *name, int *bytes, int *result, unsigned int *reads)
{
  InstHelper key;
  const InstHelper *found;
  if ( inst_helper_count < 0 )
    build_helpers();
  snprintf(key.name, sizeof(key.name), "%s", name);
  if ( !(found = bsearch(&key, inst_helpers, (unsigned int)inst_helper_count, sizeof(InstHelper), compare_helper)) )
    return 0;
  if ( bytes )
    *bytes = found->bytes;
  if ( result )
    *result = found->result;
  if ( reads )
    *reads = found->reads;
  return 1;
}
/* (a compound assignment's helper: its destination's address read as its left operand too.  O(log n)) */
int inv_inst_helper_in_place(const char *name)
{
  InstHelper key;
  const InstHelper *found;
  if ( inst_helper_count < 0 )
    build_helpers();
  snprintf(key.name, sizeof(key.name), "%s", name);
  found = bsearch(&key, inst_helpers, (unsigned int)inst_helper_count, sizeof(InstHelper), compare_helper);
  return found && found->in_place;
}
int inv_inst_helpers_text(char *out, int size)
{
  int k, n = 0;
  if ( inst_helper_count < 0 )
    build_helpers();
  for ( k = 0; k < inst_helper_count && n < size; ++k )
    n += snprintf(out + n, (unsigned int)(size - n), "%s %d %d\n", inst_helpers[k].name, inst_helpers[k].bytes, inst_helpers[k].result);
  return n;
}

/* inst 0044db64 at 647-654 and 790: an assignment operator's node (class 0x84, `x &= c`) whose best left match is its own
   left node (no temporary register: a register the template cannot take, AND.L on An) sets
   replace_assignment_with_register: the left loaded into a register (`MOVE.L A1,D0`), the template on that register
   (`AND.L #-0x1000,D0`), and after it the node becomes ccm_make_register_store(the left, the register), crunched again
   (`MOVE.L D0,A1`).  The generation reads those lines as the store of the operator's value into its own left,
   ASSIGN(X, OP(X, R)); that tree is the operator node itself, OP(X, R) (X a register leaf the same on both sides).  The
   tree changed in place: 1, else 0.  Traced: the original compiler trace
   analysis/phase12/traces/register-store-v1.txt (the recorded example's `add = (T *) ((unsigned long) add & 0xFFFFF000)`,
   crunched to `add &= -4096`).  O(nodes) */
int inv_inst_register_store_fold(InvGenTree *t)
{
  const InvGenNode *r, *v;
  InvGenTree u;
  if ( t->root < 0 || inv_rules_off("inst_register_store") )
    return 0;
  r = &t->node[t->root];
  if ( r->opcode != 51 || r->left < 0 || r->right < 0 || t->node[r->left].opcode != 10 )
    return 0;
  v = &t->node[r->right];
  if ( v->opcode < 0 || v->opcode >= 98 || v->opcode == 51 || !(opcode_class_flags_it[v->opcode] & 0x84) || v->left < 0
       || !inv_gen_same(t, v->left, t, r->left, 0) )
    return 0;
  u.count = 0, u.after = -1;
  if ( (u.root = inv_gen_graft(&u, t, r->right)) < 0 )
    return 0;
  u.node[u.root].classes &= r->classes ? r->classes : u.node[u.root].classes;
  if ( t->after >= 0 )
    u.after = inv_gen_graft(&u, t, t->after);
  inv_gen_copy(t, &u);
  return 1;
}
