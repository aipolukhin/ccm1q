/* The generating chain's shared helpers (phase 12.2 task 7): the preimage trees (InvGenTree) the links give, and their
   sets without repeats.  inv_gen_put merges a preimage into the set's equal one (the rules that printed it aside; the
   root's classes and printed sign united): a pass-through rule's path to a rule of the same node is one preimage.
   Each O(tree size); a set's put O(set size x tree size). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_gen_add(InvGenTree *t, const InvGenNode *n)
{
  if ( t->count >= INV_GEN_NODES )
    return -1;
  t->node[t->count] = *n;
  return t->count++;
}

/* subtree i of `from` copied into t: its new index (-1: full) */
int inv_gen_graft(InvGenTree *t, const InvGenTree *from, int i)
{
  InvGenNode n;
  if ( i < 0 )
    return -1;
  n = from->node[i];
  if ( n.left >= 0 && (n.left = inv_gen_graft(t, from, from->node[i].left)) < 0 )
    return -1;
  if ( n.right >= 0 && (n.right = inv_gen_graft(t, from, from->node[i].right)) < 0 )
    return -1;
  return inv_gen_add(t, &n);
}

int inv_gen_count(const InvGenTree *t, int i)
{
  return i < 0 ? 0 : 1 + inv_gen_count(t, t->node[i].left) + inv_gen_count(t, t->node[i].right);
}

/* two subtrees the same preimage, the rules that printed them aside (root: its classes and sign aside too).  O(nodes) */
int inv_gen_same(const InvGenTree *a, int i, const InvGenTree *b, int j, int root)
{
  const InvGenNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i], y = &b->node[j];
  return x->opcode == y->opcode && x->form == y->form && x->value == y->value && x->value2 == y->value2 && x->flags == y->flags
         && x->reads == y->reads && (root || (x->classes == y->classes && x->sign == y->sign))
         && x->symbol[0] == y->symbol[0] && (!x->symbol[0] || !strcmp(x->symbol, y->symbol))   /* (most nodes name none: no call) */
         && inv_gen_same(a, x->left, b, y->left, 0) && inv_gen_same(a, x->right, b, y->right, 0);
}

/* An assignment's (51) left operand is a read (19) or a register (10): make_assignment 0040f033 at 112-116 refuses any
   other ("invalid left side for assignment", the dialect byte zero), and the backend's own assignments keep that
   (crunch's register load ASSIGN(REG -1, x), ccm_make_register_load 00421496; inst's register store
   ASSIGN(destination, REG), ccm_make_register_store; a spill's frame slot, 19).  So no preimage holds an assignment to
   a push (33: inst at 280 tries the next rule for a pushed left operand of class 0x84; a helper's ASSIGN(D0, 25(x))
   pushes x's address in its own rule, traced: analysis/phase12/traces/stosl-push-v1.txt), a constant, a conversion or
   any other value.  (An assignment operator's left in a normalized node is the loaded value, crunch at 425-521:
   unnormalized maps or drops those.)  O(nodes) */
static int invalid_assignment_left(const InvGenTree *t, int i)
{
  const InvGenNode *n;
  int l;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == 51 && n->left >= 0 )
  {
    l = t->node[n->left].opcode;
    if ( l >= 0 && l != 19 && l != 10 )
      return 1;
  }
  return invalid_assignment_left(t, n->left) || invalid_assignment_left(t, n->right);
}
/* a push (33) as an operand of a value's operator: the front end makes a push only of a call's argument
   (convert_call_argument 0040c4c5 at 149-156, the argument list's node), of a conditional argument's arm as its own
   expression statement (split_argument_sequence 0045a685 at 59-64, bb_aen_blk 00407e21 at 108-113) and inst 0044db64
   lowers an operand in the push context (538-542) where its rule pushes it: no unary or binary operation, read,
   address or conversion takes a push's value.  A preimage holding one under such an operator (a helper's operands'
   split swallowing another operand's PEA: the recorded example's `GC += xcoeffs[i_2] * xv[i_2]`, the PEA of xv[i]'s
   address inside xcoeffs' index) is none (switch gen_push_argument_only).  O(nodes) */
static int misplaced_push(const InvGenTree *t, int i, int parent)
{
  const InvGenNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == 33 && ((parent >= 16 && parent <= 30) || (parent >= 72 && parent <= 91)) && !inv_rules_off("gen_push_argument_only") )
    return 1;
  return misplaced_push(t, n->left, n->opcode) || misplaced_push(t, n->right, n->opcode);
}
/* a tree's bytes up to its nodes' count (the node array past it is no part of the tree).  O(1) */
unsigned int inv_gen_size(const InvGenTree *t)
{
  return (unsigned int)((const char *)&t->node[t->count > 0 ? t->count : 0] - (const char *)t);
}

/* a tree copied up to its nodes' count: the memos' and the sets' copies, a tree's bytes not the array's.  O(nodes) */
void inv_gen_copy(InvGenTree *to, const InvGenTree *from)
{
  memcpy(to, from, inv_gen_size(from));
}

/* trees packed one after another up to their counts (a memo's copy: their bytes, not whole node arrays); blob 0: the
   bytes it takes.  The next packed tree after t: (const char *) t + inv_gen_size(t).  O(nodes) */
unsigned int inv_gen_pack(const InvGenTree *trees, int n, char *blob)
{
  unsigned int at = 0, size;
  int k;
  for ( k = 0; k < n; ++k, at += size )
  {
    size = inv_gen_size(&trees[k]);
    if ( blob )
      memcpy(blob + at, &trees[k], size);
  }
  return at;
}

/* a packed memo's first `max` trees back (inv_gen_pack).  The count.  O(nodes) */
int inv_gen_unpack(const char *blob, int n, InvGenTree *out, int max)
{
  int k;
  for ( k = 0; k < n && k < max; ++k, blob += inv_gen_size(&out[k - 1]) )
    inv_gen_copy(&out[k], (const InvGenTree *)blob);
  return k;
}

static int narrowing_read_conversion(const InvGenTree *t, int i);
/* a subtree's key for inv_gen_put: the fields inv_gen_same compares (the tree's root's classes, sign and reads aside: a
   set's root has them merged and marked in place, and the after subtree may hold it), so the trees it merges have one
   key.  O(nodes) */
static unsigned int put_key(const InvGenTree *t, int i)
{
  const InvGenNode *n;
  unsigned int h;
  const char *c;
  if ( i < 0 )
    return 0x9e3779b9u;
  n = &t->node[i];
  h = (((unsigned int)n->opcode * 31u + (unsigned int)n->form) * 131u + (unsigned int)n->value) * 7u + (unsigned int)n->value2 * 17u
      + (unsigned int)n->flags * 257u;
  if ( i != t->root )
    h = h * 33u + n->classes * 3u + (unsigned int)n->sign * 5u + (unsigned int)n->reads * 11u;
  for ( c = n->symbol; *c; ++c )
    h = h * 33u + (unsigned char)*c;
  return h * 1000003u ^ put_key(t, n->left) * 17u ^ put_key(t, n->right) * 257u;
}
/* a tree's whole key: its root's and its after subtree's.  O(nodes) */
static unsigned int put_tree_key(const InvGenTree *t)
{
  return put_key(t, t->root) * 31u ^ (t->after < 0 ? 0x7f4a7c15u : put_key(t, t->after));
}
/* the set's trees from k written in place (a move down over dropped ones, an insertion): their keys taken again at the
   next put.  O(1) */
void inv_gen_changed(InvGenSet *s, int k)
{
  if ( s->keyed > k )
    s->keyed = k;
}
/* a tree into a set: merged into an equal one's classes, else kept (a full set counts it dropped).  The set's trees'
   keys (put_tree_key) kept beside them: a tree is compared (inv_gen_same) with those of its key alone.  O(set + nodes)
   a put, a tree's key computed once */
void inv_gen_put(InvGenSet *s, const InvGenTree *t)
{
  int k;
  unsigned int key;
  if ( invalid_assignment_left(t, t->root) || narrowing_read_conversion(t, t->root) || misplaced_push(t, t->root, -1) )
    return;
  if ( s->seen != s->count || s->keyed < 0 || s->keyed > s->count )
    s->keyed = 0;   /* (the count changed elsewhere: a set emptied or cut) */
  for ( ; s->keyed < s->count; ++s->keyed )
    s->key[s->keyed] = put_tree_key(&s->tree[s->keyed]);
  key = put_tree_key(t);
  for ( k = 0; k < s->count; ++k )
  {
    InvGenTree *u = &s->tree[k];
    if ( s->key[k] == key && inv_gen_same(u, u->root, t, t->root, 1) && (u->after < 0) == (t->after < 0)
         && (u->after < 0 || inv_gen_same(u, u->after, t, t->after, 0)) )
    {
      u->node[u->root].classes |= t->node[t->root].classes;
      if ( u->node[u->root].sign != t->node[t->root].sign )
        u->node[u->root].sign = -1;   /* (printed alike either way) */
      s->seen = s->count;
      return;
    }
  }
  ++s->total;
  if ( s->count < INV_GEN_TREES )
    s->key[s->count] = key, inv_gen_copy(&s->tree[s->count++], t), s->keyed = s->count;
  else
    ++inv_gen_dropped;
  s->seen = s->count;
}

/* a preimage tree as text (diagnostics): (opcode:classes value children) */
/* two subtrees ordered by inv_gen_tree_text's fields (opcode, classes, a register's or constant's form and value, a
   symbol and its offset, the reads mark, the children): 0 when their texts are equal, without printing them (a memo's
   key compare).  O(nodes) */
int inv_gen_order(const InvGenTree *a, int i, const InvGenTree *b, int j)
{
  const InvGenNode *x, *y;
  int c, fx, fy;
  if ( i < 0 || j < 0 )
    return (i >= 0) - (j >= 0);
  x = &a->node[i], y = &b->node[j];
  if ( x->opcode != y->opcode || x->classes != y->classes )
    return x->opcode != y->opcode ? (x->opcode < y->opcode ? -1 : 1) : (x->classes < y->classes ? -1 : 1);
  fx = x->form ? x->form : ' ', fy = y->form ? y->form : ' ';
  if ( (x->opcode == 10 || x->opcode == 8 || fx == 'S' || fy == 'S') && (fx != fy || x->value != y->value) )
    return fx != fy ? fx - fy : (x->value < y->value ? -1 : 1);   /* (a string literal's symbol: its image address) */
  if ( (c = strcmp(x->symbol, y->symbol)) || (x->symbol[0] && x->value2 != y->value2) )
    return c ? c : (x->value2 < y->value2 ? -1 : 1);
  if ( x->reads != y->reads )
    return x->reads - y->reads;
  return (c = inv_gen_order(a, x->left, b, y->left)) ? c : inv_gen_order(a, x->right, b, y->right);
}

/* (the text: a string literal's symbol its form and address too.  O(nodes)) */
int inv_gen_tree_text(const InvGenTree *t, int i, char *out, int size)
{
  const InvGenNode *n;
  int m;
  if ( i < 0 || size < 48 )
    return 0;
  n = &t->node[i];
  m = snprintf(out, (unsigned int)size, "(%d:%x", n->opcode, n->classes);
  if ( n->opcode == 10 || n->opcode == 8 || n->form == 'S' )
    m += snprintf(out + m, (unsigned int)(size - m), " %c%d", n->form ? n->form : ' ', n->value);
  if ( n->symbol[0] )
    m += snprintf(out + m, (unsigned int)(size - m), " _%s+%d", n->symbol, n->value2);
  if ( n->reads )
    m += snprintf(out + m, (unsigned int)(size - m), " v%d", n->reads);
  m += inv_gen_tree_text(t, n->left, out + m, size - m - 2);
  m += inv_gen_tree_text(t, n->right, out + m, size - m - 2);
  out[m++] = ')', out[m] = 0;
  return m;
}

/* a parse's operand segments of `directive` ($l or $r): each use's region and quoting; a displacement-edited use's
   text unedited (inv_ccm_edit_displacement); an address edit open (another use gives the text); a region's
   repetitions once (link 1 has them the same) */
int inv_gen_operand_segments(const InvTemplatePart *parts, const char *const *bases, int count, int directive, InvGenSegment *seg, int max,
                             char (*scratch)[INV_LINE])
{
  int q, n = 0, uses = 0, j;
  for ( q = 0; q < count; ++q )
  {
    const InvTemplatePart *part = &parts[q];
    InvGenSegment s;
    if ( part->directive != directive )
      continue;
    s.text = bases[q] + part->at, s.length = part->length, s.region = part->extra, s.seen = uses++ > 0;
    if ( part->form == 'e' )
    {
      if ( part->length >= INV_LINE || n >= max )
        continue;
      memcpy(scratch[n], s.text, (unsigned int)part->length), scratch[n][part->length] = 0;
      if ( !part->value || (s.length = inv_lines_undo_displacement(part->value, scratch[n], part->length)) < 0 )
        continue;   /* (an address edit, or no text that edits so: open) */
      s.text = scratch[n];
    }
    for ( j = 0; j < n && seg[j].region != s.region; ++j )
      ;
    if ( j == n && n < max )
      seg[n++] = s;
  }
  return n;
}

/* a tree of kinds (InvTree: the reuse list's values, inv_inst_tree_of_node) as a preimage tree: each node's class its
   kind's (inv_inst_kind_class), a symbol its entry's printed name (an image's string literal its address, form 'S');
   -1 when a node's class is not known.  O(nodes x log literals) */
int inv_gen_from_tree(const InvTree *t, int i, InvGenTree *out)
{
  const InvTreeNode *n;
  InvGenNode g;
  int c;
  unsigned int literal;
  if ( i < 0 )
    return -1;
  n = &t->node[i];
  memset(&g, 0, sizeof(g));
  g.opcode = n->opcode, g.value = n->value, g.value2 = n->value2, g.flags = n->flags & 0xffff, g.sign = -1, g.form = '0';
  g.left = g.right = -1;
  if ( (c = inv_inst_kind_class(n->kind)) < 0 || c > 31 )
    return -1;
  g.classes = 1u << c;
  if ( (n->opcode == OP_SYMBOL || n->opcode == OP_SYMBOL_PCREL) && (literal = inv_parse_postfix_expression_string_address((unsigned int)n->value)) )
    g.form = 'S', g.value = (int)literal;   /* (an image's string literal's label: its address, inv_parse_postfix_expression_string_symbol's) */
  else if ( n->opcode == OP_SYMBOL || n->opcode == OP_SYMBOL_PCREL )
  {
    const char *name = inv_ccm_symbol_text_name(n->value);
    if ( !name || strlen(name) >= sizeof(g.symbol) )
      return -1;
    strcpy(g.symbol, name);
  }
  if ( n->left >= 0 && (g.left = inv_gen_from_tree(t, n->left, out)) < 0 )
    return -1;
  if ( n->right >= 0 && (g.right = inv_gen_from_tree(t, n->right, out)) < 0 )
    return -1;
  return inv_gen_add(out, &g);
}

/* the copy `to` of a tree takes the original's after form (a copy of its nodes) */
void inv_gen_keep_after(InvGenTree *to, const InvGenTree *from)
{
  to->after = from->after >= 0 ? inv_gen_graft(to, from, from->after) : -1;
}

/* two subtrees that can be the same node: the same shape and values, their classes meeting (one link's view of a node
   against another's) */
int inv_gen_meets(const InvGenTree *a, int i, const InvGenTree *b, int j)
{
  const InvGenNode *x, *y;
  if ( i < 0 || j < 0 )
    return i < 0 && j < 0;
  x = &a->node[i], y = &b->node[j];
  if ( x->opcode == -1 || y->opcode == -1 )
    return (x->classes & y->classes) != 0;   /* (an open node: any subtree) */
  return x->opcode == y->opcode && x->value == y->value && x->value2 == y->value2 && (x->flags & 8) == (y->flags & 8) && (x->classes & y->classes)
         && !strcmp(x->symbol, y->symbol) && inv_gen_meets(a, x->left, b, y->left) && inv_gen_meets(a, x->right, b, y->right);
}

/* a subtree's hash (its shape and values; classes aside): the memo's key part */
unsigned int inv_gen_hash(const InvGenTree *t, int i)
{
  const InvGenNode *n;
  unsigned int h;
  const char *c;
  if ( i < 0 )
    return 0x9e3779b9u;
  n = &t->node[i];
  h = (unsigned int)n->opcode * 31u + (unsigned int)n->value * 131u + (unsigned int)n->value2 * 7u;
  for ( c = n->symbol; *c; ++c )
    h = h * 33u + (unsigned char)*c;
  return h * 1000003u ^ inv_gen_hash(t, n->left) * 17u ^ inv_gen_hash(t, n->right) * 257u;
}

/* reads_volatile 00485fd4's walk from a node of `opcode`: its operand (`right` the right one) visited unless the node is
   a leaf (class flag 0x10: its own qualifiers only) or, the right one, of class flag 0x20.  O(1) */
extern unsigned char opcode_class_flags_gen[98] __asm__("DAT_004bd5a0");
int inv_gen_reads_visible(int opcode, int right)
{
  if ( opcode < 0 || opcode >= 98 || (opcode_class_flags_gen[opcode] & 0x10) )
    return 0;
  return !right || !(opcode_class_flags_gen[opcode] & 0x20);
}

/* a preimage's rule mode on its tree of kinds (inv_gen_to_tree, the live test's): reads_volatile 00485fd4's tests on
   the kinds' types (header_is_pointer 00485bb3, ispvol 00485f64, ccm_qualifier_test 00485dc3).  reads 2 (crunch ran
   the node in rule mode 1): a volatile read the walk finds, else the first read (19, pre-order over the walk) through a
   plain pointer kind (INV_POINTER | basic: a constant's cast, no declaration) made a read through a pointer to volatile
   (its address's kind and its own |0x80): reads_volatile tells only that one exists, not which (the position open:
   the first); reads 1 (mode 0 kept): none found.  0 the tree so, -1 not (a declaration's type says otherwise).
   O(nodes) */
extern int __cdecl header_is_pointer_gen(const void *header) __asm__("FUN_00485bb3");
extern int __cdecl ispvol_gen(const void *header) __asm__("FUN_00485f64");
extern int __cdecl qualifier_test_gen(const void *header, int qualifier_mask, int kind_mask) __asm__("FUN_00485dc3");
static int kinds_read_volatile(const InvTree *t, int i)
{
  const InvTreeNode *n;
  InvType own;
  int f;
  if ( i < 0 )
    return 0;
  n = &t->node[i], own = *inv_inst_kind_type(n->kind), f = n->opcode >= 0 && n->opcode < 98 ? opcode_class_flags_gen[n->opcode] : 0;
  if ( n->opcode == 19 && n->left >= 0 )
  {
    InvType pointed = *inv_inst_kind_type(t->node[n->left].kind);
    if ( header_is_pointer_gen(&pointed) ? ispvol_gen(&pointed) : qualifier_test_gen(&own, 128, 2) )
      return 1;
  }
  if ( f & 0x10 )
    return qualifier_test_gen(&own, 128, 2);
  if ( kinds_read_volatile(t, n->left) || (!(f & 0x20) && kinds_read_volatile(t, n->right)) )
    return 1;
  return qualifier_test_gen(&own, 128, 2);
}
static int first_cast_read(const InvTree *t, int i)
{
  const InvTreeNode *n;
  int f, r;
  if ( i < 0 )
    return -1;
  n = &t->node[i], f = n->opcode >= 0 && n->opcode < 98 ? opcode_class_flags_gen[n->opcode] : 0;
  if ( n->opcode == 19 && n->left >= 0 && (t->node[n->left].kind & ~0xff) == INV_POINTER )
    return i;
  if ( f & 0x10 )
    return -1;
  if ( (r = first_cast_read(t, n->left)) >= 0 )
    return r;
  return f & 0x20 ? -1 : first_cast_read(t, n->right);
}
int inv_gen_reads_realize(InvTree *t, int x, int reads)
{
  int r;
  if ( !reads )
    return 0;
  if ( kinds_read_volatile(t, x) )
    return reads == 2 ? 0 : -1;
  if ( reads == 1 )
    return 0;
  if ( (r = first_cast_read(t, x)) < 0 )
    return -1;
  t->node[t->node[r].left].kind |= 0x80;
  if ( !(t->node[r].kind & ~0xff) )
    t->node[r].kind |= 0x80;
  return 0;
}

/* the generations nested in one outermost call (any link's): the memos of line parts live while it runs */
int inv_gen_depth;
long inv_gen_ab_cuts[INV_GEN_AB_KINDS], inv_gen_dropped;
long inv_gen_calls[8];
void inv_gen_enter(void)
{
  if ( !inv_gen_depth++ )
    inv_crunch_generate_reset(), inv_inst_generate_reset(), inv_load_generate_reset();
}
void inv_gen_leave(void)
{
  --inv_gen_depth;
}

/* a preimage tree as a tree of kinds (InvTree, for repl_auto and the printer): a register leaf a declaration homes
   (inv_gen_homes) its declared type's kind, one holding opt_freq's temporary load its value's; a symbol a pointer to its entry's type; another node the representative
   kind of its lowest class with a kind (inst's representatives: int, char, short, their unsigned, a pointer; the
   class in the process, backend_type_class on the kind's type: no child), a constant's printed sign respected; a
   constant's value by its form; -1 for an open or pending node, a float part, a class with no representative.  The
   declared types then refine it (the core's declared_representatives).  O(nodes) */
extern int __cdecl backend_type_class_to_tree(const InvType *type) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes_gen(unsigned int type_class) __asm__("FUN_004863f0");
extern int __cdecl header_is_function_gen(const InvType *type_header) __asm__("FUN_00485c39");
extern void __cdecl base_step_gen(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
static int rep_kinds[2][32], reps_built;
static void build_reps(void)
{
  /* (the basic kinds 6 float and 7 double: their classes' types, of no signedness) */
  static const int representatives[] = {4, 0x24, 2, 0x22, 3, 0x23, INV_POINTER | 4, 5, 0x25, 6, 7};
  int k;
  for ( k = 0; k < 32; ++k )
    rep_kinds[0][k] = rep_kinds[1][k] = -1;
  for ( k = 0; k < (int)(sizeof(representatives) / sizeof(representatives[0])); ++k )
  {
    const InvType *type = inv_inst_kind_type(representatives[k]);
    int c = type ? backend_type_class_to_tree(type) : -1, sign = !(representatives[k] & (0x20 | INV_POINTER));
    if ( c < 0 || c > 31 )
      continue;
    if ( rep_kinds[sign][c] < 0 )
      rep_kinds[sign][c] = representatives[k];
    if ( rep_kinds[!sign][c] < 0 && (representatives[k] == (INV_POINTER | 4) || representatives[k] == 6 || representatives[k] == 7) )
      rep_kinds[!sign][c] = representatives[k];
  }
  reps_built = 1;
}
static int rep_kind(unsigned int classes, int sign)
{
  int c, s;
  if ( !reps_built )
    build_reps();
  for ( c = 0; c < 32; ++c )
    if ( classes & 1u << c )
      for ( s = 0; s < 2; ++s )
        if ( (sign < 0 || s == sign) && rep_kinds[s][c] >= 0 )
          return rep_kinds[s][c];
  return -1;
}
/* (the widest and narrowest sizes of `classes`' integer and pointer classes (their representatives' kinds), none
   floating: 1, else 0.  O(classes)) */
static int integer_sizes(unsigned int classes, int *widest, int *narrowest)
{
  int c, size;
  if ( !reps_built )
    build_reps();
  *widest = 0, *narrowest = 99;
  for ( c = 0; c < 32; ++c )
    if ( classes & 1u << c )
    {
      int k = rep_kinds[0][c] >= 0 ? rep_kinds[0][c] : rep_kinds[1][c];
      if ( k == 6 || k == 7 )
        return 0;   /* (a floating class) */
      if ( k < 0 )
        continue;   /* (no type of the class a kind has: none to read) */
      size = class_size_bytes_gen((unsigned int)c);
      *widest = size > *widest ? size : *widest, *narrowest = size < *narrowest ? size : *narrowest;
    }
  return *widest > 0;
}
/* a conversion to a narrower integer of a memory read (or of a wider integer's conversion: below) at or below node i:
   every class it may have narrower than every class the read may have, none floating.  backend_convert_expression_type 00489c3c at 393-407 makes such a conversion the
   read of the low part in place (narrowed_read takes those reads back), so no source has it over the full read; the
   helper's empty conversions (__sltod's long operand: pending_shapes' conversions loaded with the read) gave `(double)
   (signed char) (short) L[i]` ahead of the statement's set being cut (INV_GEN_TREES).  Traced: the original compiler trace
   read_conversion.c, analysis/phase12/traces/read-conversion-v1.txt.  1, else 0.  O(nodes x classes) */
static int narrowing_read_conversion_under(const InvGenTree *t, int i, int parent);
static int narrowing_read_conversion(const InvGenTree *t, int i)
{
  return narrowing_read_conversion_under(t, i, -1);
}
/* (an operation backend_convert_expression_type 00489c3c narrows by its operands (at 366-388: 0x10, 0x11, 0x48, 0x4A,
   0x52-0x55), whose integer promotion of a read it retypes to the narrow class over the full read (case 0x19 at 410-435:
   the converted operand no narrower, the conversion of the read itself, no low part): `drift_start_rtc.bcd_year =
   HGparam.DriftYear - 2000` is ADD.B #0x30 on MOVE.W of the word (the recorded example).  So the conversion of a read
   under such an operation is the source's; at a part's root its parent is not known yet (the whole tree is checked
   again where it is put: gen_narrowed_promotion_operand).  Traced: the original compiler trace
   analysis/phase12/traces/narrow-sub-v1.txt.  O(1)) */
static int narrowing_distributor(int opcode)
{
  /* (and their forms crunch normalizes them to, backend_normalized_opcodes: 28, 29, 52, 54, 68-71) */
  return opcode == 16 || opcode == 17 || opcode == 72 || opcode == 74 || (opcode >= 82 && opcode <= 85) || opcode == 28 || opcode == 29
         || opcode == 52 || opcode == 54 || (opcode >= 68 && opcode <= 71);
}
/* (the operation at p narrowed to `width` bytes or less: backend_convert_expression_type distributes a narrowing to the
   operands of the operation it narrows (366-388), the operation then of the narrow class; a wider one (a pointer's sum)
   no such distribution.  O(classes)) */
static int narrowed_operation(const InvGenTree *t, int p, int width)
{
  int wide, narrow;
  return integer_sizes(t->node[p].classes, &wide, &narrow) && wide <= width;
}
/* (a part's root: its parent the place crunch_part generates it for (inv_gen_part_parent_*, the caller's after tree),
   that operation one of the narrowed distributors no wider than `width`: a part's conversion of a read admitted there
   alone, no other part's set filled with them; a load's operand (-2: load_slot's place) of the classes its pending rule
   takes; a part of no known place none.  O(classes)) */
int inv_gen_part_parent_opcode = -1;
unsigned int inv_gen_part_parent_classes;
static int part_under_narrowed(int width, unsigned int classes)
{
  int wide, narrow;
  if ( inv_gen_part_parent_opcode == -2 )
    return (classes & inv_gen_part_parent_classes) != 0;   /* (a load's operand: the classes the pending rule takes) */
  return inv_gen_part_parent_opcode >= 0 && narrowing_distributor(inv_gen_part_parent_opcode)
         && integer_sizes(inv_gen_part_parent_classes, &wide, &narrow) && wide <= width;
}
/* (narrowing_read_conversion with the node's parent, -1 at the tree's root.  O(nodes x classes)) */
static int narrowing_read_conversion_under(const InvGenTree *t, int i, int parent)
{
  const InvGenNode *n;
  int own_wide, own_narrow, read_wide, read_narrow;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_CONVERT && n->left >= 0 && t->node[n->left].opcode == 19 && !inv_rules_off("gen_narrowing_read_conversion")
       && integer_sizes(n->classes, &own_wide, &own_narrow) && integer_sizes(t->node[n->left].classes, &read_wide, &read_narrow)
       && own_wide < read_narrow
       && ((parent >= 0 && !(narrowing_distributor(t->node[parent].opcode) && narrowed_operation(t, parent, own_wide)))
           || (parent < 0 && (i != t->root || !part_under_narrowed(own_wide, n->classes))) || inv_rules_off("gen_narrowed_promotion_operand")) )
    return 1;
  if ( n->opcode == OP_CONVERT && n->left >= 0 && t->node[n->left].opcode == OP_CONVERT && !inv_rules_off("gen_narrowing_conversion_chain")
       && integer_sizes(n->classes, &own_wide, &own_narrow) && integer_sizes(t->node[n->left].classes, &read_wide, &read_narrow)
       && own_wide <= read_narrow )
    return 1;   /* (an integer conversion, not wider, of an integer conversion: 00489c3c at 410-435 (case 0x19) retypes the
                   conversion in place or converts its operand instead (a same size's conversion retyped in place,
                   types_compatible), never stacking them; the generation's empty conversions (no code) recur, `(unsigned
                   short) (short) (unsigned short) XSize`, and filled a statement's set (the recorded example's half-width product).
                   Traced: the original compiler trace integer forms) */
  return narrowing_read_conversion_under(t, n->left, i) || narrowing_read_conversion_under(t, n->right, i);
}
/* the classes types_compatible 00489a91 lets a value of `classes` have: its own, and those of the same size when both are
   integers or one is a pointer (the classes with an integer or pointer representative).  O(classes^2) */
static int integer_or_pointer_class(int c)
{
  int k = rep_kinds[0][c] >= 0 ? rep_kinds[0][c] : rep_kinds[1][c];
  return k >= 0 && k != 6 && k != 7;   /* (a floating class: no integer's) */
}
static unsigned int compatible_classes(unsigned int classes)
{
  unsigned int out = classes;
  int c, d;
  if ( !reps_built )
    build_reps();
  for ( c = 0; c < 32; ++c )
    if ( (classes & 1u << c) && integer_or_pointer_class(c) )
      for ( d = 0; d < 32; ++d )
        if ( integer_or_pointer_class(d) && class_size_bytes_gen((unsigned int)d) == class_size_bytes_gen((unsigned int)c) )
          out |= 1u << d;
  return out;
}
/* (the integer classes narrower than class c: a register's low part.  O(32)) */
static unsigned int narrower_integer_classes(int c)
{
  unsigned int out = 0;
  int d, size = class_size_bytes_gen((unsigned int)c);
  if ( !reps_built )
    build_reps();
  for ( d = 0; d < 32; ++d )
    if ( integer_or_pointer_class(d) && class_size_bytes_gen((unsigned int)d) > 0 && class_size_bytes_gen((unsigned int)d) < size )
      out |= 1u << d;
  return out;
}
/* a call in a subtree (CALL 31, an argument sequence 48): expressions_equal 00484919 compares them by their +0x24 word,
   one per call, so no node of a later statement equals a value holding one */
static int has_call(const InvTree *t, int i)
{
  return i >= 0 && (t->node[i].opcode == 31 || t->node[i].opcode == 48 || has_call(t, t->node[i].left) || has_call(t, t->node[i].right));
}
int inv_gen_reused_value(int r, unsigned int classes, InvGenTree *out)
{
  InvGenNode c;
  int x;
  unsigned int fits;
  out->count = 0, out->after = -1;
  if ( r < 0 || r >= 24 || !inv_codexp_cached_set[r] || has_call(&inv_codexp_cached[r], inv_codexp_cached[r].root)
       || (x = inv_gen_from_tree(&inv_codexp_cached[r], inv_codexp_cached[r].root, out)) < 0 )
    return out->root = -1;
  if ( !classes )
    return out->root = x;
  /* (the node replaced had the place's type, one compatible with the value's: ccm_same_expression's types_compatible at
     its root; a register value retyped so in place, another a conversion) */
  if ( (fits = compatible_classes(out->node[x].classes) & classes) )
  {
    if ( out->node[x].opcode == 10 )
      out->node[x].classes = fits;
    return out->root = x;
  }
  memset(&c, 0, sizeof(c));
  c.opcode = 25, c.classes = classes, c.sign = -1, c.left = x, c.right = -1;
  return out->root = inv_gen_add(out, &c);
}
/* a node naming a global's address: the symbol (12, 13), or a register opt_freq loaded with it (the TEMP note,
   inv_gen_homes: alloc_expression 00403754's load of a frequent address, repl_auto puts the symbol back); the symbol
   node, 0 another.  O(1) */
static const InvTreeNode *symbol_node(const InvTree *t, int i)
{
  const InvTreeNode *a = &t->node[i];
  if ( a->opcode == 12 || a->opcode == 13 )
    return a;
  if ( a->opcode == 10 && inv_gen_homes && a->value >= 0 && a->value < 16 && inv_gen_homes->temp[a->value]
       && inv_gen_homes->temp_value[a->value].root >= 0 && !inv_gen_homes->reg[a->value] )
  {
    /* (a register a variable's home names reads as the variable, inv_repl_auto_temporaries': owners rule 10's
       substituted local over the cached constant) */
    const InvTree *v = &inv_gen_homes->temp_value[a->value];
    if ( v->node[v->root].opcode == 12 || v->node[v->root].opcode == 13 )
      return &v->node[v->root];
  }
  return 0;
}
/* a global's address with constant offsets (a symbol or a register holding one, or sums of one and constants: a
   member's address, parse_postfix_expression 0043e553): the base node (symbol_node names its symbol), the constants'
   sum into *offset; -1 another.  O(the sum's nodes) */
static int symbol_base(const InvTree *t, int i, int *offset)
{
  const InvTreeNode *a;
  int s;
  if ( i < 0 )
    return -1;
  a = &t->node[i];
  if ( symbol_node(t, i) )
    return i;
  if ( a->opcode != 72 || a->left < 0 || a->right < 0 )
    return -1;
  if ( t->node[a->right].opcode == 8 && !(t->node[a->right].flags & 8) && (s = symbol_base(t, a->left, offset)) >= 0 )
    return *offset += t->node[a->right].value, s;
  if ( t->node[a->left].opcode == 8 && !(t->node[a->left].flags & 8) && (s = symbol_base(t, a->right, offset)) >= 0 )
    return *offset += t->node[a->left].value, s;
  return -1;
}
static const InvGenLiteral *gen_literals;
static int gen_literal_count;
void inv_gen_literals_set(const InvGenLiteral *sorted, int count)
{
  gen_literals = sorted, gen_literal_count = count;
}
static int by_literal_address(const void *a, const void *b)
{
  unsigned int x = ((const InvGenLiteral *)a)->address, y = ((const InvGenLiteral *)b)->address;
  return x < y ? -1 : x > y;
}
/* the words at an address the image gives (bsearch: O(log n)) */
int inv_gen_literal_words(unsigned int address, unsigned int words[2])
{
  InvGenLiteral key;
  const InvGenLiteral *hit;
  key.address = address;
  if ( !gen_literals || !(hit = bsearch(&key, gen_literals, (unsigned int)gen_literal_count, sizeof(InvGenLiteral), by_literal_address)) )
    return 0;
  words[0] = hit->words[0], words[1] = hit->words[1];
  return 1;
}

static const InvGenString *gen_strings;
static int gen_string_count;
/* Registration ends the previous table's symbol lifetime. O(cached symbols) time, O(tree height) stack. */
void inv_gen_strings_set(const InvGenString *sorted, int count)
{
  inv_parse_postfix_expression_reset_string_symbols();
  gen_strings = count > 0 ? sorted : 0;
  gen_string_count = gen_strings ? count : 0;
}
static int by_string_address(const void *a, const void *b)
{
  unsigned int x = ((const InvGenString *)a)->address, y = ((const InvGenString *)b)->address;
  return x < y ? -1 : x > y;
}
/* the image's string literal at an address (the STRING rows; bsearch: O(log n)), 0 none */
const InvGenString *inv_gen_string_at(unsigned int address)
{
  InvGenString key;
  key.address = address;
  return gen_strings ? bsearch(&key, gen_strings, (unsigned int)gen_string_count, sizeof(InvGenString), by_string_address) : 0;
}

static const unsigned char *gen_image;
static unsigned int gen_image_base, gen_image_size, gen_area_lo, gen_area_hi;
static void *gen_image_strings;
/* Registration invalidates borrowed views and their symbols. O(cached strings + symbols) time, O(tree height) stack. */
void inv_gen_strings_image(const unsigned char *bytes, unsigned int base, unsigned int size, unsigned int lo, unsigned int hi)
{
  inv_parse_postfix_expression_reset_string_symbols();
  if ( gen_image_strings )
  {
    tdestroy(gen_image_strings, free);
    gen_image_strings = 0;
  }
  gen_image = bytes, gen_image_base = base, gen_image_size = size, gen_area_lo = lo, gen_area_hi = hi;
}
/* a literal of the image's string area at an address (inv_gen_strings_image's): made once per address (a tsearch
   cache), its characters the image's to the terminating zero.  O(log n + the literal) */
const InvGenString *inv_gen_string_in_image(unsigned int address)
{
  InvGenString key, *made, **found;
  const unsigned char *terminator;
  unsigned int at, limit;
  if ( !gen_image || inv_rules_off("gen_string_literal") || address < gen_area_lo || address >= gen_area_hi || address < gen_image_base
       || address - gen_image_base >= gen_image_size )
    return 0;
  at = address - gen_image_base;
  if ( address != gen_area_lo
       && (!at || (gen_image[at - 1] && !(at >= 2 && !(address & 1) && gen_image[at - 1] == 0x4E && !gen_image[at - 2]))) )
    return 0;
  key.address = address;
  if ( (found = tfind(&key, &gen_image_strings, by_string_address)) )
    return *found;
  limit = gen_area_hi - gen_image_base;
  if ( limit > gen_image_size )
    limit = gen_image_size;
  terminator = memchr(gen_image + at, 0, limit - at);
  if ( !terminator || !(made = calloc(1, sizeof(InvGenString))) )
    return 0;
  made->address = address, made->length = (int)(terminator - (gen_image + at)), made->bytes = gen_image + at;
  if ( !tsearch(made, &gen_image_strings, by_string_address) )
  {
    free(made);
    return 0;
  }
  return made;
}

/* a kind's floating type: 6 float, 7 double (its class 8 or 9, a qualified one too), else 0.  O(1) */
static int floating_of(int kind)
{
  int c = inv_inst_kind_class(kind);
  return c == 8 ? 6 : c == 9 ? 7 : 0;
}

/* a floating operand typed float under a double operation retyped double, as make_binary_converted 0040c8a4 (lines
   19-22) typed it: a literal whose words both classes read, a read through a register or a register plus a constant
   (a frame slot, an address opt_freq loaded) whose kind gives no floating pointee (make_indirection's type its
   address's pointee: none declared, its kind the classes' representative), and an operation of them, its
   operands so in turn; 1 when the subtree is a double's so, else 0 (the caller drops the preimage; a node retyped
   before a refusal below it stays so, the preimage dropped anyway).  O(the subtree's nodes) */
static int floating_double(const InvGenTree *g, int gi, InvTree *t, int ti)
{
  const InvGenNode *n = &g->node[gi];
  InvTreeNode *x = &t->node[ti];
  if ( floating_of(x->kind) == 7 )
    return 1;
  if ( floating_of(x->kind) != 6 || x->opcode != n->opcode || !(n->classes & 1u << 9) )
    return 0;
  if ( n->opcode == 8 && (n->form == 'L' || n->form == 'f') )
  {
    x->kind = 7, x->value2 = n->value2;
    return 1;
  }
  if ( n->opcode == 19 )
  {
    /* (a register's address or a register plus a constant no home declares: not a register variable's, not a value
       opt_freq loaded (the TEMP note), not a frame variable's (inv_repl_auto_homes_frame); the address's kind a cast
       the read gave it, retyped with it) */
    InvTreeNode *a = x->left >= 0 ? &t->node[x->left] : 0, *base;
    int entry, into;
    base = a && a->opcode == OP_ADD && a->left >= 0 && a->right >= 0 && t->node[a->right].opcode == 8 ? &t->node[a->left] : a;
    if ( !base || base->opcode != 10 || base->value < 0 || base->value >= 16 )
      return base && base->opcode == 10 && base->value < 0 ? (x->kind = 7, 1) : 0;   /* (an unassigned register: no home) */
    if ( inv_gen_homes && (inv_gen_homes->reg[base->value] > 0x1000 || inv_gen_homes->temp[base->value]) )
      return 0;
    if ( inv_gen_homes && base != a && (t->node[a->right].flags & 8) && inv_repl_auto_homes_frame(inv_gen_homes, t->node[a->right].value, &entry, &into) )
      return 0;
    if ( a->kind == (INV_POINTER | 6) )
      a->kind = INV_POINTER | 7;
    if ( base != a && base->kind == (INV_POINTER | 6) )
      base->kind = INV_POINTER | 7;
    x->kind = 7;
    return 1;
  }
  if ( n->opcode >= OP_ADD && n->opcode <= OP_DIV && n->left >= 0 && n->right >= 0 && x->left >= 0 && x->right >= 0 )
  {
    int side[2] = {x->left, x->right}, gside[2] = {n->left, n->right}, q;
    for ( q = 0; q < 2; ++q )
      if ( !floating_double(g, gside[q], t, side[q]) )
        return 0;
    x->kind = 7;
    return 1;
  }
  if ( n->opcode == OP_NEG && n->left >= 0 && x->left >= 0 && floating_double(g, n->left, t, x->left) )
    return x->kind = 7, 1;   /* (unary minus: its operand's type, make_negate) */
  return 0;
}

/* the integer scalar of `size` bytes an address names in the tree: a global's member or element (symbol_base, the
   entry's type at the offset), a structure's member through a pointer plus a constant; its kind, -1 none.  O(the
   address's nodes) */
static int scalar_kind_at(const InvTree *t, int address, int size)
{
  const InvTreeNode *a = &t->node[address];
  int offset = 0, base = symbol_base(t, address, &offset), pk, k;
  const InvType *type = 0;
  InvType scalar;
  if ( base >= 0 )
    type = (const InvType *)(symbol_node(t, base)->value + 24), offset += symbol_node(t, base)->value2;
  else if ( a->opcode == OP_ADD && a->left >= 0 && a->right >= 0 )
  {
    int c = t->node[a->left].opcode == 8 ? a->left : a->right, b = c == a->left ? a->right : a->left;
    if ( t->node[c].opcode == 8 && !(t->node[c].flags & 8) && (pk = inv_inst_pointee_kind(t->node[b].kind)) >= 0
         && inv_inst_kind_class(pk) == 19 )
      type = inv_inst_kind_type(pk), offset = t->node[c].value;
  }
  if ( !type || !inv_parse_operator_c_scalar_at(type, offset, size, &scalar) || scalar.derivation_count
       || (k = inv_inst_type_kind(&scalar)) < 0 || (k & 0x0f) < 2 || (k & 0x0f) > 5 )
    return -1;
  return k;
}

/* a narrowed read taken back: backend_convert_expression_type 00489c3c (lines 393-407) converts a memory read to a
   narrower integer in place, the address plus low_part_offset (the low part, big-endian: the size difference) and the
   read retyped; so INDIRECT(ADD(A, k)) of a class c whose A names an integer scalar S bytes wide, k = S - c's size, is
   the conversion of the read of A: CONVERT(c, INDIRECT(A)), printed as an explicit cast (an operand anywhere keeps c's
   type).  Read through an opt_freq temporary (`cast` 0: A its cached constant, alloc_expression 00403754's key) the
   conversion is the front end's own, no cast: a cast of the read folds to the low part's address at the parse, another
   constant the temporary does not hold (traced: the original compiler trace analysis/phase12/traces/temporary-narrow-v1.txt; the recorded example `PWR_Interupt & 15`,
   AND.B 1(A6),D0 on the cached &PWR_Interupt; switch gen_narrowed_temporary_implicit).  A pointer's element the same
   (switch gen_narrowed_pointer_element).  The conversion's index, -1 no such read.  O(the address's nodes) */
static int narrowed_symbol_read(const InvGenNode *n, InvTree *t, int l, int cast);
static int narrowed_element_read(const InvGenNode *n, InvTree *t, int l, int cast);
static int narrowed_read(const InvGenNode *n, InvTree *t, int l, int cast)
{
  const InvTreeNode *a = &t->node[l];
  int c, k, off, address, wide, read, x, size;
  if ( n->opcode == 19 && (a->opcode == 12 || a->opcode == 13) && a->value2 > 0 && !inv_rules_off("gen_narrowed_symbol") )
    return narrowed_symbol_read(n, t, l, cast);
  if ( n->opcode == 19 && a->opcode == OP_ADD && !inv_rules_off("gen_narrowed_element") && (x = narrowed_element_read(n, t, l, cast)) >= 0 )
    return x;
  if ( n->opcode != 19 || a->opcode != OP_ADD || a->left < 0 || a->right < 0 )
    return -1;
  off = t->node[a->right].opcode == 8 ? a->right : a->left, address = off == a->right ? a->left : a->right;
  if ( t->node[off].opcode != 8 || (t->node[off].flags & 8) || (k = t->node[off].value) <= 0 )
    return -1;
  for ( c = 2; c <= 3; ++c )
  {
    int kinds[2] = {c, 0x20 | c}, q;
    for ( q = 0; q < 2; ++q )
    {
      int cl = inv_inst_kind_class(kinds[q]);
      if ( cl < 0 || cl >= 32 || !(n->classes & 1u << cl) )
        continue;
      size = class_size_bytes_gen((unsigned int)cl);
      if ( (wide = scalar_kind_at(t, address, size + k)) < 0 )
        continue;
      if ( (read = inv_inst_tree_add(t, OP_INDIRECT, wide, 0, address, -1)) < 0 || (x = inv_inst_tree_add(t, OP_CONVERT, kinds[q], 0, read, -1)) < 0 )
        return -1;
      t->node[read].flags = n->flags, t->node[x].flags |= cast ? 0x100 : 0;
      return x;
    }
  }
  if ( !inv_rules_off("gen_narrowed_pointer_element") )
  {
    /* (a pointer's element read narrowed: 00489c3c's case 0x13 reads the element P[e] of an integer S bytes wide at its
       low part in place, the address P + e S + (S - c's size) retyped a pointer to c (MOVE.B 3(A0) for td_p[1], BTST
       #7,1(A0) for *add); taken back as the element's read converted (a pointer's value; an index's sum is
       narrowed_element_read's).  Traced: the original compiler trace
       analysis/phase12/traces/pointer-narrow-v1.txt (the recorded example, the recorded example)) */
    int pk = inv_inst_pointee_kind(t->node[address].kind), wide_size = pk >= 0 ? inv_inst_kind_signature(pk) >> 8 : 0, e, elem;
    for ( c = 2; c <= 3 && pk >= 0 && !(pk & ~0xff) && (pk & 0x0f) >= 2 && (pk & 0x0f) <= 5 && t->node[address].opcode != OP_ADD; ++c )
    {
      int kinds[2] = {c, 0x20 | c}, q;
      for ( q = 0; q < 2; ++q )
      {
        int cl = inv_inst_kind_class(kinds[q]);
        if ( cl < 0 || cl >= 32 || !(n->classes & 1u << cl) )
          continue;
        size = class_size_bytes_gen((unsigned int)cl);
        if ( size >= wide_size || k < wide_size - size || (k - (wide_size - size)) % wide_size )
          continue;
        e = k - (wide_size - size), elem = address;
        if ( e && ((x = inv_inst_tree_add(t, OP_CONST, 4, e, -1, -1)) < 0
                   || (elem = inv_inst_tree_add(t, OP_ADD, t->node[address].kind, 0, address, x)) < 0) )
          return -1;
        if ( (read = inv_inst_tree_add(t, OP_INDIRECT, pk, 0, elem, -1)) < 0 || (x = inv_inst_tree_add(t, OP_CONVERT, kinds[q], 0, read, -1)) < 0 )
          return -1;
        t->node[read].flags = n->flags, t->node[x].flags |= cast ? 0x100 : 0;
        return x;
      }
    }
  }
  return -1;
}

/* (an index's scale: SHL by a constant p 1 << p, MUL by a constant m m; 0 another.  O(1)) */
static int index_scale(const InvTree *t, int i)
{
  const InvTreeNode *x = &t->node[i];
  if ( x->right < 0 || t->node[x->right].opcode != 8 || (t->node[x->right].flags & 8) )
    return 0;
  if ( x->opcode == 82 && t->node[x->right].value >= 0 && t->node[x->right].value < 4 )
    return 1 << t->node[x->right].value;
  return x->opcode == OP_MUL && t->node[x->right].value > 0 && t->node[x->right].value <= 8 ? (int)t->node[x->right].value : 0;
}
/* the same narrowing of an array element read through a scaled index (the recorded example's `(unsigned char)
   (month_days[m - 2] + LEAP)`: opt_fold narrows the sum's operands, the element's read at its low part, MOVE.B
   3(A6,D1.L*4),D0): the read's address a sum of a constant k, a base A (an array's symbol, the element's integer scalar
   at its start) and an index I scaled by the element's size (SHL by p, MUL by m), the element k bytes wider than the read
   (the forward's ADD(k, ADD(A, I)); inst reads the indexed mode as ADD(A, ADD(k, I))): CONVERT(c, INDIRECT(ADD(A, I))),
   an explicit cast.  Traced: the original compiler trace analysis/phase12/traces/narrowed-element-v1.txt.
   The conversion's index, -1 none.  O(classes x the member lookups) */
static int narrowed_element_read(const InvGenNode *n, InvTree *t, int l, int cast)
{
  const InvTreeNode *a = &t->node[l];
  int terms[3], m = 0, j, k = -1, base = -1, index = -1, c, q;
  for ( j = 0; j < 2; ++j )
  {
    int s = j ? a->right : a->left;
    if ( s < 0 )
      return -1;
    if ( t->node[s].opcode == OP_ADD && t->node[s].left >= 0 && t->node[s].right >= 0 && m < 2 )
      terms[m++] = t->node[s].left, terms[m++] = t->node[s].right;
    else if ( m < 3 )
      terms[m++] = s;
  }
  if ( m != 3 )
    return -1;
  for ( j = 0; j < 3; ++j )
    if ( t->node[terms[j]].opcode == 8 && !(t->node[terms[j]].flags & 8) && t->node[terms[j]].value > 0 )
      k = terms[j];
    else if ( index_scale(t, terms[j]) )
      index = terms[j];
    else
      base = terms[j];
  if ( k < 0 || index < 0 || base < 0 )
    return -1;
  for ( c = 2; c <= 3; ++c )
  {
    int kinds[2] = {c, 0x20 | c};
    for ( q = 0; q < 2; ++q )
    {
      int cl = inv_inst_kind_class(kinds[q]), size, wide, element, read, x;
      if ( cl < 0 || cl >= 32 || !(n->classes & 1u << cl) )
        continue;
      size = class_size_bytes_gen((unsigned int)cl) + (int)t->node[k].value;
      if ( index_scale(t, index) != size || (wide = scalar_kind_at(t, base, size)) < 0 )
        continue;
      if ( (element = inv_inst_tree_add(t, OP_ADD, INV_POINTER | wide, 0, base, index)) < 0
           || (read = inv_inst_tree_add(t, OP_INDIRECT, wide, 0, element, -1)) < 0 || (x = inv_inst_tree_add(t, OP_CONVERT, kinds[q], 0, read, -1)) < 0 )
        return -1;
      t->node[read].flags = n->flags, t->node[x].flags |= cast ? 0x100 : 0;
      return x;
    }
  }
  return -1;
}

/* the same narrowing at a global's address with its offset folded (make_member_offset_constant, a symbol plus a
   constant one node): a read of class c at SYM + o that no scalar of its size starts at, where an integer scalar k bytes
   wider starts at o - k (the low part's offset, k = the size difference), is the conversion of that scalar's read:
   CONVERT(c, INDIRECT(SYM + o - k)), an explicit cast.  `MOVE.W _HWD+0x252,D0` of an int member at 0x250 (the recorded example:
   ccm1q_construct_74's half-width product of the member cast to unsigned short).  The conversion's index, -1 none.
   O(classes x the member lookups) */
static int narrowed_symbol_read(const InvGenNode *n, InvTree *t, int l, int cast)
{
  int c, q, k;
  for ( c = 2; c <= 3; ++c )
  {
    int kinds[2] = {c, 0x20 | c};
    for ( q = 0; q < 2; ++q )
    {
      int cl = inv_inst_kind_class(kinds[q]), size, wide, base, read, x;
      if ( cl < 0 || cl >= 32 || !(n->classes & 1u << cl) )
        continue;
      size = class_size_bytes_gen((unsigned int)cl);
      if ( scalar_kind_at(t, l, size) >= 0 )
        return -1;   /* (a scalar of the read's own size there: a member's read) */
      for ( k = 1; k <= 3; ++k )
      {
        InvTreeNode sym = t->node[l];
        if ( (size + k != 2 && size + k != 4) || sym.value2 < k )
          continue;
        sym.value2 -= k;
        if ( (base = inv_inst_tree_add(t, sym.opcode, sym.kind, sym.value, -1, -1)) < 0 )
          return -1;
        t->node[base].value2 = sym.value2, t->node[base].flags = sym.flags;
        if ( (wide = scalar_kind_at(t, base, size + k)) < 0 )
          continue;
        if ( (read = inv_inst_tree_add(t, OP_INDIRECT, wide, 0, base, -1)) < 0 || (x = inv_inst_tree_add(t, OP_CONVERT, kinds[q], 0, read, -1)) < 0 )
          return -1;
        t->node[read].flags = n->flags, t->node[x].flags |= cast ? 0x100 : 0;
        return x;
      }
    }
  }
  return -1;
}

/* a sum (or difference) of a pointer and a constant where the operation takes no pointer (a product's, a quotient's,
   a bit operation's operand): the code adds the constant's bytes unscaled, so the source cast the pointer first,
   `(long) p + c` (construct_72 0040d422 scales a pointer's integer operand by the element's size, an integer sum
   adds it as it is); the pointer wrapped in an explicit CONVERT to int, the sum an int's.  1 when done.  O(1) */
static int pointer_sum_cast(InvTree *t, int i)
{
  InvTreeNode *a = &t->node[i];
  int q, y;
  if ( (a->opcode != OP_ADD && a->opcode != OP_SUB) || a->left < 0 || a->right < 0 )
    return 0;
  for ( q = 0; q < 2; ++q )
  {
    int p = q ? a->right : a->left, c = q ? a->left : a->right;
    const InvType *k = inv_inst_kind_type(t->node[p].kind);
    if ( !k || !k->derivation_count || t->node[c].opcode != 8 || (t->node[c].flags & 8) )
      continue;
    if ( (y = inv_inst_tree_add(t, OP_CONVERT, 4, 0, p, -1)) < 0 )
      return 0;
    a = &t->node[i];   /* (the node array may not move: an index) */
    t->node[y].flags |= 0x100;
    if ( q )
      a->right = y;
    else
      a->left = y;
    a->kind = 4;
    return 1;
  }
  return 0;
}

static int gen_to_tree_node(const InvGenTree *g, int i, InvTree *t);
char *getenv(const char *name);
int inv_gen_integer_constants;   /* (the core's: the statement's uncached pointer-compared constants read as integers) */
long inv_gen_pointer_constants;  /* (the uncached constants compared with pointers read as the pointers': the core's PCONST) */
/* a generated tree as a tree of kinds (each node's kind from its classes, its operands, its declarations; -1 a node no
   kind fits; a narrowed read its conversion, narrowed_read); INV_TO_TREE_DEBUG: each node no kind fits noted (the
   deepest first).  O(nodes x the members' lookups) */
int inv_gen_to_tree(const InvGenTree *g, int i, InvTree *t)
{
  int k = gen_to_tree_node(g, i, t);
  static int debug = -1;
  if ( debug < 0 )
    debug = getenv("INV_TO_TREE_DEBUG") != 0;
  if ( k < 0 && debug )
  {
    extern int write(int fd, const void *buffer, unsigned int size);
    char text[600];
    int at = snprintf(text, sizeof(text), "TO_TREE no kind: ");
    inv_gen_tree_text(g, i, text + at, (int)sizeof(text) - at - 2);
    strcat(text, "\n"), write(2, text, (unsigned int)strlen(text));
  }
  return k;
}
/* (one node's kind and its operands' trees, inv_gen_to_tree's.  O(nodes x the members' lookups)) */
/* (one node of the tree of kinds: its operands first, then its kind by the rules below.  O(nodes x the members'
   lookups)) */
static int gen_to_tree_node(const InvGenTree *g, int i, InvTree *t)
{
  const InvGenNode *n = &g->node[i];
  int kind = -1, value = n->value, value2 = n->value2, l = -1, r = -1, x, data_address = 0, op;
  if ( n->opcode < 0 )
    return -1;
  if ( n->left >= 0 && (l = inv_gen_to_tree(g, n->left, t)) < 0 )
    return -1;
  if ( n->right >= 0 && (r = inv_gen_to_tree(g, n->right, t)) < 0 )
    return -1;
  if ( n->opcode == OP_ASSIGN && l >= 0 && r >= 0 && (t->node[r].opcode == 12 || t->node[r].opcode == 13) && !(t->node[r].flags & 0x100)
       && !(t->node[l].opcode == OP_REG && (!inv_gen_homes || t->node[l].value < 0 || t->node[l].value >= 16 || !inv_gen_homes->reg[t->node[l].value])
            && !inv_rules_off("gen_function_address_temporary"))
       && !inv_rules_off("gen_function_address_cast") )
  {
    /* (a function's address stored to an integer: the source's cast, `(int) f`.  make_assignment 0040f033's implicit
       conversion retypes the symbol in place (backend_convert_expression_type 00489c3c), an integer opt_freq caches with
       the calls' own symbol nodes in a data register; the cast keeps the symbol the function's pointer, an address
       register's.  Traced: the original compiler trace analysis/phase12/traces/function-address-cast-v1.txt
       (the recorded example: `= example_symbol` caches it in the free D7, the calls JSR through it; `= (int) example_symbol`
       leaves the BSRs and the immediate store, as the code has it); a register no variable homes is opt_freq's
       temporary load, no object: alloc_expression 00403754 gives the cached symbol node a register of its own type's
       class, no conversion applied (gen_function_address_temporary: the recorded example's MOVE.L #_sprintf,A3 / JSR (A3), its
       calls `sprintf(...)`, not `(*((int (*)()) sprintf))(...)`, which opt_freq caches in another register.  Traced:
       the original compiler trace analysis/phase12/traces/address-temporary-v1.txt)) */
    const InvType *lt = inv_inst_kind_type(t->node[l].kind), *rt = inv_inst_kind_type(t->node[r].kind);
    InvType step;
    if ( lt && rt && !lt->derivation_count && rt->derivation_count && (base_step_gen(rt, &step), header_is_function_gen(&step))
         && (x = inv_inst_tree_add(t, OP_CONVERT, t->node[l].kind, 0, r, -1)) >= 0 )
      t->node[x].flags = 0x100, r = x;
  }
  if ( n->opcode == 19 && l >= 0 )
  {
    /* (a narrowed read: the conversion of the wider scalar's read; through an opt_freq temporary's register, the address
       or its sum's base marked by inv_repl_auto_temporaries, the front end's own conversion) */
    const InvGenNode *a = &g->node[n->left], *b = a->opcode == OP_ADD && a->left >= 0 ? &g->node[a->left] : a,
                     *c = a->opcode == OP_ADD && a->right >= 0 ? &g->node[a->right] : a;
    int temporary = ((a->flags | b->flags | c->flags) & INV_FLAG_TEMP_ADDRESS) && !inv_rules_off("gen_narrowed_temporary_implicit");
    if ( (x = narrowed_read(n, t, l, !temporary)) >= 0 )
      return x;
  }
  if ( n->opcode == OP_ADD && l >= 0 && r >= 0 )
    for ( x = 0; x < 2; ++x )
    {
      /* (x + 0: make_binary_folded 0040c91a folds the identity, no front tree has it; an indexed address mode's
         displacement 0, inst's "0(An,Xn)", is the sum alone) */
      const InvTreeNode *c = &t->node[x ? l : r];
      if ( c->opcode == 8 && !c->value && !(c->flags & 8) && c->left < 0 )
        return x ? r : l;
    }
  if ( n->opcode == OP_ADD && l >= 0 && r >= 0 && !inv_rules_off("gen_temporary_pointer_constant") )
    for ( x = 0; x < 2 && kind < 0; ++x )
    {
      /* (a constant an address register's temporary held, the base a non-constant index is added to (an indexed
         address, `0(A4,D6.L)`): the cached node a pointer (the push's rule below) converted for the address arithmetic, the sum the
         pointer's (construct_72 0040d422: convert_for_address retypes the pointer an integer, flag 4, its class kept
         at +0x2c), a char's for the index unscaled) */
      int c = x ? r : l, o = x ? l : r, gc = x ? n->right : n->left, pk = INV_POINTER | 2, pc = inv_inst_kind_class(pk);
      if ( t->node[c].opcode == 8 && gc >= 0 && (g->node[gc].flags & INV_FLAG_TEMP_ADDRESS) && t->node[o].opcode != 8
           && !inv_inst_kind_type(t->node[o].kind)->derivation_count && pc >= 0 && pc < 32 && (n->classes & 1u << pc) )
        t->node[c].flags |= 4, t->node[c].converted = 0x0b, kind = pk;
    }
  if ( kind < 0 && n->opcode == OP_ADD && l >= 0 && r >= 0 && !inv_rules_off("gen_pointer_sum_address") )
    for ( x = 0; x < 2 && kind < 0; ++x )
    {
      /* (a pointer plus an integer not folded into a symbol's offset: construct_72 0040d422 converts the pointer for the
         address arithmetic (convert_for_address 00489c15 to integer_type_like(p, 1): an int, flag 4, the pointer's class
         0x0b at +0x2c), the integer the offset type's (an int), the sum converted back to the pointer in place; so the
         front tree's operands, which codexp's code follows (traced: the original compiler trace
         analysis/phase12/traces/pointer-sum-v1.txt: `NC[23]` 0x13 0x06(0x0b) + 0x08 0x06), the recorded example) */
      int p = x ? r : l, o = x ? l : r;
      const InvType *pt = inv_inst_kind_type(t->node[p].kind), *ot = inv_inst_kind_type(t->node[o].kind);
      InvType pointee;
      if ( !pt || !ot || !pt->derivation_count || ot->derivation_count || t->node[p].opcode != OP_INDIRECT || (t->node[p].flags & 4)
           || (base_step_gen(pt, &pointee), inv_backend_type_size_bytes_quiet(&pointee) != 1) )
        continue;   /* (a byte pointer object's read, construct_72's header_is_byte_pointer branch: no member of a char
                       is at an offset; a structure pointer's constant sum is a member's (make_member_address), no conversion) */
      kind = t->node[p].kind;   /* (the sum the pointer's) */
      t->node[p].flags |= 4, t->node[p].converted = 0x0b, t->node[p].kind = 4;
      if ( t->node[o].opcode == 8 && !(t->node[o].flags & 8) )
        t->node[o].kind = 4;
      break;
    }
  if ( n->opcode == 10 && inv_gen_homes && n->value >= 0 && n->value < 16 && inv_gen_homes->reg[n->value] > 0x1000 )
  {
    /* (its variable's kind; a class of the leaf compatible with it but not its own: the register retyped in place,
       backend_convert_expression_type 00489c3c (types_compatible 00489a91), the source's cast: that class's
       representative, repl_auto reads the variable so and the printer casts) */
    int declared = inv_inst_type_kind((const InvType *)(inv_gen_homes->reg[n->value] + 24)), c = inv_inst_kind_class(declared);
    kind = declared;
    if ( c >= 0 && c < 32 && !(n->classes & 1u << c) && (n->classes & compatible_classes(1u << c)) )
      kind = rep_kind(n->classes & compatible_classes(1u << c), n->sign);
    else if ( c >= 0 && c < 32 && n->value < 8 && !(n->classes & compatible_classes(1u << c)) && (n->classes & narrower_integer_classes(c))
              && !inv_rules_off("gen_narrowed_register_read") )
      kind = rep_kind(n->classes & narrower_integer_classes(c), n->sign);   /* (the register read at a narrower width: crunch
                    00421eaf's register_class_conversion of the source's narrowing, the node left in the register retyped
                    (412-430, no line), inst reading its low part, MOVE.B D7,D0 after MOVEQ #0,D0: `(unsigned char) temp`
                    (the recorded example's hex_bcd arguments); a data register's alone: an address register's .W operation
                    takes the whole register, the source sign-extended (the recorded example's SUB.W #0xFE,A5 of a pointer).
                    Traced: the original compiler trace
                    analysis/phase12/traces/narrowed-register-v1.txt) */
    if ( kind < 0 )
      kind = declared;
  }
  else if ( n->opcode == 10 && inv_gen_homes && n->value >= 0 && n->value < 16 && inv_gen_homes->temp[n->value]
            && inv_gen_homes->temp_value[n->value].root >= 0 )
  {
    /* (a register opt_freq loaded with a constant or an address, the TEMP note: its value's kind) */
    const InvTree *v = &inv_gen_homes->temp_value[n->value];
    int c = inv_inst_kind_class(v->node[v->root].kind);
    if ( c >= 0 && c < 32 && (n->classes & 1u << c) )
      kind = v->node[v->root].kind;
  }
  if ( (n->opcode == 12 || n->opcode == 13) && n->form == 'S' )
  {
    /* (an image's string literal: parse_postfix_expression 0043e553's label and char array, the reference decayed to
       its first character's address as the front end uses an array's name, decay_operand 004899a0.  Traced:
       the original compiler trace analysis/phase12/traces/string-literal-v1.txt) */
    const InvType *type = 0;
    if ( inv_rules_off("gen_string_literal")
         || !(value = (int)inv_parse_postfix_expression_string_symbol(inv_gen_string_at((unsigned int)n->value), &type))
         || (kind = inv_decay_operand_kind(type)) < 0 )
      return -1;
    value2 = 0;
  }
  else if ( n->opcode == 12 || n->opcode == 13 )
  {
    int entries[8];
    if ( inv_ccm_symbol_text_entries(n->symbol, entries, 8) < 1 )
      return -1;
    value = entries[0];
    kind = inv_inst_pointer_kind_of(inv_inst_type_kind((const InvType *)(entries[0] + 24)));
    if ( !inv_rules_off("gen_symbol_array_decayed") && (x = inv_decay_operand_kind((const InvType *)(entries[0] + 24))) >= 0 )
      kind = x;   /* (an array's address: the front end's use of its name, decay_operand 004899a0's pointer to the element,
                     construct_72 0040d422 scaling an index by the element's size; take_address's pointer to the array
                     only of &a.  Traced: the original compiler trace analysis/phase12/traces/array-sum-v1.txt) */
    data_address = (n->flags & INV_FLAG_TEMP_DATA) && !inv_rules_off("gen_temporary_data_address");
      /* (opt_freq's temporary in a data register: alloc_expression 00403754 at 41-48 gives the cached node a register of
         its class, under flag 4 the class kept at +0x2c, so the address cached in Dn was an integer cast to the pointer,
         `(T *) (int) &x`: the integer's class kept (an address register a pointer's cast, `(T *) &x`; `(int) &x` stored
         to a pointer, the conversion in place, an address register too).  Traced: the original compiler trace
         data_temp_address.c, analysis/phase12/traces/data-temp-address-v1.txt) */
  }
  if ( n->opcode == 8 )
  {
    if ( n->form == '%' )
      value = (int)(1u << (n->value & 31));
    else if ( n->form == '~' )
      value = (int)~(1u << (n->value & 31));
    else if ( n->form == 'n' )
      value = 1;
    else if ( n->form == 'F' )
      return -1;
    if ( n->form == 'L' || n->form == 'f' )
    {
      /* (a floating literal from the image's words, or a floating constant's words an instruction prints
         (ccm_float_operand_text 00470f10 by word): a float's bits, or a double's high and low words; its kind the
         class's, float 8 or double 9) */
      kind = (n->classes & 1u << 8) ? 6 : 7;
      value2 = kind == 7 ? n->value2 : 0;
    }
    else
      value2 = 0;
  }
  if ( kind < 0 && n->opcode == 51 && l >= 0 && r >= 0 && t->node[l].opcode == 10 && t->node[l].value == -1 )
  {
    /* (a register load, ccm_make_register_load 00421496's ASSIGN(REG -1, node): the register and the load the node's
       type) */
    int c = inv_inst_kind_class(t->node[r].kind);
    if ( c >= 0 && c < 32 && (n->classes & 1u << c) )
      kind = t->node[l].kind = t->node[r].kind;
  }
  if ( n->opcode == 33 && l >= 0 && t->node[l].opcode == 25 && !(t->node[l].kind & ~0xff) && (t->node[l].kind & 0x0f) >= 2
       && (t->node[l].kind & 0x0f) <= 3 && n->left >= 0 && g->node[n->left].opcode == 25 )
  {
    /* (a conversion pushed as an argument: the default argument promotion (argument_promotion_code 00487e73, the
       skeleton's K&R declarations) gives an argument an int's kind, so a char or short conversion is pushed only below
       the promotion's own conversion; the conversion pushed as it is converts to the promoted kind, of its classes) */
    int order[2] = {t->node[l].kind & 0x20 ? 0x24 : 4, t->node[l].kind & 0x20 ? 4 : 0x24}, k, c;
    for ( k = 0; k < 2; ++k )
      if ( (c = inv_inst_kind_class(order[k])) >= 0 && c < 32 && (g->node[n->left].classes & 1u << c) )
      {
        t->node[l].kind = order[k];
        break;
      }
  }
  if ( kind < 0 && n->opcode == 33 && l >= 0 && t->node[l].opcode == 8 && n->left >= 0 && (g->node[n->left].flags & INV_FLAG_TEMP_ADDRESS)
       && !inv_rules_off("gen_temporary_pointer_constant") )
  {
    /* (a constant opt_freq cached in an address register, pushed in the register's place: repl_actions 00404ae0 left the
       register node the cached expression's type, and alloc_expression 00403754 gives a cached node a register of its
       type's class, a pointer's an address register, an integer's a data register (traced: the original compiler trace
       temp_class.c, analysis/phase12/traces/temp-class-v1.txt: subscript_read's `((signed char *) c)[0]` MOVE.W
       #c,A5, cast_read's `*(signed char *) c` MOVE.L #c,D7): the push a pointer's, a char's (the cast the source's),
       none of that class no preimage) */
    int pc = inv_inst_kind_class(INV_POINTER | 2);
    if ( pc < 0 || pc >= 32 || !(n->classes & 1u << pc) )
      return -1;
    kind = t->node[l].kind = INV_POINTER | 2, t->node[l].flags |= 0x100;
  }
  if ( kind < 0 && n->opcode == 33 && l >= 0 && !(t->node[l].kind & ~0xff) && (t->node[l].kind & 0x0f) >= 2 && (t->node[l].kind & 0x0f) <= 3 )
  {
    /* (an argument of a call without a prototype's parameters (the skeleton's K&R declarations): the default argument
       promotion, a char or short pushed as an int; a constant typed so) */
    int c = inv_inst_kind_class(4);
    if ( c >= 0 && c < 32 && (n->classes & 1u << c) )
    {
      kind = 4;
      if ( t->node[l].opcode == 8 )
        t->node[l].kind = 4;
    }
  }
  if ( (n->opcode == OP_ASSIGN || (n->opcode >= OP_EQ && n->opcode <= OP_GE)) && l >= 0 && r >= 0
       && !inv_rules_off("gen_temporary_pointer_operand") )
    for ( x = n->opcode == OP_ASSIGN; x < 2; ++x )
    {
      /* (a constant opt_freq cached in an address register, compared with or stored to a pointer: alloc_expression
         00403754 gives a cached node a register of its type's class, so the constant was a pointer's, the source's
         cast (`p == (int *) -1`: MOVE.W #-1,A4 / CMP.L A4,D0; `p == -1` keeps the int, comparing a pointer to an
         integer, MOVEQ.L #-1,D7 / CMP.L D7,D0).  Traced: the original compiler trace
         analysis/phase12/traces/temp-pointer-operand-v1.txt; the recorded example's `Next_Survey == (int *) -1`, MOVE.W #-1,A6) */
      int c = x ? r : l, o = x ? l : r, gc = x ? n->right : n->left;
      const InvType *ct = inv_inst_kind_type(t->node[c].kind), *ot = inv_inst_kind_type(t->node[o].kind);
      /* (a constant no temporary held, not 0 (the null pointer constant converts implicitly, no class of its own): the
         code has the immediate either way; the integer's form would join the function's equal integer constants in
         opt_freq's data class (the recorded example's `Raw_Samples != -1` beside a short's -1, cached in the free D5 by
         the candidate, compared as immediates by the code), so the pointer's, as the cached ones show (switch
         gen_pointer_operand_constant)) */
      int uncached = !(g->node[gc].flags & (INV_FLAG_TEMP_ADDRESS | INV_FLAG_TEMP_DATA)) && t->node[c].value && !(t->node[c].flags & 8)
                     && !inv_rules_off("gen_pointer_operand_constant");
      if ( uncached && n->opcode != OP_ASSIGN && t->node[c].opcode == OP_CONST && !(t->node[c].flags & 0x100) && ct && !ct->derivation_count
           && ot && ot->derivation_count && inv_gen_integer_constants && !inv_rules_off("gen_pointer_operand_integer_reading") )
      {
        /* (the statement's uncached constants read as the integer's, the core's P12_INT_CONSTANTS: the source's cast
           `(int) p->m != -1`, which backend_convert_expression_type 00489c3c at 189-193 makes the read retyped in place
           (types_compatible: the type copied onto the node, no conversion node).  The bytes lose the immediate's
           spelling (`#-1` an int's, `#0xFFFFFFFF` a pointer's, inv_gen_sign_open) and opt_freq 00401cb0 counts the
           pointer's form with an equal cached pointer constant's uses (lossy_rules.md): the recorded example's
           CMP.L #-1,0x34(A0) beside MOVE.W #-1,A6's comparisons.  Traced: the original compiler trace
           analysis/phase12/traces/integer-reading-v1.txt) */
        t->node[o].kind = t->node[c].kind;
      }
      else if ( t->node[c].opcode == OP_CONST && ((g->node[gc].flags & INV_FLAG_TEMP_ADDRESS) || uncached) && !(t->node[c].flags & 0x100)
           && ct && !ct->derivation_count && ot && ot->derivation_count )
        t->node[c].kind = t->node[o].kind, t->node[c].flags |= 0x100, inv_gen_pointer_constants += uncached && n->opcode != OP_ASSIGN;
      else if ( t->node[c].opcode == OP_CONST && (g->node[gc].flags & INV_FLAG_TEMP_ADDRESS) && !(t->node[c].flags & 0x100) && n->opcode != OP_ASSIGN
                && ct && !ct->derivation_count && ot && !ot->derivation_count && inv_inst_kind_class(t->node[o].kind) >= 0
                && !inv_rules_off("gen_temporary_pointer_integer") )
      {
        /* (the cached constant an address register's compared with an integer: alloc_expression gave it its pointer type's
           class, so the comparison was of pointers, the integer converted (`(int *) id_count != (int *) -1`: CMP.L A6,D7;
           an integer comparison would compare the immediate, MOVEQ / CMPI).  Traced: the original compiler trace
           temp_pointer_integer.c, analysis/phase12/traces/temp-pointer-integer-v1.txt; the recorded example's id_count) */
        int pk = INV_POINTER | t->node[o].kind, conv;
        if ( (conv = inv_inst_tree_add(t, OP_CONVERT, pk, 0, o, -1)) >= 0 )
        {
          t->node[conv].flags = 0x100;   /* (the source's own cast, printed) */
          if ( x )
            l = conv;
          else
            r = conv;
          t->node[c].kind = pk, t->node[c].flags |= 0x100;
        }
      }
    }
  if ( n->opcode >= OP_EQ && n->opcode <= OP_GE && l >= 0 && r >= 0 && !inv_rules_off("gen_symbol_integer_compare") )
    for ( x = 0; x < 2; ++x )
    {
      /* (a symbol's address compared at an integer's class only (crunch's compare under a signed branch, BLE: no pointer
         class): make_binary_converted 0040c8a4 would convert the integer to the pointer, a pointer's (unsigned)
         comparison (BLS / BHI), so the source cast the address to the integer, backend_convert_expression_type 00489c3c
         at 189-193 retyping it in place (`Box_Len <= (int) example_symbol`: CMP.L #_InitXferBufs,D0 / BLE).  Traced:
         the original compiler trace analysis/phase12/traces/symbol-integer-compare-v1.txt;
         the recorded example) */
      int sy = x ? r : l, o = x ? l : r, gs = x ? n->right : n->left, sc = inv_inst_kind_class(t->node[sy].kind);
      const InvType *st = inv_inst_kind_type(t->node[sy].kind), *ot = inv_inst_kind_type(t->node[o].kind);
      if ( (t->node[sy].opcode == OP_SYMBOL || t->node[sy].opcode == OP_SYMBOL_PCREL) && st && st->derivation_count && ot && !ot->derivation_count
           && sc >= 0 && sc < 32 && !(g->node[gs].classes & 1u << sc) && inv_inst_kind_class(t->node[o].kind) >= 0
           && (g->node[gs].classes & 1u << inv_inst_kind_class(t->node[o].kind)) && !floating_of(t->node[o].kind) )
        t->node[sy].kind = t->node[o].kind, t->node[sy].flags |= 0x100;
    }
  if ( kind < 0 && n->opcode == 33 && l >= 0 && (t->node[l].opcode == OP_SYMBOL || t->node[l].opcode == OP_SYMBOL_PCREL) && t->node[l].value2 > 0
       && !(t->node[l].flags & 0x100) && !inv_rules_off("gen_symbol_member_argument") )
  {
    /* (an address inside a structure variable pushed as an argument: the source's member address `&v.m`, parse_postfix_expression
       0043e553's member access and make_address_of 0048b16c, construct_72 0040d422 folding the member's offset into the
       symbol's; pushed as itself to a variable argument list (the default promotions leave a pointer) or converted in
       place to a pointer parameter's type (convert_call_argument 0040c4c5): the pointer's type is lost at the push, the
       member's starting there taken (traced: the original compiler trace
       analysis/phase12/traces/member-argument-v1.txt: sscanf's `&fx.time` (33:106 ...) and `((char *) &fx) + 4`
       (33:10004 ...), one code PEA _fx+4; the recorded example)) */
    InvType member;
    int mk = -1, pc;
    if ( inv_parse_operator_member_type_at((const InvType *)(t->node[l].value + 24), t->node[l].value2, &member)
         && ((mk = inv_decay_operand_kind(&member)) >= 0 || ((mk = inv_inst_type_kind(&member)) >= 0 && (mk = inv_inst_pointer_kind_of(mk)) >= 0))
         && (pc = inv_inst_kind_class(mk)) >= 0 && pc < 32 && (n->classes & 1u << pc) && (g->node[n->left].classes & 1u << pc) )
      t->node[l].kind = kind = mk;
  }
  if ( kind < 0 && n->opcode == 33 && l >= 0 && inv_gen_homes && t->node[l].opcode == OP_ADD && t->node[l].left >= 0 && t->node[l].right >= 0
       && t->node[t->node[l].left].opcode == 10 && t->node[t->node[l].right].opcode == 8 && (t->node[t->node[l].right].flags & 8)
       && !inv_rules_off("gen_frame_address_argument") )
  {
    /* (a frame variable's address pushed as an argument (inv_repl_auto_homes_frame: the debug's auto at that offset, its
       start): the front tree's address is make_variable_node's, an array's name decayed to its first element's (decay_operand
       004899a0) or `&x` a pointer to the variable, pushed as itself to a call with no prototype (the default argument
       promotions leave a pointer) or to a pointer parameter; an `(int)` cast's push is an int's, the code one (PEA d(A7)):
       which the source wrote is lost at the push, the pointer taken (traced: the original compiler trace
       analysis/phase12/traces/frame-address-argument-v1.txt: a1 (33:10002 (72:10005 ...)), a2 (33:10006 (72:10006 ...)),
       a4's casts (33:4 ...), one code)) */
    int entry, into, pk = -1, pc, vk;
    if ( inv_repl_auto_homes_frame(inv_gen_homes, t->node[t->node[l].right].value, &entry, &into) && !into
         && ((pk = inv_decay_operand_kind((const InvType *)(entry + 24))) >= 0
             || ((vk = inv_inst_type_kind((const InvType *)(entry + 24))) >= 0 && (pk = inv_inst_pointer_kind_of(vk)) >= 0))
         && (pc = inv_inst_kind_class(pk)) >= 0 && pc < 32 && (n->classes & 1u << pc) && (g->node[n->left].classes & 1u << pc) )
      t->node[l].kind = kind = pk;
  }
  if ( kind < 0 && (n->opcode == 33 || n->opcode == 51) && l >= 0 )
  {
    /* a push the type of its value (an argument's, promoted already); an assignment its destination's
       (make_assignment 0040f033) */
    int c = inv_inst_kind_class(t->node[l].kind);
    if ( c >= 0 && c < 32 && (n->classes & 1u << c) )
      kind = t->node[l].kind;
  }
  if ( kind < 0 && n->opcode == 72 && l >= 0 && r >= 0 && !inv_inst_kind_type(t->node[l].kind)->derivation_count
       && inv_inst_kind_type(t->node[r].kind)->derivation_count )
  {
    /* (a sum of an integer and a pointer: the pointer's type, construct_72 0040d422) */
    int c = inv_inst_kind_class(t->node[r].kind);
    if ( c >= 0 && c < 32 && (n->classes & 1u << c) )
      kind = t->node[r].kind;
  }
  if ( kind < 0 && (n->opcode == 31 || n->opcode == 48) && (n->opcode == 31 ? l : r) >= 0 && !inv_rules_off("gen_call_result")
       && inv_inst_kind_type(t->node[n->opcode == 31 ? l : r].kind) && header_is_function_gen(inv_inst_kind_type(t->node[n->opcode == 31 ? l : r].kind)) )
  {
    /* (a call: bcall 0040ff38 types it its callee's result, ccm_header_base_step of the function's type; a class the
       node may not have is no call of that function, a void one a dropped result) */
    InvType step;
    int result, c;
    base_step_gen(inv_inst_kind_type(t->node[n->opcode == 31 ? l : r].kind), &step);
    result = inv_inst_type_kind(&step), c = result >= 0 ? inv_inst_kind_class(result) : -1;
    if ( result == 1 && (n->classes & 2u) )
      kind = 1;
    else if ( c < 0 || c >= 32 || !(n->classes & 1u << c) )
      return -1;
    else
      kind = result;
  }
  if ( kind < 0 && n->opcode != 19 && n->opcode != 8 && n->opcode != 10 && l >= 0 )
  {
    /* an operation: its left operand's kind when its class is one the node may have (the usual arithmetic conversion
       typed both operands alike) */
    int c = inv_inst_kind_class(t->node[l].kind);
    if ( c >= 0 && c < 32 && (n->classes & 1u << c) )
      kind = t->node[l].kind;
  }
  if ( kind < 0 && n->opcode == 19 && l >= 0 && t->node[l].opcode == 72 )
  {
    /* a read through a global's address plus an index (a subscript of a member array: parse_postfix_expression
       0043e553): the scalar at the symbol's offset, of a class the read may have */
    const InvTreeNode *a = &t->node[l];
    int offset = 0, base = symbol_base(t, a->left, &offset), side = a->left;
    InvType scalar;
    int c, k;
    if ( base < 0 )
      offset = 0, base = symbol_base(t, a->right, &offset), side = a->right;
    for ( c = 0; base >= 0 && c < 32 && kind < 0; ++c )
      if ( (n->classes & 1u << c)
           && inv_parse_operator_c_scalar_at((const InvType *)(symbol_node(t, base)->value + 24), symbol_node(t, base)->value2 + offset, class_size_bytes_gen((unsigned int)c), &scalar)
           && (k = inv_inst_type_kind(&scalar)) >= 0 && inv_inst_kind_class(k) == c )
        kind = k;
    if ( kind >= 0 )
    {
      /* (the subscript's address: a pointer to the element, parse_postfix_expression 0043e553; its base, a member's
         address (the symbol plus constants), the array decayed to that pointer; an element of a registered type (a
         pointer's) its registry's pointer kind) */
      int pk = kind & ~0xff ? inv_inst_pointer_kind_of(kind) : INV_POINTER | kind, pc = pk >= 0 ? inv_inst_kind_class(pk) : -1;
      if ( pc >= 0 && pc < 32 && (g->node[n->left].classes & 1u << pc) )
      {
        t->node[l].kind = pk;
        if ( side >= 0 && t->node[side].opcode == 72 )
          t->node[side].kind = pk;
      }
    }
  }
  if ( kind < 0 && n->opcode == 19 && l >= 0 && inv_gen_homes && t->node[l].opcode == OP_ADD && t->node[l].left >= 0
       && t->node[l].right >= 0 && t->node[t->node[l].left].opcode == 10 && t->node[t->node[l].right].opcode == 8
       && (t->node[t->node[l].right].flags & 8) && !inv_rules_off("gen_frame_read_kind") )
  {
    /* (a read of a frame slot a frame variable homes (inv_repl_auto_homes_frame, the debug's auto), before its address's
       pointee (a class's representative, no cast: the address is the frame's): the front tree's read is make_indirection 0048b806 of the variable's address (parse_postfix_expression 0043e553
       for a member), so its type is the declaration's scalar at the offset, of a class the read may have; its address
       a pointer to it.  E.g. a pointer pushed as an argument of a call without parameters (the recorded example
       `modf(dec_deg, deg)`, MOVE.L %+0xC(A0),-(A7): the push's classes an int's and a pointer's)) */
    int entry, into, c, k;
    InvType scalar;
    if ( inv_repl_auto_homes_frame(inv_gen_homes, t->node[t->node[l].right].value, &entry, &into) )
      for ( c = 0; c < 32 && kind < 0; ++c )
        if ( (n->classes & 1u << c)
             && inv_parse_operator_c_scalar_at((const InvType *)(entry + 24), into, class_size_bytes_gen((unsigned int)c), &scalar)
             && (k = inv_inst_type_kind(&scalar)) >= 0 && inv_inst_kind_class(k) == c )
          kind = k;
    if ( kind >= 0 )
    {
      int pk = kind & ~0xff ? inv_inst_pointer_kind_of(kind) : INV_POINTER | kind, pc = pk >= 0 ? inv_inst_kind_class(pk) : -1;
      if ( pc >= 0 && pc < 32 && (g->node[n->left].classes & 1u << pc) )
        t->node[l].kind = pk;
    }
  }
  if ( kind < 0 && n->opcode == 19 && l >= 0 )
  {
    /* a read: its address's pointee (make_indirection), when its class is one the read may have */
    int p = inv_inst_pointee_kind(t->node[l].kind), c = p >= 0 ? inv_inst_kind_class(p) : -1;
    if ( p >= 0 && c >= 0 && c < 32 && (n->classes & 1u << c) )
      kind = p;
  }
  if ( kind < 0 && n->opcode == 19 && l >= 0 && inv_gen_homes && (n->classes & 0x300u) && t->node[l].opcode == OP_ADD
       && t->node[l].left >= 0 && t->node[l].right >= 0 && t->node[t->node[l].left].opcode == 10
       && t->node[t->node[l].right].opcode == 8 && (t->node[t->node[l].right].flags & 8) )
  {
    /* (a floating read of a frame slot a frame variable homes (inv_repl_auto_homes_frame, the debug's auto): the
       variable's scalar at the offset, make_indirection of its address (parse_postfix_expression 0043e553 for a
       member), of a class the read may have; repl_auto names the variable later, the floating rules below need its
       type now) */
    int entry, into, c, k;
    InvType scalar;
    if ( inv_repl_auto_homes_frame(inv_gen_homes, t->node[t->node[l].right].value, &entry, &into) )
      for ( c = 8; c <= 9 && kind < 0; ++c )
        if ( (n->classes & 1u << c)
             && inv_parse_operator_c_scalar_at((const InvType *)(entry + 24), into, class_size_bytes_gen((unsigned int)c), &scalar)
             && (k = inv_inst_type_kind(&scalar)) >= 0 && inv_inst_kind_class(k) == c )
          kind = k;
  }
  if ( kind < 0 && n->opcode == 19 && l >= 0 && (t->node[l].opcode == 12 || t->node[l].opcode == 13) )
  {
    /* a read of a global at an offset: the member's or element's scalar there (parse_postfix_expression 0043e553,
       inv_parse_operator_c_scalar_at), of a class the read may have */
    InvType scalar;
    int c, k;
    for ( c = 0; c < 32 && kind < 0; ++c )
      if ( (n->classes & 1u << c)
           && inv_parse_operator_c_scalar_at((const InvType *)(t->node[l].value + 24), t->node[l].value2, class_size_bytes_gen((unsigned int)c), &scalar)
           && (k = inv_inst_type_kind(&scalar)) >= 0 && inv_inst_kind_class(k) == c
           && (n->sign < 0 || (n->sign == 1) == (!(scalar.kind_qualifiers & 0x20) && !scalar.derivation_count)) )
        kind = k;   /* (a compared read's signedness, the constant's print: crunch's compare (n->sign), the declaration's
                       otherwise a conversion's, the representative) */
  }
  if ( kind < 0 && n->opcode == 19 && l >= 0 )
  {
    /* (a read through a pointer to a structure, plus a constant or not: parse_postfix_expression 0043e553 makes `p->m`
       INDIRECT(ADD(p, the member's offset)), the sum a pointer to the member, and a member at offset 0 INDIRECT(p)
       retyped (the + 0 folded): the member's scalar there, of a class the read may have (inv_parse_operator_c_scalar_at,
       as a global's), the sum retyped so) */
    InvTreeNode *a = &t->node[l];
    int sum = a->opcode == OP_ADD && a->left >= 0 && a->right >= 0, off = -1, base = l, at = 0, pk, c, k;
    const InvType *st;
    InvType scalar;
    if ( sum )
    {
      off = t->node[a->left].opcode == 8 ? a->left : a->right, base = off == a->left ? a->right : a->left;
      if ( t->node[off].opcode != 8 || (t->node[off].flags & 8) )
        base = -1;
      else
        at = t->node[off].value;
    }
    if ( base >= 0 && symbol_node(t, base) && symbol_node(t, base) != &t->node[base] && !inv_rules_off("gen_temporary_member") )
    {
      /* (a register opt_freq loaded with a global's address plus a member's offset, alloc_expression 00403754: the
         member there, the symbol's type at that offset, as the symbol's own read; the register's kind the symbol's) */
      const InvTreeNode *sn = symbol_node(t, base);
      st = (const InvType *)(sn->value + 24), at += sn->value2;
      for ( c = 0; c < 32 && kind < 0; ++c )
        if ( (n->classes & 1u << c) && inv_parse_operator_c_scalar_at(st, at, class_size_bytes_gen((unsigned int)c), &scalar)
             && (k = inv_inst_type_kind(&scalar)) >= 0 && inv_inst_kind_class(k) == c )
          kind = k;
    }
    else if ( base >= 0 && (pk = inv_inst_pointee_kind(t->node[base].kind)) >= 0 && inv_inst_kind_class(pk) == 19 && (st = inv_inst_kind_type(pk)) )
      for ( c = 0; c < 32 && kind < 0; ++c )
        if ( (n->classes & 1u << c) && inv_parse_operator_c_scalar_at(st, at, class_size_bytes_gen((unsigned int)c), &scalar)
             && (k = inv_inst_type_kind(&scalar)) >= 0 && inv_inst_kind_class(k) == c
             && (n->sign < 0 || (n->sign == 1) == (!(scalar.kind_qualifiers & 0x20) && !scalar.derivation_count)) )
          kind = k;
    if ( sum && kind >= 0 && (k = inv_inst_pointer_kind_of(kind)) >= 0 )
      a->kind = k;
  }
  if ( kind < 0 && n->opcode == 8 && n->form == '0' && !(n->flags & 8) )
  {
    /* (a constant of an integer kind holds a value of its width: normalize_constant 004545d9 folds it there
       (fold_to_width), and a conversion to a wider kind keeps the value, not the bits; so a class whose width cannot
       hold the value, signed or not, is no kind of it: -2000 is no char, `48 + y` would add 48.  Traced:
       analysis/phase12/traces/narrow-constant-v1.txt) */
    unsigned int classes = n->classes;
    int c;
    for ( c = 2; c <= 5; ++c )
    {
      long long w = c < 4 ? 8 : 16;
      if ( (long long)value < -(1LL << (w - 1)) || (long long)value >= (1LL << w) )
        classes &= ~(1u << c);
    }
    kind = rep_kind(classes ? classes : n->classes, n->sign);
  }
  if ( kind < 0 )
    kind = rep_kind(n->classes, n->opcode == 8 ? n->sign : -1);
  if ( kind < 0 && (n->classes & 2u) )
    kind = 1;   /* (void: a call's result dropped) */
  if ( n->opcode == 19 && l >= 0 && !(t->node[l].kind & ~0xff) && kind >= 0 && !(kind & ~0xff) )
  {
    /* (a read of an address of an integer kind (a constant, an integer expression): make_indirection takes a pointer
       operand, so the address was cast to a pointer to the read's type (the backend retyped it in place,
       types_compatible 00489a91), when its classes have that pointer's) */
    int c = inv_inst_kind_class(INV_POINTER | kind);
    if ( c >= 0 && c < 32 && (g->node[n->left].classes & 1u << c) )
      t->node[l].kind = INV_POINTER | kind;
    else if ( c >= 0 && t->node[l].opcode == OP_CONST )
    {
      /* (an integer constant read through, its classes no pointer's: a value a register held, e.g. the reuse list's for
         an address register loaded from a data register's temporary, was an integer the source cast to the pointer:
         the cast constant, `*(T *) c`, as opt_freq kept it an integer, alloc_expression 00403754; traced:
         analysis/phase12/traces/temp-class-v1.txt, cast_read's MOVE.L #c,D7 ; MOVE.L D7,A0) */
      t->node[l].kind = INV_POINTER | kind;
      t->node[l].flags |= 0x100;
    }
  }
  if ( kind >= 0 && (n->opcode == 16 || n->opcode == 17 || (n->opcode >= 74 && n->opcode <= 77) || (n->opcode >= 80 && n->opcode <= 85)) )
  {
    /* (an operator C gives arithmetic operands only: unary - and ~, *, /, %, <<, >>, &, ^, | (C90 6.3.3.3, 6.3.5,
       6.3.7, 6.3.10-6.3.12): a register operand of a pointer kind there was converted in the source (a cast) and the
       backend retyped it in place (backend_convert_expression_type 00489c3c: types_compatible 00489a91, the same
       size): that operand the node's kind) */
    int k, ops[2] = {l, r}, size = class_size_bytes_gen((unsigned int)inv_inst_kind_class(kind));
    const InvType *own = inv_inst_kind_type(kind);
    for ( k = 0; k < 2 && own && !own->derivation_count; ++k )
    {
      const InvType *operand = ops[k] >= 0 ? inv_inst_kind_type(t->node[ops[k]].kind) : 0;
      if ( operand && operand->derivation_count && t->node[ops[k]].opcode == 10
           && class_size_bytes_gen((unsigned int)inv_inst_kind_class(t->node[ops[k]].kind)) == size )
        t->node[ops[k]].kind = kind;
    }
  }
  if ( n->opcode >= 86 && n->opcode <= 91 && l >= 0 && r >= 0 && !(t->node[l].kind & ~0x1f) && !(t->node[r].kind & ~0x1f)
       && !inv_rules_off("gen_signed_compare_pointer") )
  {
    /* (a signed comparison of a pointer read: construct_86_91 converts a compared pointer to the unsigned integer like
       it (integer_type_like(.., 0): an unsigned compare), so a signed one compares the source's casts, `(long) add >=
       (long) IC[i + 1]` (the recorded example's BGE; traced: the original compiler trace
       backend_convert_expression_type 00489c3c retypes the read in place, flag 4 and the pointer's class 0x0b; the
       comparison's signedness its operands' kinds, signed integers both) */
    int q;
    for ( q = 0; q < 2; ++q )
    {
      InvTreeNode *o = &t->node[q ? r : l];
      const InvType *k = inv_inst_kind_type(o->kind);
      int pk = o->opcode == OP_INDIRECT && o->left >= 0 ? inv_inst_pointee_kind(t->node[o->left].kind) : -1;
      const InvType *e = pk >= 0 ? inv_inst_kind_type(pk) : 0;   /* (the element the address points to) */
      if ( o->opcode == OP_INDIRECT && !(o->flags & 4) && k && (k->derivation_count || (e && e->derivation_count))
           && class_size_bytes_gen((unsigned int)inv_inst_kind_class(o->kind)) == 4 )
        o->kind = 4, o->flags |= 4, o->converted = 0x0b;
    }
  }
  if ( n->opcode >= 86 && n->opcode <= 91 && l >= 0 && r >= 0 )
  {
    /* a comparison (crunch's narrowed_comparison: both operands of one class and signedness) of a constant whose printed
       sign is open (inv_gen_sign_open: the adapter's text): the constant the other operand's type */
    int q;
    for ( q = 0; q < 2; ++q )
    {
      int c = q ? r : l, o = q ? l : r, oc = inv_inst_kind_class(t->node[o].kind);
      const InvType *other = inv_inst_kind_type(t->node[o].kind);
      if ( t->node[c].opcode == 8 && g->node[q ? n->right : n->left].sign < 0 && t->node[o].opcode != 8 && oc >= 0 && oc < 32
           && other && !other->derivation_count && (g->node[q ? n->right : n->left].classes & 1u << oc) )
        t->node[c].kind = t->node[o].kind;   /* (an integer's; a pointer compared with a constant: the null pointer's 0) */
    }
    for ( q = 0; q < 2 && !inv_rules_off("gen_compare_read_class"); ++q )
    {
      /* (a read through a constant address (a cast's: no declaration types it) of the other operand's class among its
         classes: crunch's narrowed_comparison compares both operands in one class, a byte compare CMP.B (A0),D6 of an
         unsigned char variable reads an unsigned char, a signed read promotes both (MOVE.B 0x206A92,D1 / EXT.W D1 /
         CMP.W D1,D0); the read the other operand's kind, its pointer to it.  Traced: the original compiler trace
         a comparison with a volatile byte at an absolute address) */
      int c = q ? r : l, o = q ? l : r, oc = inv_inst_kind_class(t->node[o].kind), a = t->node[c].left;
      const InvType *other = inv_inst_kind_type(t->node[o].kind);
      if ( t->node[c].opcode == OP_INDIRECT && a >= 0 && t->node[a].opcode == OP_CONST && t->node[o].opcode != OP_CONST && oc >= 0 && oc < 32
           && other && !other->derivation_count && t->node[c].kind != t->node[o].kind && !(t->node[o].kind & ~0xff)
           && (g->node[q ? n->right : n->left].classes & 1u << oc) )
        t->node[c].kind = t->node[o].kind, t->node[a].kind = INV_POINTER | (t->node[o].kind & 0x7f) | (t->node[a].kind & 0x80);
    }
  }
  if ( l >= 0 && r >= 0 && n->opcode == OP_ADD && kind >= 0 && inv_inst_kind_type(kind) && !inv_inst_kind_type(kind)->derivation_count
       && !inv_rules_off("gen_integer_sum_pointer_cast") )
  {
    /* (an integer sum with an operand of a pointer kind: construct_72 0040d422 types a pointer plus an integer the
       pointer and scales the integer, so the source cast the pointer to an integer first, `(long) IC[i] + 0x1F0000`
       (the recorded example, the constant unscaled under a signed compare): backend_convert_expression_type 00489c3c
       retypes the read in place, flag 4 and the pointer's class 0x0b at +0x2c, the cast's 0x100) */
    int q;
    for ( q = 0; q < 2; ++q )
    {
      InvTreeNode *o = &t->node[q ? r : l];
      const InvType *k = inv_inst_kind_type(o->kind);
      if ( k && k->derivation_count && o->opcode == OP_INDIRECT && class_size_bytes_gen((unsigned int)inv_inst_kind_class(o->kind)) == 4 )
        o->kind = kind, o->flags |= 0x104, o->converted = 0x0b;
    }
  }
  if ( l >= 0 && r >= 0 && (n->opcode == OP_SUB || (n->opcode >= OP_MUL && n->opcode <= OP_MUL_WORDS) || (n->opcode >= 80 && n->opcode <= 85)) )
  {
    /* (an operand of a pointer kind where the operation takes none: ccm1q_construct_73 0040ed6a subtracts two pointers
       as their addresses divided by the element's size (ccm1q_construct_75 with exact division), and a product, a
       quotient, a shift or a bit operation takes arithmetic operands alone (arithmetic_conversion_code 00487c47 zero
       for a pointer: the "invalid type" message); the code has neither the division nor a pointer there, so the
       source cast the pointer to an integer (its address, convert_for_address): an explicit cast to int, the node
       an int's) */
    int q, *side, sides = 0;
    for ( q = 0; q < 2; ++q )
    {
      const InvType *k;
      side = q ? &r : &l;
      k = inv_inst_kind_type(t->node[*side].kind);
      sides += k && k->derivation_count;
    }
    if ( n->opcode != OP_SUB || sides == 2 )
      for ( q = 0; q < 2; ++q )
      {
        const InvType *k;
        int y;
        side = q ? &r : &l;
        k = inv_inst_kind_type(t->node[*side].kind);
        if ( pointer_sum_cast(t, *side) )
          continue;   /* (a pointer plus a constant there: the pointer cast before the sum, the bytes unscaled) */
        if ( !k || !k->derivation_count )
          continue;
        if ( (y = inv_inst_tree_add(t, OP_CONVERT, 4, 0, *side, -1)) < 0 )
          return -1;
        t->node[y].flags |= 0x100;
        *side = y;
        if ( kind >= 0 && inv_inst_kind_type(kind) && inv_inst_kind_type(kind)->derivation_count )
          kind = 4;
      }
  }
  if ( (n->opcode >= OP_ADD && n->opcode <= OP_DIV) && floating_of(kind) )
  {
    /* (a floating operation's operands: make_binary_converted 0040c8a4 lines 19-22 convert both to
       arithmetic_conversion_code 00487c47's type, the wider one (a double beside a float: double), a CONVERT node or,
       for a constant, backend_convert_expression_type 00489c3c's folded one, its value widened (constants hold a
       double's words; lines 296-308 narrow only for a target of width 4).  So the operation is a double when an
       operand other than an open literal is; a literal whose words both classes read takes the operation's kind, a
       float-typed frame read or an operation of them the double's (floating_double); a float literal under a double
       operation is no preimage: the image holds the widened double's words, its double reading the literal.  Traced:
       the original compiler trace analysis/phase12/traces/float-kinds-v1.txt (`22.0f - sin(x) * 6.1103516f`
       writes DC.L 0x40360000,0 and 0x40187100,0; `f * 0.1` is __stod then __muld)) */
    for ( x = 0; x < 2 && floating_of(kind) == 6 && (n->classes & 1u << 9); ++x )
    {
      int k = x ? r : l;
      const InvGenNode *o = (x ? n->right : n->left) >= 0 ? &g->node[x ? n->right : n->left] : 0;
      if ( k >= 0 && floating_of(t->node[k].kind) == 7 && !(o && o->opcode == 8 && (o->classes & 1u << 8)) )
        kind = 7;   /* (a double operand, not a literal whose words a float's class reads too: that one takes the
                       operation's kind) */
    }
    for ( x = 0; x < 2; ++x )
    {
      int k = x ? r : l;
      const InvGenNode *o = (x ? n->right : n->left) >= 0 ? &g->node[x ? n->right : n->left] : 0;
      int literal = k >= 0 && o && o->opcode == 8 && (o->form == 'L' || o->form == 'f');
      if ( k < 0 || !floating_of(t->node[k].kind) || floating_of(t->node[k].kind) == floating_of(kind) )
        continue;
      if ( literal && (o->classes & 1u << (floating_of(kind) == 6 ? 8 : 9)) )
        t->node[k].kind = floating_of(kind), t->node[k].value2 = floating_of(kind) == 7 ? o->value2 : 0;   /* (a literal of either class: the operation's) */
      else if ( !(floating_of(kind) == 7 && !literal && floating_double(g, x ? n->right : n->left, t, k)) )
        return -1;
    }
  }
  if ( (n->opcode >= OP_ADD && n->opcode <= OP_DIV) && floating_of(kind) && l >= 0 && r >= 0 && t->node[l].opcode == OP_CONVERT
       && t->node[r].opcode == OP_CONVERT && t->node[l].left >= 0 && t->node[r].left >= 0
       && !floating_of(t->node[t->node[l].left].kind) && !floating_of(t->node[t->node[r].left].kind)
       && !inv_rules_off("gen_floating_operation_cast") )
    t->node[l].flags |= 0x100;   /* (a floating operation of two integers each converted: make_binary_converted 0040c8a4
                                    gives two integers an integer's common type (arithmetic_conversion_code 00487c47), so
                                    the source cast one, the other converted to it: `(double) percent / (END - 0x404000)`,
                                    __sltod twice, __divd; either operand's cast gives this tree, the left's printed.
                                    Traced: the original compiler trace the recorded example) */
  if ( (n->opcode == OP_ASSIGN || (n->opcode >= OP_ADD_ASSIGN && n->opcode <= OP_DIV_ASSIGN)) && l >= 0 && r >= 0
       && floating_of(t->node[l].kind) | floating_of(t->node[r].kind) )
  {
    /* (a floating assignment: make_assignment 0040f033 converts the value to the destination's type (=, line 129:
       convert_for_assignment 0040bcb5) or to the common type with it (+= -= *= /=, lines 219-221 and 286-299:
       arithmetic_conversion_code, the wider), a CONVERT node when they differ; so beside a double destination the
       value is a double, and a plain assignment's destination is the value's type: a float-typed side (a read through
       a register, a value of such reads and literals) is the double's (floating_double), a float literal or a
       declared float there no preimage) */
    const InvGenNode *o = &g->node[n->right];
    int q, side[2] = {l, r}, gside[2] = {n->left, n->right}, wide = floating_of(t->node[l].kind) == 7
        || floating_of(kind) == 7   /* (the assignment's own class: its destination's type) */
        || (n->opcode == OP_ASSIGN && floating_of(t->node[r].kind) == 7 && !(o->opcode == 8 && (o->classes & 1u << 8)));
    for ( q = 0; wide && q < 2; ++q )
      if ( floating_of(t->node[side[q]].kind) == 6 && !floating_double(g, gside[q], t, side[q]) )
        return -1;
    if ( wide && n->opcode == OP_ASSIGN && floating_of(kind) == 6 && (n->classes & 1u << 9) )
      kind = t->node[l].kind;   /* (the assignment the destination's type, make_assignment) */
    else if ( wide && n->opcode == OP_ASSIGN && floating_of(kind) == 6 )
      return -1;   /* (a double value in a float assignment: no conversion node) */
  }
  if ( n->opcode == OP_CONVERT && l >= 0 && floating_of(kind) == 6 && floating_of(t->node[l].kind) == 6 )
    floating_double(g, n->left, t, l);   /* (a conversion to float of a float-typed operand: backend_convert_expression_type
                                            00489c3c makes no node between equal types (its line 133), so a free
                                            operand is the double __dtos converts; a declared one stays (a qualifier's
                                            conversion)) */
  if ( n->opcode == 19 && kind >= 0 && l >= 0 && t->node[l].opcode == OP_ADD && inv_inst_kind_class(kind) != 19
       && inv_inst_pointee_kind(t->node[l].kind) >= 0 && inv_inst_kind_class(inv_inst_pointee_kind(t->node[l].kind)) == 19
       && inv_inst_pointer_kind_of(kind) >= 0 )
  {
    /* (a scalar read at a structure's bytes no member of its size starts at (a byte of a wider member): the source's
       cast of the address, `*(T *) ((char *) &s + n)`; the sum typed so, its cast explicit) */
    t->node[l].kind = inv_inst_pointer_kind_of(kind), t->node[l].flags |= 0x100;
  }
  if ( n->opcode == OP_CONVERT && l >= 0 && floating_of(kind) && inv_inst_kind_type(t->node[l].kind)
       && inv_inst_kind_type(t->node[l].kind)->derivation_count && !pointer_sum_cast(t, l) )
  {
    /* (a pointer converted to a floating type: backend_convert_expression_type 00489c3c refuses it ("cannot convert
       between floats and pointers", its line 233), so the source cast the pointer to an integer first; a pointer sum
       with a constant the integer sum, pointer_sum_cast) */
    int y = inv_inst_tree_add(t, OP_CONVERT, 4, 0, l, -1);
    if ( y < 0 )
      return -1;
    t->node[y].flags |= 0x100, l = y;
  }
  if ( ((n->opcode >= OP_ADD && n->opcode <= OP_DIV) || n->opcode == 80 || (n->opcode >= 83 && n->opcode <= 85)) && kind >= 0
       && !(kind & ~0xff) && (kind & 0x0f) >= 2 && (kind & 0x0f) <= 5 && !inv_rules_off("gen_constant_operand_kind") )
  {
    /* (an integer operation's constant operand: make_binary_converted 0040c8a4 converts both operands to the common type,
       normalize_constant retyping a constant in place, so a narrower constant (the classes' first fit, `MOVEQ.L #7,D0`
       taking a char) is the operation's type; codexp of a char constant under an int sum has no rule ("coding").
       Traced: the front end's `7 + *HWD.Cursor` (72:4 (CONST:4 7) ...), the original compiler trace
       analysis/phase12/traces/constant-operand-v1.txt) */
    int q, ops[2] = {l, r}, c = inv_inst_kind_class(kind), gs[2] = {n->left, n->right};
    for ( q = 0; q < 2; ++q )
      if ( ops[q] >= 0 && t->node[ops[q]].opcode == OP_CONST && !(t->node[ops[q]].flags & 8) && !(t->node[ops[q]].kind & ~0xff)
           && (t->node[ops[q]].kind & 0x0f) >= 2 && (t->node[ops[q]].kind & 0x0f) < (kind & 0x0f) && c >= 0 && c < 32 && gs[q] >= 0
           && (g->node[gs[q]].classes & 1u << c) )
        t->node[ops[q]].kind = kind;
  }
  if ( n->opcode == OP_CONVERT && l >= 0 && t->node[l].opcode == OP_CONVERT && floating_of(kind) && floating_of(t->node[l].kind)
       && !inv_rules_off("gen_conversion_chain_cast") )
    t->node[l].flags |= 0x100;   /* (a floating conversion of a floating conversion: backend_convert_expression_type 00489c3c converts
                                    a value to the floating target in one node (a helper's: __sltod for a long's double), so the
                                    inner one is the source's cast below an implicit one, `(float) L / 3600000.0`: __sltos then
                                    __stod.  (Integer chains are construct_74's half-width product's, implicit.)  Traced:
                                    the original compiler trace analysis/phase12/traces/conversion-chain-v1.txt) */
  if ( (n->opcode == OP_RSHIFT || n->opcode == OP_LSHIFT) && l >= 0 && inv_ccm1q_construct_81_82_explicit(t, l) && !inv_rules_off("construct_81_82_cast") )
    t->node[l].flags |= 0x100;   /* (a shift's operand converted other than by its promotion: the source's cast) */
  if ( (n->opcode == OP_RSHIFT || n->opcode == OP_LSHIFT) && r >= 0 && n->right >= 0 && t->node[r].opcode == OP_CONST && !(t->node[r].flags & 8)
       && (x = inv_ccm1q_construct_81_82_count_kind()) >= 0 && inv_inst_kind_class(x) >= 0 && inv_inst_kind_class(x) < 32
       && (g->node[n->right].classes & 1u << inv_inst_kind_class(x)) )
    t->node[r].kind = x;   /* (a constant count: construct_81_82's conversion to shift_count_type) */
  if ( n->opcode == OP_PUSH && (x = inv_convert_call_argument_explicit(t, l)) >= 0 )
    t->node[x].flags |= 0x100;   /* (an argument converted other than by its promotion: the source's cast) */
  if ( n->opcode == OP_ASSIGN && l >= 0 && r >= 0 && (t->node[r].opcode == 12 || t->node[r].opcode == 13) && (t->node[r].flags & 4)
       && t->node[r].converted != 0x0b && inv_inst_kind_type(t->node[l].kind) && inv_inst_kind_type(t->node[l].kind)->derivation_count )
    t->node[r].kind = t->node[l].kind;   /* (gen_temporary_data_address: the integer cast to the destination's pointer) */
  if ( n->opcode == OP_ASSIGN && (x = inv_make_assignment_explicit(t, r)) >= 0 )
    t->node[x].flags |= 0x100;   /* (a value converted below the assignment's conversion: the source's cast) */
  if ( (n->opcode == OP_ADD || n->opcode == OP_AND || n->opcode == OP_XOR || n->opcode == OP_OR) && l >= 0 && r >= 0 )
  {
    /* (an operand converted below the operator's arithmetic conversion: the source's cast, make_binary_converted 0040c8a4) */
    if ( (x = inv_make_binary_converted_explicit(t, l)) >= 0 )
      t->node[x].flags |= 0x100;
    if ( (x = inv_make_binary_converted_explicit(t, r)) >= 0 )
      t->node[x].flags |= 0x100;
  }
  op = n->opcode;
  if ( (op == OP_SUB || op == OP_ADD) && kind >= 0 && floating_of(kind) && l >= 0 && r >= 0 && !inv_rules_off("gen_floating_sum_form") )
  {
    /* (a floating difference as the front end builds it: ccm1q_construct_73 0040ed6a makes a - b construct_72(a,
       make_negate(b)), an ADD of the negation, and make_binary_folded 0040c91a swaps a constant first operand second;
       opt_fold leaves a floating sum so (crunch then calls __subd for x + -y, `c - x * y`'s __subd(c, product); traced:
       the original compiler trace analysis/phase12/traces/floating-sum-v1.txt).  A difference of a constant
       right operand stays: its negation folds into the literal, an __addd the code would have.  the recorded example) */
    int y;
    if ( op == OP_SUB && !(t->node[r].opcode == OP_CONST && !(t->node[r].flags & 8)) )
    {
      if ( (y = inv_inst_tree_add(t, OP_NEG, kind, 0, r, -1)) < 0 )
        return -1;
      r = y, op = OP_ADD;
    }
    if ( op == OP_ADD && t->node[l].opcode == OP_CONST && !(t->node[l].flags & 8) && t->node[r].opcode != OP_CONST )
      y = l, l = r, r = y;
  }
  if ( kind < 0 || (x = inv_inst_tree_add(t, op, kind, value, l, r)) < 0 )
    return -1;
  t->node[x].flags = n->flags | (data_address ? 0x104 : 0), t->node[x].value2 = value2;
  if ( (op == OP_ASSIGN || (op >= OP_EQ && op <= OP_GE)) && inv_gen_homes )
  {
    /* (a compared or assigned value, a variable's whole read (its declared kind, not a narrowed register read) narrowed:
       case 0x19's; a switch's selector narrowed is the switch's own) */
    int q, ops[2] = {l, r}, v;
    for ( q = op == OP_ASSIGN; q < 2; ++q )
      if ( ops[q] >= 0 && t->node[ops[q]].opcode == OP_CONVERT && (v = t->node[ops[q]].left) >= 0 && t->node[v].opcode == OP_REG
           && t->node[v].value >= 0 && t->node[v].value < 16 && inv_gen_homes->reg[t->node[v].value] > 0x1000
           && t->node[v].kind == inv_inst_type_kind((const InvType *)(inv_gen_homes->reg[t->node[v].value] + 24)) )
        inv_backend_convert_expression_type_widened_narrowing(t, ops[q], op == OP_ASSIGN && l >= 0 ? t->node[l].kind : -1);
  }
  if ( data_address )
    t->node[x].converted = inv_inst_kind_class(4);   /* (+0x2c: the integer's class, gen_temporary_data_address) */
  return inv_gen_reads_realize(t, x, n->reads) < 0 ? -1 : x;
}

/* the generation memos' order of the state's inputs the pending register choice reads besides the busy registers (the
   memos key those): the blocked registers, the known flag, the wanted register
   (inv_backend_match_operand_rule_list_pending_register; inst's unassigned_variants and load_slot read them).  O(1) */
int inv_gen_state_order(const InvGenState *a, const InvGenState *b)
{
  if ( a->blocked != b->blocked )
    return a->blocked < b->blocked ? -1 : 1;
  if ( a->known != b->known )
    return a->known - b->known;
  return a->wanted - b->wanted;
}
