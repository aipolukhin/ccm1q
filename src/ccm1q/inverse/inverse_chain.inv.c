/* The chain (inverse.h): one function between the inverses of the middle passes, its
   blocks and actions as an InvFlow whose expression actions and exits hold tree
   descriptions in the chain's pool (InvFlowItem.tree, InvFlowBlock.exit_tree). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_chain_add(InvChain *c, const InvTree *t)
{
  if ( c->ntrees >= c->capacity )
    return -1;
  c->tree[c->ntrees] = *t;
  return c->ntrees++;
}

void inv_chain_remove(InvChain *c, int item)
{
  InvFlow *f = &c->flow;
  int k;
  for ( k = item; k + 1 < f->nitems; ++k )
    f->item[k] = f->item[k + 1];
  --f->nitems;
}

int inv_chain_insert(InvChain *c, int item, const InvFlowItem *x)
{
  InvFlow *f = &c->flow;
  int k;
  if ( f->nitems >= INV_FLOW_ITEMS )
    return -1;
  for ( k = f->nitems; k > item; --k )
    f->item[k] = f->item[k - 1];
  f->item[item] = *x;
  ++f->nitems;
  return item;
}

extern void __cdecl make_pointer_type(const InvType *source, InvType *destination) __asm__("FUN_00486adc");
extern InvType *__cdecl integer_type_like(const InvType *type, int signed_requested) __asm__("FUN_0041fe5a");
extern int __cdecl low_part_offset(const InvType *part, const InvType *whole) __asm__("FUN_00434431");
extern int __cdecl backend_type_size_bytes(const InvType *type) __asm__("FUN_004866cd");

/* the concrete kinds a kind stands for: a set's members, a family's target (for
   INV_KIND_POINTER_TO make_pointer_type of it), else the kind */
static int concrete_kinds(int kind, int *out, int max)
{
  InvType pointer;
  int n = 0;
  if ( kind >= 0 && (kind & INV_KIND_SET) )
  {
    const int *members;
    int m = inv_inst_kind_set_members(kind, &members), q;
    for ( q = 0; q < m && n < max; ++q )
      n += concrete_kinds(members[q], out + n, max - n);
    return n;
  }
  if ( inv_kind_family(kind) )
  {
    int target = INV_KIND_FAMILY_TARGET(kind);
    if ( kind & INV_KIND_POINTER_TO )
    {
      make_pointer_type(inv_inst_kind_type(target), &pointer);
      target = inv_inst_type_kind(&pointer);
    }
    out[0] = target;
    return max > 0;
  }
  out[0] = kind;
  return max > 0;
}

/* the kind a pointer kind points to (base_step: one derivation less), -1 */
static int pointee_kind(int kind)
{
  const InvType *p;
  InvType out;
  if ( kind < 0 || (kind & (INV_KIND_SET | INV_KIND_RETYPED)) || !(p = inv_inst_kind_type(kind))->derivation_count )
    return -1;
  out = *p;
  out.derivation_count = p->derivation_count - 1;
  out.derivation_index = p->derivation_index >= 0 ? p->derivation_index + 1 : 0;
  if ( !out.derivation_count && (out.kind_qualifiers & 0x0f) >= 1 && (out.kind_qualifiers & 0x0f) <= 8 )
    out.derivation_table = 0, out.derivation_index = 0;
  return inv_inst_type_kind(&out);
}

/* types alike but for the volatile and const qualifiers (0xc0 of the kind byte: a read
   is retyped after the dereference) */
static int alike(const InvType *x, const InvType *y)
{
  return (x->kind_qualifiers & ~0xc0) == (y->kind_qualifiers & ~0xc0) && x->derivation_count == y->derivation_count
         && x->derivation_index == y->derivation_index && x->derivation_table == y->derivation_table;
}

/* a node's kind among its preimages' (the recompilation decides the rest): a variable's
   make_variable_node kind (`natural`, no cast) when it is one of them and, under an
   INDIRECT, points to the INDIRECT's type but for qualifiers; else under an INDIRECT a
   pointer to its type (make_indirection's result is its operand's pointee: a cast's
   type), exactly or but for qualifiers; else the first */
static int chosen_kind(int kind, int indirect_kind, int natural)
{
  int kinds[16], n = concrete_kinds(kind, kinds, 16), q, p;
  if ( n <= 0 )
    return kind;
  if ( natural >= 0 && (kind == natural || ((kind & (INV_KIND_SET | INV_KIND_RETYPED)) && inv_inst_kind_in(kind, natural))) )
  {
    if ( indirect_kind < 0 )
      return natural;
    if ( (p = pointee_kind(natural)) >= 0 && alike(inv_inst_kind_type(p), inv_inst_kind_type(indirect_kind)) )
      return natural;
  }
  if ( indirect_kind >= 0 )
  {
    for ( q = 0; q < n; ++q )
      if ( kinds[q] >= 0 && inv_make_variable_node_is_pointer_to(inv_inst_kind_type(kinds[q]), inv_inst_kind_type(indirect_kind)) )
        return kinds[q];
    for ( q = 0; q < n; ++q )
      if ( kinds[q] >= 0 && (p = pointee_kind(kinds[q])) >= 0 && alike(inv_inst_kind_type(p), inv_inst_kind_type(indirect_kind)) )
        return kinds[q];
  }
  return kinds[0];
}

static int same_type(int a, int b)
{
  const InvType *x = inv_inst_kind_type(a), *y = inv_inst_kind_type(b);
  return a == b || (x->kind_qualifiers == y->kind_qualifiers && x->derivation_count == y->derivation_count
                    && x->derivation_index == y->derivation_index && x->derivation_table == y->derivation_table);
}

void *malloc(unsigned int size);
int write(int fd, const void *buffer, unsigned int size);
int inv_chain_debug;
static int strlen_local(const char *t)
{
  int n = 0;
  while ( t[n] )
    ++n;
  return n;
}
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");

/* an anonymous front-end temporary (INV_TEMPORARY | id: make_temporary's "_t_%d", whose
   identity is not in the code) as an entry of its own: flags +8 0x400000, storage +0x14
   96, the type at +0x18, the name at +0x30 (what the printer reads of make_temporary's) */
#define TEMPORARIES 1024
static int temporary_id[TEMPORARIES], temporary_entry_of[TEMPORARIES], temporaries;
static int temporary_entry(int id, const InvType *type)
{
  int k;
  char *e;
  for ( k = 0; k < temporaries; ++k )
    if ( temporary_id[k] == id )
      return temporary_entry_of[k];
  if ( temporaries >= TEMPORARIES || !(e = (char *)malloc(128)) )
    return 0;
  for ( k = 0; k < 128; ++k )
    e[k] = 0;
  *(int *)(e + 8) = 0x400000;
  e[0x14] = 96;
  *(InvType *)(e + 0x18) = *type;
  lib_sprintf(e + 0x30, "_t_%d", id & 0xffffff);
  temporary_id[temporaries] = id, temporary_entry_of[temporaries] = (int)e;
  return temporary_entry_of[temporaries++];
}

/* a scalar integer kind (char .. long, no derivation) */
static int integer_kind(int kind)
{
  const InvType *t;
  if ( kind < 0 || (kind & (INV_KIND_SET | INV_KIND_RETYPED)) )
    return 0;
  t = inv_inst_kind_type(kind);
  return !t->derivation_count && (t->kind_qualifiers & 0x0f) >= 2 && (t->kind_qualifiers & 0x0f) <= 5;
}

/* an operator whose operands the front end requires integral (a shift, a bitwise
   operator, *, /, %, ~; a conversion to an integer type) */
static int integer_operator(const InvTree *t, int i)
{
  const InvTreeNode *p;
  if ( i < 0 )
    return 0;
  p = &t->node[i];
  switch ( p->opcode )
  {
    case OP_RSHIFT:
    case OP_LSHIFT:
    case OP_AND:
    case OP_OR:
    case OP_XOR:
    case OP_MUL:
    case OP_DIV:
    case OP_MOD:
    case OP_COMPL:
      return 1;
    case OP_CONVERT:
      return integer_kind(p->kind);
    default:
      return 0;
  }
}

/* a node doing address arithmetic on a pointer operand convert_for_address converted
   (flag 4, no cast): a pointer sum or difference, unless it is an integer sum a cast
   made a pointer (flag 4 on the sum with an integer class: the printer's pointer_operand),
   a pointer += or -= */
static int address_arithmetic(const InvTree *t, int i)
{
  const InvTreeNode *p;
  if ( i < 0 )
    return 0;
  p = &t->node[i];
  if ( p->opcode == OP_ADD || p->opcode == OP_SUB )
    return pointee_kind(p->kind) >= 0 && !((p->flags & 4) && p->converted != 0x0b);
  if ( p->opcode == OP_ADD_ASSIGN || p->opcode == OP_SUB_ASSIGN )
    return pointee_kind(p->kind) >= 0;
  /* a pointer compared or tested (construct_86_91, make_logical_not, TEST): converted too */
  return (p->opcode >= OP_EQ && p->opcode <= OP_GE) || p->opcode == OP_LNOT || p->opcode == OP_TEST;
}

/* t with every kind, flag and value one of its preimages' (top down: a parent's kind
   chosen first): chosen kinds; a variable whose kind is not make_variable_node's (a
   pointer to its entry's type) was cast (0x100); other unknown flags without the bit; a
   value family's own value.  O(nodes) */
static void choose(InvTree *t, int i, int indirect_kind, int parent)
{
  InvTreeNode *n;
  int unknown, natural = -1, narrowing = 0, byte_cast = 0;
  if ( i < 0 )
    return;
  n = &t->node[i];
  unknown = n->flags & INV_FLAG_CAST_UNKNOWN;
  if ( n->opcode == OP_VARIABLE && (n->value & 0xff000000) == INV_TEMPORARY )
  {
    static const InvType int_type = {4, 0, 0, 0};
    int target = inv_kind_family(n->kind) && (n->kind & INV_KIND_POINTER_TO) ? INV_KIND_FAMILY_TARGET(n->kind) : -1;
    n->kind = chosen_kind(n->kind, indirect_kind, -1);
    n->value = temporary_entry(n->value, target >= 0 ? inv_inst_kind_type(target) : &int_type);
  }
  else if ( n->opcode == OP_VARIABLE && inv_ccm_symbol_text_known(n->value) )
  {
    InvType pointer;
    int kinds[16], m = concrete_kinds(n->kind, kinds, 16), q;
    make_pointer_type((const InvType *)(n->value + 0x18), &pointer);
    natural = inv_inst_type_kind(&pointer);
    for ( q = 0; q < m && !integer_kind(kinds[q]); ++q )
      ;
    if ( unknown && integer_operator(t, parent) && q < m )
    {
      /* the address under an integral operator: cast to an integer (the cast's 0x100,
         convert_for_address's 4 and its pointer class) */
      n->kind = kinds[q];
      n->flags = (n->flags & ~(INV_FLAG_CAST_UNKNOWN | INV_FLAG_ADDRESS_UNKNOWN | INV_FLAG_EITHER_ORDER)) | 0x104;
      n->converted = 0x0b;
      choose(t, n->left, -1, i);
      choose(t, n->right, -1, i);
      return;
    }
    n->kind = chosen_kind(n->kind, indirect_kind, natural);
    if ( unknown && (n->flags & 4) && parent >= 0 && t->node[parent].opcode == OP_ADD )
    {
      /* construct_72: a pointer sum's constant is n times the pointer's target size; a
         byte offset the variable's target does not divide was added to it cast to a byte
         pointer ((char *) &v + c: the cast's 0x100) */
      const InvTreeNode *a = &t->node[t->node[parent].left], *b = &t->node[t->node[parent].right], *c = a->opcode == OP_CONST ? a : b;
      int target = backend_type_size_bytes((const InvType *)(n->value + 0x18)), p = pointee_kind(t->node[parent].kind);
      if ( c->opcode == OP_CONST && target > 1 && c->value % target
           && !(p >= 0 && inv_parse_operator_c_typed_at((const InvType *)(n->value + 0x18), c->value, inv_inst_kind_type(p))) )
        byte_cast = 1;   /* (not a member or an element there: those the front end types) */
    }
  }
  else
  {
    /* a set's first member is the form without a cast (00404ec3_repl_auto.inv.c:
       make_variable_node's address, the pointer arithmetic's) */
    int kinds[16], p;
    if ( n->kind >= 0 && (n->kind & INV_KIND_SET) && concrete_kinds(n->kind, kinds, 16) > 0 )
      natural = kinds[0];
    if ( inv_chain_debug && n->opcode == OP_ADD && natural >= 0 )
    {
      char text[300];
      int pk = pointee_kind(natural);
      lib_sprintf(text, "chain ADD: natural %x pointee %x read %x sizes %d %d low part %d\n", natural, pk, indirect_kind,
                  pk >= 0 ? backend_type_size_bytes(inv_inst_kind_type(pk)) : -1, indirect_kind >= 0 ? backend_type_size_bytes(inv_inst_kind_type(indirect_kind)) : -1,
                  pk >= 0 && indirect_kind >= 0 ? low_part_offset(inv_inst_kind_type(indirect_kind), inv_inst_kind_type(pk)) : -9);
      write(2, text, strlen_local(text));
    }
    if ( natural >= 0 && n->opcode == OP_ADD && indirect_kind >= 0 && n->left >= 0 && n->right >= 0
         && (t->node[n->left].opcode == OP_CONST || t->node[n->right].opcode == OP_CONST) && (p = pointee_kind(natural)) >= 0
         && integer_kind(p) && integer_kind(indirect_kind)
         && backend_type_size_bytes(inv_inst_kind_type(p)) > backend_type_size_bytes(inv_inst_kind_type(indirect_kind))
         && low_part_offset(inv_inst_kind_type(indirect_kind), inv_inst_kind_type(p))
              == t->node[t->node[n->left].opcode == OP_CONST ? n->left : n->right].value )
      n->kind = natural, narrowing = 1;   /* a narrowing conversion's read of the low part
                                             (backend_convert_expression_type): the address keeps its type */
    else
      n->kind = chosen_kind(n->kind, indirect_kind, -1);
  }
  if ( n->opcode == OP_ADD && indirect_kind >= 0 && n->left >= 0 && n->right >= 0 && pointee_kind(n->kind) >= 0 )
  {
    /* p->m (parse_postfix_expression 0043e553 through a pointer read: construct_72 0040d422's sum typed a pointer to the
       member's type, the pointer read converted for the address): the sum still typed as the pointer read, a member of
       the read's type at the constant (traced: truth_dump, analysis/phase12/traces/member-pointer-v1.txt) */
    const InvTreeNode *a = &t->node[n->left], *b = &t->node[n->right], *c = a->opcode == OP_CONST ? a : b, *v = c == a ? b : a;
    InvType pointer;
    int k;
    if ( c->opcode == OP_CONST && v->opcode == OP_INDIRECT && pointee_kind(v->kind) >= 0 && same_type(v->kind, n->kind)
         && !alike(inv_inst_kind_type(pointee_kind(n->kind)), inv_inst_kind_type(indirect_kind))
         && inv_parse_operator_c_typed_at(inv_inst_kind_type(pointee_kind(v->kind)), c->value, inv_inst_kind_type(indirect_kind)) )
    {
      make_pointer_type(inv_inst_kind_type(indirect_kind), &pointer);
      if ( (k = inv_inst_type_kind(&pointer)) >= 0 )
        n->kind = k, n->flags &= ~0x100;
    }
  }
  n->flags &= ~(INV_FLAG_CAST_UNKNOWN | INV_FLAG_ADDRESS_UNKNOWN | INV_FLAG_EITHER_ORDER | inv_flags_unknown(n->flags));
  if ( n->opcode == OP_INDIRECT && parent >= 0 && t->node[parent].opcode == OP_ADD && pointee_kind(t->node[parent].kind) >= 0
       && pointee_kind(n->kind) >= 0 && !(n->flags & 0x100) )
    n->flags |= 4, n->converted = 0x0b;   /* (construct_72 0040d422's pointer sum: its pointer operand read and converted
                                             for the address, convert_for_address's flag 4 and the pointer's class) */
  if ( byte_cast )
    n->flags |= 0x100;
  if ( unknown && n->opcode == OP_ADD && n->left >= 0 && n->right >= 0 && !narrowing )
  {
    /* ADD(CONST c, VAR v) (the variable converted for the address, flag 4): a cast unless
       the front end types the access at c into v as the sum's targets (an element, a
       member) */
    const InvTreeNode *a = &t->node[n->left], *b = &t->node[n->right], *c = a->opcode == OP_CONST ? a : b, *v = c == a ? b : a;
    int p = pointee_kind(n->kind);
    if ( c->opcode == OP_CONST && v->opcode == OP_VARIABLE && inv_ccm_symbol_text_known(v->value) && p >= 0 )
      natural = inv_parse_operator_c_typed_at((const InvType *)(v->value + 0x18), c->value, inv_inst_kind_type(p)) ? n->kind : -1;

    if ( natural < 0 )
      n->flags |= 0x100;
  }
  else if ( unknown && natural >= 0 && !narrowing && !(n->flags & 4) && !same_type(n->kind, natural) )
  {
    /* not the form without a cast: a cast's type, unless the front end types the access
       at 0 into the variable so (its first element, a member at 0: the address keeps the
       variable's own type, the member access retypes the read) */
    int p = pointee_kind(n->kind);
    const InvType *declared = n->opcode == OP_VARIABLE ? (const InvType *)(n->value + 0x18) : 0;
    int aggregate = declared && (declared->derivation_count || (declared->kind_qualifiers & 0x0f) == 10 || (declared->kind_qualifiers & 0x0f) == 12);
    if ( !(aggregate && p >= 0 && inv_parse_operator_c_typed_at(declared, 0, inv_inst_kind_type(p))) )
      n->flags |= 0x100;
    else
      n->kind = natural;
  }
  choose(t, n->left, n->opcode == OP_INDIRECT ? n->kind : -1, i);
  choose(t, n->right, -1, i);
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && (t->node[n->left].opcode == OP_CONST || integer_operator(t, n->left))
       && pointee_kind(t->node[n->left].kind) >= 0 && !(t->node[n->left].flags & 0x100)
       && !alike(inv_inst_kind_type(pointee_kind(t->node[n->left].kind)), inv_inst_kind_type(n->kind)) )
  {
    /* *(T *) N, *(T *) (a & b): the cast folded into the constant or the integer operator (the parser types neither a
       pointer: fold, a conversion of one size in place), make_indirection types the read T; the pointer kind is one of a
       signature (inst prints every pointer alike), so it is a pointer to the read's type (a compiler's own tree has
       it so already, its qualifiers kept) */
    InvType pointer;
    int k;
    make_pointer_type(inv_inst_kind_type(n->kind), &pointer);
    if ( (k = inv_inst_type_kind(&pointer)) >= 0 && inv_inst_kind_signature(k) == inv_inst_kind_signature(t->node[n->left].kind) )
      t->node[n->left].kind = k;
  }
  if ( unknown && n->opcode == OP_INDIRECT && n->left >= 0 && !((n->flags & 4) && address_arithmetic(t, parent)) )
  {
    /* make_indirection's result is its operand's pointee: another type (but for the
       qualifiers) is a cast's retyping of the read; not a pointer read converted for the
       address arithmetic of a pointer sum (convert_for_address: flag 4, no cast) */
    int p = pointee_kind(t->node[n->left].kind);
    if ( p < 0 || !alike(inv_inst_kind_type(p), inv_inst_kind_type(n->kind)) )
      n->flags |= 0x100;
  }
  if ( n->opcode == OP_CONVERT && n->left >= 0 && integer_kind(n->kind) && pointee_kind(t->node[n->left].kind) >= 0 )
    n->flags |= 0x100;   /* a pointer converted to an integer: only a cast does it */
  if ( integer_operator(t, parent) && n->opcode != OP_CONST && n->opcode != OP_VARIABLE && pointee_kind(n->kind) >= 0 && !(n->flags & 0x100) )
  {
    /* an integral operator's operand typed a pointer: the parser requires integers there ("invalid type for '&'"), so
       the source cast it to the integer like a pointer (a conversion of one size in place, convert_for_address's form:
       0x104, the pointer's class) */
    int k = inv_inst_type_kind(integer_type_like(inv_inst_kind_type(n->kind), 1));
    if ( k >= 0 )
      n->kind = k, n->flags |= 0x104, n->converted = 0x0b;
  }
  if ( n->opcode == OP_CONST && inv_value_family_of(n->kind, n->value2) )
    n->value2 = 0;
}

/* choose on one tree (a statement's front tree outside a chain: the phase 12 core's printing) */
void inv_chain_choose(InvTree *t)
{
  if ( t->root >= 0 )
    choose(t, t->root, -1, -1);
}

/* the trees as compiler nodes: the expression actions' idents and the exits' trees (the
   form the statement reader and the C printer take); the number of trees outside the
   model (no nodes: their actions keep ident 0) */
int inv_chain_nodes(InvChain *c)
{
  InvFlow *f = &c->flow;
  int k, b, missing = 0;
  temporaries = 0;
  for ( k = 0; k < f->nitems; ++k )
    if ( f->item[k].kind == INV_IT_EXPR )
    {
      int t = f->item[k].tree;
      if ( t >= 0 && c->tree[t].root >= 0 )
        choose(&c->tree[t], c->tree[t].root, -1, -1), f->item[k].ident = (int)inv_inst_tree_nodes(&c->tree[t]);
      else
        f->item[k].ident = 0, ++missing;
    }
  for ( b = 0; b < f->nblocks; ++b )
  {
    InvFlowBlock *fb = &f->block[b];
    if ( fb->exit_tree >= 0 && c->tree[fb->exit_tree].root >= 0 )
    {
      InvNode *n;
      choose(&c->tree[fb->exit_tree], c->tree[fb->exit_tree].root, -1, -1);
      n = inv_inst_tree_nodes(&c->tree[fb->exit_tree]);
      fb->tree = (int)n;
      fb->tree_lnot = n->opcode_0a == OP_LNOT ? (int)n->third_24 : -1;
    }
    else if ( fb->tree )
      fb->tree = 0, fb->tree_lnot = -1, ++missing;
  }
  return missing;
}

/* a function's large working set of trees, on the heap once (the core links the compiler image at its fixed addresses:
   static arrays of trees grow its .bss into the loader's segment above it; INV_TREE_NODES fixes a tree's size); never
   freed, a trap when memory is out.  O(n) */
InvTree *inv_chain_trees(unsigned int n)
{
  InvTree *t = calloc(n, (unsigned int)sizeof(InvTree));
  if ( !t )
    __builtin_trap();
  return t;
}
