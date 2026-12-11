/* Inverse of backend_convert_expression_type (00489c3c) for widening integer
   conversions (the integer promotions of the operators: char/short to int, int to
   long), case by case from its branches:

   - the source already of the target's kind byte, without derivations: returned as it
     is (the first test of the function);
   - a constant (opcode 8, not a frame offset): its value folded to the target width
     (0048f6e1) and the node retyped: the source a constant of the same value whose kind
     widens to the target;
   - a register (opcode 10) the target's class fits (00421b71): the node retyped; else,
     and for every other node: retyped when the types are compatible (00489a91), else a
     CONVERT node (opcode 25, make_unary_node) over the source (LABEL_139).

   inv_backend_convert_expression_type_widening returns the sources s with convert(s, target) == b, for the
   integer kinds s may have (the kinds whose arithmetic_conversion_code is the
   target's: what the operators widen). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char empty_conversion_warning_bc __asm__("DAT_004b4f84");

extern int __cdecl arithmetic_conversion_code(const InvType *first, const InvType *second) __asm__("FUN_00487c47");
extern int __cdecl types_compatible(const InvType *first, const InvType *second) __asm__("FUN_00489a91");
extern int __cdecl register_class_fits(const InvType *target, InvNode *node) __asm__("FUN_00421b71");
extern unsigned int __cdecl fold_to_width(unsigned int value, int bits, int signed_requested) __asm__("FUN_0048f6e1");
extern short ccm_type_widths[] __asm__("DAT_004bdb80");   /* bytes, by kind code */
extern unsigned int low_bit_masks_bc[] __asm__("DAT_004b5550");
extern int __cdecl backend_type_class(const InvType *type) __asm__("FUN_00486135");
extern int __cdecl ccm_header_is_integer(const InvType *type) __asm__("FUN_00485a6d");
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);

/* the arithmetic kind bytes a source may have: char, short, int, long, signed and
   unsigned, float, double, long double; plain, const, volatile, const volatile */
static int arithmetic_kinds(int *out)
{
  static const int bases[] = {2, 3, 4, 5, 6, 7, 8};
  int n = 0, b, u, q, f;
  for ( b = 0; b < 7; ++b )
    for ( u = 0; u < (bases[b] <= 5 ? 2 : 1); ++u )
      for ( q = 0; q < 4; ++q )
        for ( f = 0; f < 2; ++f )
          out[n++] = bases[b] | (u ? 0x20 : 0) | (q << 6) | (f ? 0x10 : 0);   /* 0x10: a kind byte bit the
                                                                                 front end sets (0x14, 0x12) */
  return n;
}

static int is_integer_code(int kind)
{
  return (kind & 0xf) >= 2 && (kind & 0xf) <= 5;
}

/* the kind the operators widen a kind to (0 if not arithmetic) */
int inv_inst_pointee_kind(int kind);

int inv_backend_convert_expression_type_promoted_kind(int kind)
{
  const InvType *t = inv_inst_kind_type(kind);
  return arithmetic_conversion_code(t, t);
}

/* register_class_fits(target, REG node) in a child process: it runs the operand
   matcher, whose state the parent keeps */
static int register_fits(int target, const InvTree *t, int i)
{
  int pid = (++inv_inst_fork_counts[INV_FORK_REGISTER_FITS], fork()), status = -1;
  if ( pid == 0 )
  {
    InvTree one;
    InvNode *node;
    InvType target_type = *inv_inst_kind_type(target);
    inv_inst_child_begin();
    one.count = 0;
    one.root = inv_inst_tree_add_like(&one, &t->node[i], -1, -1);
    node = inv_inst_tree_build(&one, one.root);
    _exit(register_class_fits(&target_type, node) ? 0 : 1);
  }
  if ( pid < 0 || waitpid(pid, &status, 0) != pid )
    return 0;
  return status == 0;
}

/* t's subtree i into out (a fresh tree), the root retyped to `kind` (-1: kept) */
static int copy_retyped(InvTree *out, const InvTree *t, int i, int kind, int top)
{
  const InvTreeNode *n = &t->node[i];
  int l = n->left >= 0 ? copy_retyped(out, t, n->left, -1, 0) : -1;
  int r = n->right >= 0 ? copy_retyped(out, t, n->right, -1, 0) : -1;
  int k = inv_inst_tree_add_like(out, n, l, r);
  if ( k >= 0 && top && kind >= 0 )
    out->node[k].kind = kind;
  return k;
}

static int add_source(InvTree *out, int count, int max, const InvTree *t, int i, int kind)
{
  int k;
  InvTree s;
  if ( count >= max )
    return count;
  s.count = 0;
  s.root = copy_retyped(&s, t, i, kind, 1);
  if ( s.root < 0 )
    return count;
  for ( k = 0; k < count; ++k )
    if ( inv_inst_tree_equal(&out[k], out[k].root, &s, s.root) )
      return count;
  out[count] = s;
  return count + 1;
}

static int convert_sources(const InvTree *b, int root, int target, InvTree *out, int max, int promotions_only);

/* the sources of a conversion to `target` from any kind (an assignment's), with kind
   sets (inv_inst_kind_set; match them with inv_inst_tree_matches): the wider kinds through the
   narrowing branches where the node's opcode has one, else retyped (constants fold,
   registers, LABEL_139) */
int inv_backend_convert_expression_type_any(const InvTree *b, int root, int target, InvTree *out, int max)
{
  return convert_sources(b, root, target, out, max, 2);
}

/* the source opcodes 00489c3c narrows by their operands or address (LABEL_95): NEG,
   COMPL, ADD, SUB, >>, &, ^, |, INDIRECT, CONVERT, MUL_BYTES, MUL_WORDS */
static int narrowed_by_operands(int opcode)
{
  return opcode == 16 || opcode == 17 || opcode == 72 || opcode == 74 || opcode == 82 || opcode == 83 || opcode == 84
         || opcode == 85 || opcode == 19 || opcode == 25 || opcode == 76 || opcode == 77;
}
/* (the same, for the printer: a narrowing conversion of such a node narrows its operands itself.  O(1)) */
int inv_backend_convert_expression_type_narrowed_by_operands(int opcode)
{
  return narrowed_by_operands(opcode);
}

/* the sources as concrete trees (the kind sets expanded) */
static int expanded(const InvTree *b, int root, int target, InvTree *out, int max, int mode)
{
  static InvTree *sets;
  if ( !sets )
    sets = inv_chain_trees(256);
  int m = convert_sources(b, root, target, sets, 256, mode), i, count = 0;
  for ( i = 0; i < m && count < max; ++i )
    count += inv_inst_tree_expand(&sets[i], out + count, max - count);
  return count;
}

int inv_backend_convert_expression_type_widening(const InvTree *b, int root, int target, InvTree *out, int max)
{
  return expanded(b, root, target, out, max, 1);
}

/* the sources of an arithmetic conversion to `target` from any integer kind (the usual
   arithmetic conversions of a binary operator: the caller checks the pair) */
int inv_backend_convert_expression_type_arithmetic(const InvTree *b, int root, int target, InvTree *out, int max)
{
  return expanded(b, root, target, out, max, 0);
}

/* inv_backend_convert_expression_type_arithmetic with the kind sets kept */
int inv_backend_convert_expression_type_arithmetic_sets(const InvTree *b, int root, int target, InvTree *out, int max)
{
  return convert_sources(b, root, target, out, max, 0);
}

/* t's root kind set cut to the kinds keep accepts; 0 if none is left */
int inv_backend_convert_expression_type_restrict_root(InvTree *t, int (*keep)(int kind, const void *context), const void *context)
{
  const int *members;
  int n = inv_inst_kind_set_members(t->node[t->root].kind, &members), own[256], kept[256], m = 0, i, set;
  for ( i = 0; i < n && i < 256; ++i )
    own[i] = members[i];
  for ( i = 0; i < n && i < 256; ++i )
    if ( keep(own[i], context) )
      kept[m++] = own[i];
  if ( !m || (set = inv_inst_kind_set(kept, m)) == -1 )
    return 0;
  t->node[t->root].kind = set;
  return 1;
}

int inv_make_binary_folded(int opcode, const InvTree *t, InvTree *lefts, InvTree *rights, int max);
extern int __cdecl is_bit_field_type(const InvType *type) __asm__("FUN_00485acf");
extern int __cdecl backend_type_size_bytes(const InvType *type) __asm__("FUN_004866cd");

/* LABEL_139 inverted: the node x of kind kx it maps to r: x retyped when compatible
   (00489a91), else CONVERT(x, target); 0 if r is neither */
static int before_label_139(const InvTree *r, int target, int kx, InvTree *x)
{
  const InvTreeNode *n = &r->node[r->root];
  if ( types_compatible(inv_inst_kind_type(target), inv_inst_kind_type(kx)) )
  {
    if ( n->kind != target )
      return 0;
    *x = *r;
    x->node[x->root].kind = kx;
    return 1;
  }
  if ( n->opcode != OP_CONVERT || n->kind != target || n->left < 0 || r->node[n->left].kind != kx )
    return 0;
  inv_make_binary_folded_subtree(r, n->left, x);
  return 1;
}

static int add_tree(InvTree *out, int count, int max, const InvTree *s)
{
  int k;
  if ( count >= max || s->root < 0 )
    return count;
  for ( k = 0; k < count; ++k )
    if ( inv_inst_tree_equal(&out[k], out[k].root, s, s->root) )
      return count;
  out[count] = *s;
  return count + 1;
}

static int wider_integer(int k, int target_size)
{
  return is_integer_code(k) && !inv_inst_kind_type(k)->derivation_count && ccm_type_widths[k & 0xf] > target_size;
}

/* a source tree with its root restricted to the kind k of its set */
static InvTree restricted(const InvTree *t, int k)
{
  InvTree r = *t;
  r.node[r.root].kind = k;
  return r;
}

/* the narrowing branches of an integer conversion (LABEL_95) inverted, for the sources
   of integer kinds k wider than the target: an operator node narrowed through its
   operands (NEG, COMPL; ADD, MUL, &, ^, | rebuilt by make_binary_folded; >> its left
   only) to dest = the target's code with its unsigned bit, then LABEL_139; a CONVERT
   node with its kind code replaced by the target's (an operand narrower than the
   target) or dropped (an operand as wide: the operand itself into LABEL_139).  The
   operands' sources are found once (each child's conversion to dest, with kind sets) and
   paired by kind: the source node of kind k has operands of kind k (the builders convert
   both); CONVERT kinds over the same operand set are one kind set. */
static int narrowing_sources(const InvTree *r, int target, InvTree *out, int count, int max)
{
  static int depth;
  static InvTree (*ls)[256], (*rs)[256], lefts[8][4], rights[8][4];
  if ( !ls )
    ls = (InvTree (*)[256])inv_chain_trees(8 * 256), rs = (InvTree (*)[256])inv_chain_trees(8 * 256);
  const InvType *target_type = inv_inst_kind_type(target);
  int code = target_type->kind_qualifiers, dest = (code & 0xf) | (code & 0x20), target_size = ccm_type_widths[code & 0xf];
  int kinds[96], nk = arithmetic_kinds(kinds), q;
  InvTree x, s, sub;
  if ( target_type->derivation_count || !is_integer_code(code) || depth >= 8 )
    return count;
  ++depth;
  if ( before_label_139(r, target, dest, &x) )
  {
    const InvTreeNode *n = &x.node[x.root];
    int op = n->opcode, i, j, p, a, c;
    if ( (op == 16 || op == 17 || op == 82) && n->left >= 0 )
    {
      int nl;
      inv_make_binary_folded_subtree(&x, n->left, &sub);
      nl = convert_sources(&sub, sub.root, dest, ls[depth - 1], 256, 2);
      for ( i = 0; i < nl; ++i )
      {
        const int *members;
        int nm = inv_inst_kind_set_members(ls[depth - 1][i].node[ls[depth - 1][i].root].kind, &members);
        for ( a = 0; a < nm; ++a )
        {
          int k = members[a], l, rr = -1;
          InvTree one;
          if ( !wider_integer(k, target_size) )
            continue;
          one = restricted(&ls[depth - 1][i], k);
          s.count = 0;
          l = inv_make_binary_folded_tree_copy_into(&s, &one, one.root);
          if ( op == 82 && n->right >= 0 )
            rr = inv_make_binary_folded_tree_copy_into(&s, &x, n->right);
          s.root = l >= 0 ? inv_inst_tree_add(&s, op, k, n->value, l, rr) : -1;
          if ( s.root >= 0 )
            s.node[s.root].flags = n->flags;
          count = add_tree(out, count, max, &s);
        }
      }
    }
    else if ( op == 72 || op == 74 || op == 83 || op == 84 || op == 85 )
    {
      int pairs = inv_make_binary_folded(op, &x, lefts[depth - 1], rights[depth - 1], 4), nl, nr;
      for ( p = 0; p < pairs; ++p )
      {
        nl = convert_sources(&lefts[depth - 1][p], lefts[depth - 1][p].root, dest, ls[depth - 1], 256, 2);
        nr = convert_sources(&rights[depth - 1][p], rights[depth - 1][p].root, dest, rs[depth - 1], 256, 2);
        for ( i = 0; i < nl; ++i )
        {
          const int *members;
          int nm = inv_inst_kind_set_members(ls[depth - 1][i].node[ls[depth - 1][i].root].kind, &members);
          int own[256];
          for ( c = 0; c < nm && c < 256; ++c )
            own[c] = members[c];   /* (members points into a buffer the next call reuses) */
          for ( a = 0; a < nm && a < 256; ++a )
          {
            int k = own[a];
            if ( !wider_integer(k, target_size) )
              continue;
            for ( j = 0; j < nr; ++j )
            {
              int l, rr;
              InvTree one, two;
              if ( !inv_inst_kind_in(rs[depth - 1][j].node[rs[depth - 1][j].root].kind, k) )
                continue;
              one = restricted(&ls[depth - 1][i], k);
              two = restricted(&rs[depth - 1][j], k);
              s.count = 0;
              l = inv_make_binary_folded_tree_copy_into(&s, &one, one.root);
              rr = inv_make_binary_folded_tree_copy_into(&s, &two, two.root);
              s.root = l >= 0 && rr >= 0 ? inv_inst_tree_add(&s, op, k, 0, l, rr) : -1;
              count = add_tree(out, count, max, &s);
            }
          }
        }
      }
    }
  }
  {
    /* CONVERT nodes of kind k: grouped by their operand (and its kind set) */
    int group_inner[96], group_kinds[96][96], group_size[96], groups = 0, g;
    InvTree group_tree[96];
    for ( q = 0; q < nk; ++q )
    {
      int k = kinds[q], newbyte = (k & 0xf0) | (code & 0xf), z, zs[96], nz = 0, inner;
      if ( !wider_integer(k, target_size) )
        continue;
      /* over z narrower than the target: the CONVERT's code replaced */
      if ( before_label_139(r, target, newbyte, &x) && x.node[x.root].opcode == OP_CONVERT && x.node[x.root].left >= 0 )
      {
        const InvType *zt = inv_inst_kind_type(x.node[x.node[x.root].left].kind);
        if ( ccm_header_is_integer(zt) && !is_bit_field_type(zt) && backend_type_size_bytes(zt) < target_size )
        {
          x.node[x.root].kind = k;
          count = add_tree(out, count, max, &x);
        }
      }
      /* over z as wide as the target: dropped, z into LABEL_139 (z the conversion's node
         retyped, a compatible kind; or a CONVERT's operand) */
      for ( z = 0; z < nk; ++z )
      {
        const InvType *zt = inv_inst_kind_type(kinds[z]);
        if ( !ccm_header_is_integer(zt) || is_bit_field_type(zt) || backend_type_size_bytes(zt) < target_size || kinds[z] == k
             || types_compatible(inv_inst_kind_type(k), zt) )
          continue;
        if ( types_compatible(target_type, zt) )
        {
          if ( r->node[r->root].opcode != OP_CONST || (r->node[r->root].flags & 8) )
            zs[nz++] = kinds[z];   /* (a CONVERT over a constant: the conversion folds it) */
        }
        else if ( before_label_139(r, target, kinds[z], &x) )
        {
          int l;
          s.count = 0;
          l = inv_make_binary_folded_tree_copy_into(&s, &x, x.root);
          s.root = l >= 0 ? inv_inst_tree_add(&s, OP_CONVERT, k, 0, l, -1) : -1;
          count = add_tree(out, count, max, &s);
        }
      }
      if ( !nz || r->node[r->root].kind != target || (inner = inv_inst_kind_set(zs, nz)) == -1 )
        continue;
      for ( g = 0; g < groups && group_inner[g] != inner; ++g )
        ;
      if ( g == groups )
      {
        group_inner[g] = inner;
        group_size[g] = 0;
        group_tree[g] = *r;
        group_tree[g].node[group_tree[g].root].kind = inner;
        ++groups;
      }
      group_kinds[g][group_size[g]++] = k;
    }
    for ( g = 0; g < groups; ++g )
    {
      int l, set = inv_inst_kind_set(group_kinds[g], group_size[g]);
      if ( set == -1 )
        continue;
      s.count = 0;
      l = inv_make_binary_folded_tree_copy_into(&s, &group_tree[g], group_tree[g].root);
      s.root = l >= 0 ? inv_inst_tree_add(&s, OP_CONVERT, set, 0, l, -1) : -1;
      count = add_tree(out, count, max, &s);
    }
  }
  --depth;
  return count;
}

extern int __cdecl low_part_offset(const InvType *target, const InvType *source) __asm__("FUN_00434431");

/* the address a memory read had before the 0x13 branch added the low part's offset to it:
   construct_72(address as a byte pointer, offset typed as the address) folds a symbol's
   offset, else adds the offset to the address converted to an integer (flag 4) and
   retypes the sum to the address's kind (00485be3's branch); 0 if a' is neither */
static int address_before_offset(const InvTree *a, int offset, InvTree *out, int max)
{
  const InvTreeNode *n = &a->node[a->root];
  int count = 0, c, x;
  if ( (n->opcode == OP_SYMBOL || n->opcode == OP_SYMBOL_PCREL) && max > 0 )
  {
    out[count] = *a;
    out[count].node[out[count].root].value2 -= offset;
    return 1;
  }
  if ( n->opcode != OP_ADD || n->left < 0 || n->right < 0 )
    return 0;
  c = a->node[n->left].opcode == OP_CONST ? n->left : n->right;
  x = c == n->left ? n->right : n->left;
  if ( a->node[c].opcode != OP_CONST || (a->node[c].flags & 8) || a->node[c].value != offset || !(a->node[x].flags & 4) )
    return 0;
  for ( c = 0; c < 2 && count < max; ++c )
  {
    inv_make_binary_folded_subtree(a, x, &out[count]);
    out[count].node[out[count].root].kind = n->kind;
    if ( c )
      out[count].node[out[count].root].flags &= ~4;   /* the address conversion set it */
    ++count;
  }
  return count;
}

/* the sources of a memory read r (INDIRECT) converted to `target`, by its builder's kinds
   (inv_make_variable_node_natural_kinds: base_step of the address's kind): for an integer target and an
   integer kind, the 0x13 branch: low_part_offset (00434431) 0 keeps the address, a
   positive offset was added to it (address_before_offset), -1 goes to LABEL_139 (retyped
   when compatible); other kinds LABEL_139 */
/* a kind the root may have been retyped from: the trees differing only in it become one
   tree whose root kind is the set of them (inv_inst_kind_set) */
static void note_retype(int *same, int *nsame, int kind)
{
  int i;
  for ( i = 0; i < *nsame && same[i] != kind; ++i )
    ;
  if ( i == *nsame && *nsame < 128 )
    same[(*nsame)++] = kind;
}

static int memory_read_sources(const InvTree *b, int root, int target, InvTree *out, int count, int max, int promotions_only,
                               int *same, int *nsame)
{
  const InvTreeNode *n = &b->node[root];
  const InvType *target_type = inv_inst_kind_type(target);
  int natural[8], kinds[104], all[96], na = arithmetic_kinds(all), m, q, j, nk;
  if ( n->kind != target )
    return count;
  m = inv_make_variable_node_natural_kinds(b, root, natural, 8);
  /* the kinds a read has: its builder's, or one an earlier conversion (a cast, an
     operator's) gave it: a narrowing reading a low part of it (the 0x13 branch,
     low_part_offset), or a retyping to a compatible kind (LABEL_139) */
  for ( q = nk = 0; q < m; ++q )
  {
    const InvType *nt = inv_inst_kind_type(natural[q]);
    int integer = !nt->derivation_count && is_integer_code(natural[q]);
    if ( nk < 104 )
      kinds[nk++] = natural[q];
    for ( j = 0; j < na && nk < 104; ++j )
      if ( all[j] != natural[q]
           && ((integer && is_integer_code(all[j]) && low_part_offset(inv_inst_kind_type(all[j]), nt) >= 0)
               || types_compatible(inv_inst_kind_type(all[j]), nt)) )
        kinds[nk++] = all[j];
  }
  for ( q = 0; q < nk; ++q )
  {
    int k = kinds[q], offset = -1;
    const InvType *kt = inv_inst_kind_type(k);
    if ( k == target )
      continue;
    if ( promotions_only == 1 && inv_backend_convert_expression_type_promoted_kind(k) != (target_type->kind_qualifiers & 0x2f) )
      continue;
    if ( !promotions_only && ccm_type_widths[k & 0xf] > ccm_type_widths[target_type->kind_qualifiers & 0xf] )
      continue;
    if ( !target_type->derivation_count && !kt->derivation_count && is_integer_code(target_type->kind_qualifiers) && is_integer_code(k) )
      offset = low_part_offset(target_type, kt);
    if ( offset == 0 || (offset < 0 && types_compatible(target_type, kt)) )
      note_retype(same, nsame, k);
    else if ( offset > 0 )
    {
      static InvTree addresses[2];
      InvTree a;
      int na, i;
      inv_make_binary_folded_subtree(b, n->left, &a);
      na = address_before_offset(&a, offset, addresses, 2);
      for ( i = 0; i < na && count < max; ++i )
      {
        InvTree s;
        int l;
        s.count = 0;
        l = inv_make_binary_folded_tree_copy_into(&s, &addresses[i], addresses[i].root);
        s.root = l >= 0 ? inv_inst_tree_add_like(&s, n, l, -1) : -1;
        if ( s.root >= 0 )
        {
          s.node[s.root].kind = k;
          count = add_tree(out, count, max, &s);
        }
      }
    }
  }
  return count;
}

/* the root retyped from any of the noted kinds: one tree, its root kind their set */
static int emit_retypes(const InvTree *b, int root, InvTree *out, int count, int max, const int *same, int nsame)
{
  int set, i;
  if ( !nsame )
    return count;
  set = inv_inst_kind_set(same, nsame);
  if ( set != -1 )
    return add_source(out, count, max, b, root, set);
  for ( i = 0; i < nsame; ++i )
    count = add_source(out, count, max, b, root, same[i]);
  return count;
}

static int convert_sources(const InvTree *b, int root, int target, InvTree *out, int max, int promotions_only)
{
  const InvTreeNode *n = &b->node[root];
  const InvType *target_type = inv_inst_kind_type(target);
  int kinds[96], nk = arithmetic_kinds(kinds), k, count = 0, same[128], nsame = 0, wider[128], nwider = 0;
  /* the source of the target's own kind byte: no conversion */
  if ( n->kind == target && !target_type->derivation_count )
    note_retype(same, &nsame, target);
  if ( n->kind == target && target_type->derivation_count )
  {
    /* a pointer: retyped (LABEL_139) from its own kind, or from the kind its builder gave
       it when that is compatible and of the target's class (case 256) */
    int natural[8], m = inv_make_variable_node_natural_kinds(b, root, natural, 8), k;
    note_retype(same, &nsame, target);
    for ( k = 0; k < m; ++k )
      if ( natural[k] != target && types_compatible(target_type, inv_inst_kind_type(natural[k]))
           && backend_type_class(inv_inst_kind_type(natural[k])) == backend_type_class(target_type) )
        note_retype(same, &nsame, natural[k]);
    if ( !(target & (INV_KIND_SET | INV_KIND_RETYPED | INV_KIND_BYTE_POINTER)) )
      note_retype(same, &nsame, INV_KIND_RETYPED | target);   /* any other: a cast's type */
  }
  /* a CONVERT node: its operand, a kind widening to the target that is not compatible
     (compatible kinds are retyped instead) */
  if ( n->opcode == OP_CONVERT && n->kind == target && n->left >= 0 )
  {
    int s = n->left, sk = b->node[s].kind;
    if ( (promotions_only != 1 || inv_backend_convert_expression_type_promoted_kind(sk) == (target_type->kind_qualifiers & 0x2f))
         && !types_compatible(target_type, inv_inst_kind_type(sk)) )
      count = add_source(out, count, max, b, s, -1);
  }
  if ( promotions_only == 2 )
  {
    InvTree whole;
    inv_make_binary_folded_subtree(b, root, &whole);
    count = narrowing_sources(&whole, target, out, count, max);
  }
  if ( n->kind != target )
    return emit_retypes(b, root, out, count, max, same, nsame);
  if ( n->opcode == OP_INDIRECT && n->left >= 0 )
    count = memory_read_sources(b, root, target, out, count, max, promotions_only, same, &nsame);
  for ( k = 0; k < nk; ++k )
  {
    int sk = kinds[k];
    const InvType *source_type = inv_inst_kind_type(sk);
    if ( sk == target || (promotions_only == 1 && inv_backend_convert_expression_type_promoted_kind(sk) != (target_type->kind_qualifiers & 0x2f)) )
      continue;
    if ( !promotions_only && ccm_type_widths[sk & 0xf] > ccm_type_widths[target_type->kind_qualifiers & 0xf] )
      continue;            /* the usual conversions only widen (or keep the width) */
    if ( promotions_only == 2 && ccm_type_widths[sk & 0xf] > ccm_type_widths[target_type->kind_qualifiers & 0xf]
         && narrowed_by_operands(n->opcode) )
      continue;            /* narrowed through its operands: not a retyping of this node */
    if ( n->opcode == OP_CONST && !(n->flags & 8) && !inv_inst_kind_type(target)->derivation_count
         && (!is_integer_code(sk) || !is_integer_code(target_type->kind_qualifiers)) )
    {
      /* a floating constant into a floating kind (LABEL_111): its words kept, re-encoded
         for a 4-byte target (narrow_float_encoding, then back to the pair), which keeps a
         value the target holds: the source of the same words, of any floating kind (other
         values rounding to it are lost) */
      if ( (sk & 0xf) >= 6 && (target_type->kind_qualifiers & 0xf) >= 6 )
        note_retype(same, &nsame, sk);
      continue;
    }
    if ( n->opcode == OP_CONST && !(n->flags & 8) )
    {
      /* a constant whose value folds to this one: of a kind as wide or narrower, the value
         itself when it fits that kind; of a wider kind (a narrowing, 0048f6e1), any value
         congruent modulo 2^width (a value family) */
      int width = ccm_type_widths[target & 0xf] * 8, source_width = ccm_type_widths[sk & 0xf] * 8;
      if ( (int)fold_to_width((unsigned int)n->value, width, !(target & 0x20)) != n->value )
        continue;
      if ( source_width > width )
        note_retype(wider, &nwider, sk);
      else if ( (int)fold_to_width((unsigned int)n->value, source_width, !(sk & 0x20)) == n->value )
        note_retype(same, &nsame, sk);   /* the value fits the source kind */
      continue;
    }
    if ( n->opcode == OP_REG )
    {
      /* a register the target's class fits is retyped; else (LABEL_139) compatible
         kinds are retyped too */
      InvTree probe = *b;
      probe.node[root].kind = sk;
      if ( register_fits(target, &probe, root) || types_compatible(target_type, source_type) )
        note_retype(same, &nsame, sk);
      continue;
    }
    if ( n->opcode == OP_INDIRECT )
      continue;            /* a memory read: memory_read_sources */
    if ( types_compatible(target_type, source_type) )
      note_retype(same, &nsame, sk);
  }
  if ( nwider )
  {
    /* the narrowed constants: one family tree */
    InvTree family;
    int set = inv_inst_kind_set(wider, nwider);
    inv_make_binary_folded_subtree(b, root, &family);
    if ( set != -1 )
    {
      family.node[family.root].kind = set;
      family.node[family.root].value2 = INV_VALUE_MOD | (8 * ccm_type_widths[target & 0xf]);
      count = add_tree(out, count, max, &family);
    }
  }
  return emit_retypes(b, root, out, count, max, same, nsame);
}

/* The trace inverse of backend_convert_expression_type, from its code, its own recursion (a
   direct call: its records inline) parsed once in the code's order.  A conditional (opcode 96
   or 97): each branch converted (address_conversion given back to the caller's), the node the
   value.  Else the node decayed (decay_operand: the node's opcode, flags and word before), not
   for a reference target (derivation_has_kind8: C++, refused); the same kind byte without
   derivations (and no enum/struct kinds 9..12) the node itself; else the base codes
   (type_base_code) of both: a void target, or a source not void or struct (and not an array or
   function) converted, the others errors (traps); the COMMA chain's last operand, unless an
   integer or pointer constant, checked (function_pointer_conversion_check: its warning a trap);
   a bit field source a CONVERT (opcode 25) of its kind (bit_field_kind_code, make_unary_node)
   converted again; a pointer target (derivation_has_kind8 / kind16 refused): an integer source
   marked (flag 4, its class at +0x2c: backend_type_class) when address_conversion was set, a
   constant folded to the target's pointer class (fold_constant_to_pointer_class) and retyped;
   floats a trap; a pointer of another class through an integer like it (integer_type_like,
   two conversions); a void target a constant made opcode 4; a floating target only for a
   floating constant (narrowed for a 4-byte target: ccm_narrow_float_encoding,
   ccm1q_convert_scalar_to_pair) or an integer constant (a char, short, int or enum one converted
   to long, or unsigned long when unsigned, first; then integer_to_double, signed without bit
   0x20, its words the double of the integer: inv_integer_to_double; then narrowed alike; a
   pointer's an error, refused); an integer or enum target (its kind
   by enum_kind_code; the width ccm_type_widths): a constant folded (fold_to_width at the width,
   signed without bit 0x20), a register retyped when its class fits (register_class_fits), a
   wider arithmetic node's operands converted to the target's kind (a binary one's folded again:
   make_binary_folded), a member offset (opcode 19: low_part_offset, make_typed_constant, the
   base retyped, ccm1q_construct_72), a wider CONVERT narrowed or dropped (header_is_integer,
   header_is_bit_field, backend_type_size_bytes, integer_kind_code), a scaled index (76, 77)
   made a multiply when its factor's size is the width, a pointer constant folded
   (fold_pointer_constant, normalize_constant) after the mark, a floating constant made a long one
   (double_to_integer: the words read among the boxes of the word stored, inv_double_to_integer;
   kind 5, normalize_constant) and folded alike; a bit field target through its
   kind; the rest (LABEL_139) retyped when the types are compatible (types_compatible), else a
   CONVERT node (make_unary_node 25).  So the node, the target and the trace give the value and
   address_conversion at the entry where a path reads it (the marks: 1, or 0; else free) and a
   conditional's branches before the call (inv_backend_convert_expression_type_member: 1, 0, or
   -1 for a trap's path, the C++ dialect, or a branch not determined by the trace). */
extern char opt_50_dialect_convert __asm__("DAT_004be690");
extern unsigned char backend_opcode_class_flags_convert[98] __asm__("DAT_004bd5a0");
extern unsigned char long_type_header_convert[8] __asm__("DAT_004b4b78");
extern unsigned char unsigned_long_type_header_convert[8] __asm__("DAT_004b4b80");

typedef struct { unsigned int pointer; int bound; unsigned char kind_qualifiers, derivation_count; } ConvertTarget;   /* (a type: in memory, or a stack work type: its kind byte and count only) */

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* a record of the target: an unbound one (a work type on the stack) bound to its pointer */
static int target_record(const InvDriverCall *calls, int count, int k, int kind, ConvertTarget *target)
{
  if ( k >= count || calls[k].kind != kind )
    return 0;
  if ( !target->bound )
    target->pointer = calls[k].a, target->bound = 1;
  return calls[k].a == target->pointer;
}

static ConvertTarget in_memory(unsigned int pointer)
{
  ConvertTarget t;
  t.pointer = pointer, t.bound = 1, t.kind_qualifiers = ((const InvType *)pointer)->kind_qualifiers,
  t.derivation_count = ((const InvType *)pointer)->derivation_count;
  return t;
}

static int bind_saved(int *saved, int value)
{
  if ( *saved < 0 )
    *saved = value;
  return *saved == value;
}

/* LABEL_139: retyped when compatible, else a CONVERT node */
static int label_139(unsigned int node, ConvertTarget *target, const InvDriverCall *calls, int count, int *at, unsigned int *value)
{
  int k = *at;
  if ( !target_record(calls, count, k, INV_DRIVER_TYPES_COMPATIBLE, target) || calls[k].b != node )
    return 0;
  if ( calls[k++].value )
    *value = node;
  else
  {
    if ( !record_is(calls, count, k, INV_DRIVER_MAKE_UNARY, 0x19) || calls[k].b != node || calls[k].c != target->pointer )
      return 0;
    *value = calls[k++].value;
  }
  *at = k;
  return 1;
}

/* the conversion of a node (0: one the trace binds, by its decay, or a conditional by its value, the hint) to a target; the node bound
   and a conditional's branches' (bound[0..2]) */
static int converted(unsigned int node, unsigned int hint, ConvertTarget *target, int *saved, const InvDriverCall *calls, int count, int *at,
                     unsigned int *value, unsigned int *bound)
{
  ConvertTarget work;
  unsigned int decayed, flags, word, inner, x, y, inner_bound[3];
  int k = *at, opcode, source_base, target_base, target_signed, target_size, zero_saved = 0, got, plain, marks;
  if ( !node && hint && (((const InvNode *)hint)->opcode_0a == 96 || ((const InvNode *)hint)->opcode_0a == 97) )
    node = hint;
  if ( node && (((const InvNode *)node)->opcode_0a == 96 || ((const InvNode *)node)->opcode_0a == 97) )
  {
    unsigned int then_after = ((const InvNode *)node)->right_20, else_after = ((const InvNode *)node)->third_24;   /* (the branches converted) */
    if ( then_after )   /* (each with address_conversion given back: the caller's) */
    {
      if ( (got = converted(0, then_after, target, saved, calls, count, &k, &x, inner_bound)) != 1 )
        return got;
      if ( x != then_after )
        return 0;
      bound[1] = inner_bound[0];
    }
    if ( else_after )
    {
      if ( (got = converted(0, else_after, target, saved, calls, count, &k, &x, inner_bound)) != 1 )
        return got;
      if ( x != else_after )
        return 0;
      bound[2] = inner_bound[0];
    }
    *at = k, *value = node, bound[0] = node;
    return 1;
  }
  if ( !target_record(calls, count, k, INV_DRIVER_KIND8, target) )
    return node || hint ? 0 : -1;   /* (an operand not determined: a conditional with no hint) */
  if ( calls[k++].value )
    return -1;   /* (a reference target: C++) */
  if ( k >= count || calls[k].kind != INV_DRIVER_DECAY || (node && calls[k].a != node) )
    return 0;
  node = calls[k].a, decayed = calls[k].value, opcode = (int)(calls[k].c >> 16), flags = calls[k].c & 0xffff, word = calls[k].d, ++k;
  bound[0] = node;
  plain = opcode == 8 && !(flags & 8);
  if ( !record_is(calls, count, k, INV_DRIVER_BASE_CODE, decayed) )
  {
    *at = k, *value = decayed;   /* (the same kind byte: the node itself) */
    return 1;
  }
  source_base = (int)calls[k++].value;
  if ( !target_record(calls, count, k, INV_DRIVER_BASE_CODE, target) )
    return 0;
  target_base = (int)calls[k++].value;
  target_signed = !(target->kind_qualifiers & 0x20);
  if ( target_base != 1 )
  {
    if ( !target_record(calls, count, k, INV_DRIVER_KIND8, target) )
      return 0;
    if ( calls[k++].value )
      return -1;
  }
  if ( target_base != 1 && (source_base == 1 || source_base == 10) )
    return -1;   /* (report_error_with_two_texts) */
  if ( target_base != 1 )
  {
    if ( !target_record(calls, count, k, INV_DRIVER_KIND8, target) )
      return 0;
    if ( calls[k++].value )
      return -1;
  }
  if ( target_base != 1 && (source_base == 768 || source_base == 512) )
    return -1;
  {
    unsigned int last = decayed;
    int last_opcode = opcode, check = 1;
    while ( last_opcode == 49 )
      last = ((const InvNode *)last)->right_20, last_opcode = ((const InvNode *)last)->opcode_0a;
    if ( last_opcode == 8 )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, last) )
        return 0;
      if ( calls[k++].value )
        check = 0;
      else
      {
        if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, last) )
          return 0;
        check = !calls[k++].value;
      }
    }
    if ( check )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_FP_CONVERSION_CHECK, last) || !target->bound || calls[k].b != target->pointer )
        return 0;
      if ( calls[k++].value == 3 )   /* (the conversion warning: its text, the empty word) */
      {
        if ( !record_is(calls, count, k, INV_DRIVER_WARNING1, calls[k - 1].out) || calls[k].b != (unsigned int)&empty_conversion_warning_bc )
          return 0;
        ++k;
      }
    }
  }
  if ( source_base == 11 )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_BIT_FIELD_KIND, decayed) || !record_is(calls, count, k + 1, INV_DRIVER_MAKE_UNARY, 0x19)
         || calls[k + 1].b != decayed )
      return 0;
    inner = calls[k + 1].value, k += 2;
    if ( (got = converted(inner, 0, target, &zero_saved, calls, count, &k, value, inner_bound)) != 1 )
      return got;
    *at = k;
    return 1;
  }
  if ( target_base > 256 )
  {
    if ( target_base == 512 || target_base == 768 )
      return -1;
    goto label;
  }
  if ( target_base == 256 )
  {
    if ( !target_record(calls, count, k, INV_DRIVER_KIND8, target) )
      return 0;
    if ( calls[k++].value )
      return -1;
    if ( !target_record(calls, count, k, INV_DRIVER_KIND16, target) )
      return 0;
    if ( calls[k++].value )
      return -1;   /* (cxx_cast_member_pointer) */
    switch ( source_base )
    {
      case 2: case 3: case 4: case 5: case 9:
        if ( !bind_saved(saved, record_is(calls, count, k, INV_DRIVER_TYPE_CLASS, decayed)) )
          return 0;
        if ( *saved )
          ++k;
        if ( !plain )
          goto label;
        if ( !target_record(calls, count, k, INV_DRIVER_TYPE_CLASS, target) || !record_is(calls, count, k + 1, INV_DRIVER_POINTER_CLASS_FOLD, decayed + 0x1c)
             || calls[k + 1].b != calls[k].value || calls[k + 1].d != word )
          return 0;
        *at = k + 2, *value = decayed;
        return 1;
      case 6: case 7: case 8:
        return -1;   /* (ccm_raw_template_message) */
      case 256:
        if ( !record_is(calls, count, k, INV_DRIVER_TYPE_CLASS, decayed) || !target_record(calls, count, k + 1, INV_DRIVER_TYPE_CLASS, target) )
          return 0;
        if ( calls[k].value == calls[k + 1].value )
        {
          k += 2;
          goto label;
        }
        k += 2;
        if ( !record_is(calls, count, k, INV_DRIVER_INTEGER_TYPE_LIKE, decayed) || calls[k].b != 0 )
          return 0;
        work = in_memory(calls[k++].value);
        if ( (got = converted(decayed, 0, &work, &zero_saved, calls, count, &k, &inner, inner_bound)) != 1
             || (got = converted(inner, 0, target, &zero_saved, calls, count, &k, value, inner_bound)) != 1 )
          return got;
        *at = k;
        return 1;
      default:
        goto label;
    }
  }
  switch ( target_base )
  {
    case 1:
      if ( opcode != 8 )
        goto label;
      *at = k, *value = decayed;   /* (made opcode 4, retyped) */
      return 1;
    case 2: case 3: case 4: case 5:
      break;
    case 6: case 7: case 8:
      if ( !plain )
        goto label;
      switch ( source_base )
      {
        case 2: case 3: case 4: case 5: case 9:
          {
            InvIntegerToDouble families[4];
            unsigned int words[2];
            int n, j, hit = 0;
            inner = decayed;
            if ( source_base != 5 )   /* (to long, or unsigned long for an unsigned source: its own records inline) */
            {
              if ( k >= count || calls[k].kind != INV_DRIVER_KIND8
                   || (calls[k].a != (unsigned int)long_type_header_convert && calls[k].a != (unsigned int)unsigned_long_type_header_convert) )
                return 0;
              work = in_memory(calls[k].a);
              if ( (got = converted(decayed, 0, &work, &zero_saved, calls, count, &k, &inner, inner_bound)) != 1 )
                return got;
            }
            if ( !record_is(calls, count, k, INV_DRIVER_INTEGER_TO_DOUBLE, inner + 0x1c)
                 || (source_base != 5 && !calls[k].c != (work.pointer == (unsigned int)unsigned_long_type_header_convert)) )
              return 0;
            words[0] = calls[k].d, words[1] = calls[k].e, n = inv_integer_to_double(words, families, 4);   /* (the double the integer's) */
            for ( j = 0; j < n; ++j )
              hit |= inv_integer_to_double_holds(&families[j], (int)calls[k].b, (int)calls[k].c);
            if ( !hit )
              return 0;
            word = calls[k++].d;
          }
          break;
        case 6: case 7: case 8:
          inner = decayed;
          break;
        case 256:
          return -1;   /* (ccm_raw_template_message) */
        default:
          *at = k, *value = decayed;
          return 1;
      }
      if ( ccm_type_widths[target_base] == 4 )
      {
        if ( k + 1 >= count || calls[k].kind != INV_DRIVER_NARROW_FLOAT || calls[k].b != inner + 0x1c || calls[k].d != word
             || !record_is(calls, count, k + 1, INV_DRIVER_SCALAR_PAIR, inner + 0x1c) || calls[k + 1].b != calls[k].a )
          return 0;
        k += 2;
      }
      *at = k, *value = inner;
      return 1;
    case 9:
      if ( !target_record(calls, count, k, INV_DRIVER_ENUM_KIND, target) )
        return 0;
      target_base = (int)(calls[k++].value & 0xf);
      break;
    case 10:
      return -1;   /* (report_error_with_two_texts) */
    case 11:
      if ( !target_record(calls, count, k, INV_DRIVER_BIT_FIELD_KIND, target) )
        return 0;
      work.pointer = 0, work.bound = 0, work.kind_qualifiers = (unsigned char)calls[k++].value, work.derivation_count = 0;
      if ( (got = converted(decayed, 0, &work, &zero_saved, calls, count, &k, value, inner_bound)) != 1 )
        return got;
      *at = k;
      return 1;
    default:
      goto label;
  }
  target_size = ccm_type_widths[target_base];   /* (LABEL_64) */
  switch ( source_base )
  {
    case 2: case 3: case 4: case 5:
      break;
    case 6: case 7: case 8:
      if ( !plain )
        goto label;
      {
        InvFpBox boxes[4];
        unsigned int words[2];
        int n, j, hit = 0;
        if ( k + 1 >= count || calls[k].kind != INV_DRIVER_DOUBLE_TO_INTEGER || calls[k].b != decayed + 0x1c || calls[k].d != word )
          return 0;
        words[0] = calls[k].d, words[1] = calls[k].e, n = inv_double_to_integer(calls[k].out, boxes, 4);   /* (the double the integer's) */
        for ( j = 0; j < n; ++j )
          hit |= inv_double_to_integer_holds(&boxes[j], words);
        if ( !hit || !record_is(calls, count, k + 1, INV_DRIVER_NORMALIZE, decayed) || calls[k + 1].d != calls[k].out )
          return 0;
        word = calls[k + 1].out, source_base = 5, k += 2;   /* (made a long constant and normalized) */
      }
      break;
    case 9:
      if ( !record_is(calls, count, k, INV_DRIVER_ENUM_KIND, decayed) )
        return 0;
      source_base = (int)(calls[k++].value & 0xf);
      break;
    case 256:
      for ( marks = 0; marks < 2 && record_is(calls, count, k + marks, INV_DRIVER_TYPE_CLASS, decayed); ++marks )
        ;
      if ( !bind_saved(saved, marks > (int)plain) || marks < (int)plain )
        return 0;
      k += *saved;
      if ( !plain )
        goto label;
      if ( !record_is(calls, count, k, INV_DRIVER_TYPE_CLASS, decayed) || !record_is(calls, count, k + 1, INV_DRIVER_POINTER_FOLD, decayed + 0x1c)
           || calls[k + 1].b != calls[k].value || calls[k + 1].c != (unsigned int)target_size || calls[k + 1].d != word
           || !record_is(calls, count, k + 2, INV_DRIVER_NORMALIZE, decayed) )
        return 0;
      *at = k + 3, *value = decayed;
      return 1;
    default:
      goto label;
  }
  switch ( opcode )   /* (LABEL_95) */
  {
    case 8:
      if ( flags & 8 )
        goto label;
      if ( !record_is(calls, count, k, INV_DRIVER_FOLD_WIDTH, word) || calls[k].b != 8u * (unsigned int)target_size || calls[k].c != (unsigned int)target_signed )
        return 0;
      *at = k + 1, *value = decayed;
      return 1;
    case 0xa:
      if ( !target_record(calls, count, k, INV_DRIVER_REGISTER_FITS, target) || calls[k].b != decayed )
        return 0;
      if ( !calls[k++].value )
        goto label;
      *at = k, *value = decayed;
      return 1;
    case 0x10: case 0x11: case 0x48: case 0x4a: case 0x52: case 0x53: case 0x54: case 0x55:
      if ( ccm_type_widths[source_base] > target_size )
      {
        work.pointer = 0, work.bound = 0, work.kind_qualifiers = (unsigned char)(target_base | (target->kind_qualifiers & 0x20)), work.derivation_count = 0;
        if ( (got = converted(word, 0, &work, &zero_saved, calls, count, &k, &x, inner_bound)) != 1 )
          return got;
        if ( (backend_opcode_class_flags_convert[(signed char)opcode] & 0x40) && opcode != 82 )
        {
          if ( (got = converted(0, 0, &work, &zero_saved, calls, count, &k, &y, inner_bound)) != 1 )
            return got;
          if ( !record_is(calls, count, k, INV_DRIVER_BINARY_FOLDED, (unsigned int)(int)(signed char)opcode) || calls[k].b != x || calls[k].c != y )
            return 0;
          ++k;
        }
      }
      goto label;
    case 0x13:
      if ( !target_record(calls, count, k, INV_DRIVER_LOW_PART, target) || calls[k].b != decayed )
        return 0;
      target_size = (int)calls[k++].value;
      if ( target_size < 0 )
        goto label;
      if ( !record_is(calls, count, k, INV_DRIVER_TYPED_CONSTANT, (unsigned int)target_size) || !record_is(calls, count, k + 1, INV_DRIVER_CONSTRUCT, 0x40d422)
           || calls[k + 1].b != word || calls[k + 1].c != calls[k].value )
        return 0;
      *at = k + 2, *value = decayed;
      return 1;
    case 0x19:
      if ( ccm_type_widths[source_base] > target_size )
      {
        unsigned int copy;
        if ( k >= count || calls[k].kind != INV_DRIVER_IS_INTEGER )
          return 0;
        copy = calls[k].a;   /* (the operand's type copied on the stack) */
        if ( calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_IS_BIT_FIELD, copy) )
            return 0;
          if ( !calls[k++].value )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_TYPE_SIZE, copy) )
              return 0;
            if ( (int)calls[k++].value < target_size )
            {
              if ( !target_record(calls, count, k, INV_DRIVER_INTEGER_KIND, target) )
                return 0;
              ++k;
            }
            else
              decayed = word;   /* (the CONVERT dropped: its operand) */
          }
        }
      }
      goto label;
    case 0x4c: case 0x4d:
      if ( !record_is(calls, count, k, INV_DRIVER_TYPE_SIZE, word) )
        return 0;
      ++k;
      goto label;
    default:
      goto label;
  }
label:
  if ( !label_139(decayed, target, calls, count, &k, value) )
    return 0;
  *at = k;
  return 1;
}

int inv_backend_convert_expression_type_member(const void *node, const void *target, const void *value, const InvDriverCall *calls, int count,
                                               InvConvertEntry *entry)
{
  ConvertTarget t;
  unsigned int got;
  int k = 0, result;
  entry->saved = -1, entry->branches = 0, entry->then_before = entry->else_before = 0;
  if ( opt_50_dialect_convert )
    return -1;
  unsigned int bound[3] = {0, 0, 0};
  t = in_memory((unsigned int)target);
  result = converted((unsigned int)node, 0, &t, &entry->saved, calls, count, &k, &got, bound);
  if ( result != 1 )
    return result;
  entry->branches = ((const InvNode *)node)->opcode_0a == 96 || ((const InvNode *)node)->opcode_0a == 97, entry->then_before = bound[1], entry->else_before = bound[2];
  return k == count && got == (unsigned int)value;
}

/* a generated tree the front end cannot have made: backend_convert_expression_type folds the conversion of an integer
   constant (no frame offset, flag 8) in place, a pointer target by fold_constant_to_pointer_class, an integer one by its
   width (LABEL_64), so no front tree has a CONVERT (25) of one; a temporary's value put back (the core's
   gen_temporaries) under a conversion the backend's register moves made (MOVE.L D6,A0 of a cached constant read as a
   short's) is no preimage.  A floating constant's words aside.  1 when the tree has such a node.  O(nodes) time,
   O(depth) stack */
int inv_backend_convert_expression_type_unfolded(const InvGenTree *t, int i)
{
  const InvGenNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == 25 && n->left >= 0 && t->node[n->left].opcode == 8 && !(t->node[n->left].flags & 8)
       && t->node[n->left].form != 'f' && t->node[n->left].form != 'F' && t->node[n->left].form != 'L' )
    return 1;
  return inv_backend_convert_expression_type_unfolded(t, n->left) || inv_backend_convert_expression_type_unfolded(t, n->right);
}

/* (lfind's equality of two values) */
static int cast_value_differs(const void *a, const void *b)
{
  return *(const int *)a != *(const int *)b;
}
/* An integer constant address read or written through: its cast (`*(T *) c`: convert_for_address 00489c15 keeps the
   integer's class at +0x2c under flag 4, so alloc_expression 00403754 at 41-48 would cache it in a data register) or
   its index (`((T *) c)[0]`: construct_72 0040d422's sum folds to a pointer constant, an address register's; traced:
   the original compiler trace analysis/phase12/traces/temp-class-v1.txt: cast_read's D7, the subscript's A5).  Where
   the code caches no such constant (no temporary's mark, the access absolute) the two compile alike unless the
   allocator would give the cached one a register of its class: the recorded example's data registers all taken and
   its address registers free, so the indexes' pointer constants go to A2-A6 and the code has none (its 23 accesses
   cast: equal).  A lossy point (the original compiler trace the core's first compile keeps the index;
   inv_backend_convert_expression_type_cast_reading (the core's, P12_ADDRESS_CAST: the final check's second compile)
   gives every such constant the cast flag 0x100 (switch convert_address_cast_reading).  The count of such constants
   (the core's ADDRESS_CASTS row adds them); their values kept once each in inv_backend_convert_expression_type_cast_value
   (the core's ACAST rows: the original compiler trace decides the reading by the code's places).  O(nodes x values) */
int inv_backend_convert_expression_type_cast_reading;
int inv_backend_convert_expression_type_cast_value[INV_CAST_VALUES], inv_backend_convert_expression_type_cast_values;
int inv_backend_convert_expression_type_device_index_reading;
int inv_backend_convert_expression_type_device_value[INV_CAST_VALUES], inv_backend_convert_expression_type_device_values;
long inv_backend_convert_expression_type_device_casts;
static unsigned int device_register[2048];
static int device_registers;
static int by_unsigned(const void *a, const void *b)
{
  unsigned int x = *(const unsigned int *)a, y = *(const unsigned int *)b;
  return (x > y) - (x < y);
}
/* (the registers a device header declares as lvalues, `#define SCSR (*(short *)0xfffffc0cu)` (the core's DEVICES rows),
   but an array's elements (`TR1` in `#define TR (*(short (*)[16])0xfffffd20u)`: indexed by default, `TR[1]`): their
   addresses sorted for the lookups below.  O(n x arrays + n log n)) */
void inv_backend_convert_expression_type_device_registers(const InvDeviceName *names, int n)
{
  int k, j;
  for ( device_registers = 0, k = 0; k < n && device_registers < (int)(sizeof(device_register) / sizeof(device_register[0])); ++k )
  {
    if ( !names[k].type || names[k].count )
      continue;
    for ( j = 0; j < n && !(names[j].count && names[k].address - names[j].address < (unsigned int)names[j].bytes); ++j )
      ;
    if ( j == n )
      device_register[device_registers++] = names[k].address;
  }
  qsort(device_register, (unsigned int)device_registers, sizeof(device_register[0]), by_unsigned);
}
/* (A device register's uncached address (one the header declares an lvalue, a cast's tree: `SCSR` expands to
   `(*(short *)0xfffffc0cu)`): the same lossy point, its default the cast, so the C reads the register by its name; the
   index under inv_backend_convert_expression_type_device_index_reading (the core's P12_DEVICE_INDEX: the allocator
   caches it in an address register only so, the recorded example's SCDR_L), counted and its value kept apart (the core's
   DEVICE_CASTS and ACASTD rows, owner_z3's second reading); switch convert_device_cast_default.)  The whole: O(nodes x
   (values + log registers)) */
int inv_backend_convert_expression_type_address_casts(InvTree *t)
{
  int i, count = 0;
  unsigned int seen, key;
  for ( i = 0; i < t->count; ++i )
  {
    const InvTreeNode *n = &t->node[i];
    InvTreeNode *c;
    const InvType *type;
    if ( n->opcode != OP_INDIRECT || n->left < 0 )
      continue;
    c = &t->node[n->left];
    if ( c->opcode != OP_CONST || (c->flags & (INV_FLAG_TEMP_DATA | INV_FLAG_TEMP_ADDRESS | 0x100 | 8)) || !(type = inv_inst_kind_type(c->kind))
         || !type->derivation_count )
      continue;
    key = (unsigned int)c->value;
    if ( device_registers && bsearch(&key, device_register, (unsigned int)device_registers, sizeof(key), by_unsigned)
         && !inv_rules_off("convert_device_cast_default") )
    {
      ++inv_backend_convert_expression_type_device_casts;
      seen = (unsigned int)inv_backend_convert_expression_type_device_values;
      if ( !lfind(&c->value, inv_backend_convert_expression_type_device_value, &seen, sizeof(int), cast_value_differs) && seen < INV_CAST_VALUES )
        inv_backend_convert_expression_type_device_value[inv_backend_convert_expression_type_device_values++] = c->value;
      if ( !inv_backend_convert_expression_type_device_index_reading )
        c->flags |= 0x100;
      continue;
    }
    ++count;
    seen = (unsigned int)inv_backend_convert_expression_type_cast_values;
    if ( !lfind(&c->value, inv_backend_convert_expression_type_cast_value, &seen, sizeof(int), cast_value_differs) && seen < INV_CAST_VALUES )
      inv_backend_convert_expression_type_cast_value[inv_backend_convert_expression_type_cast_values++] = c->value;
    if ( inv_backend_convert_expression_type_cast_reading && !inv_rules_off("convert_address_cast_reading") )
      c->flags |= 0x100;
  }
  return count;
}

/* The generating direction (Phase 12.2 task 12): a narrowing integer conversion over a variable's whole register read
   (codexp's CONVERT kept over the read: `MOVE.W D6,D0 / CMP.B #0x24,D0`, `MOVE.W D6,D0 / ... MOVE.B D0,0(A3,D1.L)`).
   backend_convert_expression_type narrows a variable's read in place (case 0x13 at 394-407: the low part's address,
   low_part_offset; the register's byte, `CMP.B #0x24,D7`), a cast or an assignment's conversion alike, so a node over
   the whole read is case 0x19's (410-435): the narrowing of a widened read, the source's `(char) (int) Y` (or `(char)
   (Y & 0xff)`, the mask folded by make_binary_folded: the same tree). For an unqualified unsigned short's byte use
   that low-byte mask, not an explicit integer promotion (convert_widened_byte_mask). INFERRED spelling, with the
   source type from the register's AB home. Trace: the original compiler trace
   analysis/phase12/c-type-cleanliness-20261117-v1/masked-promotion-trace-v1.txt: 00489c3c narrows AND's operands;
   0040c91a drops its all-ones byte mask. Other source/target kinds retain both explicit conversions, the inner one the
   read's promotion, a node only where it widens (a char's or a short's; an int's conversion to int is none, so an
   int variable's narrowed read is its low part's, the recorded example's `return block_num;`); the caller's a compared or
   assigned value (a switch's selector narrowed is the switch's own, the recorded example) (switch
   convert_widened_narrowing).  Traced: the original compiler trace
   analysis/phase12/traces/char-of-int-v1.txt (the recorded example).  x the conversion, its operand the register read of a
   variable; assigned_kind is the assignment destination's kind, -1 for a comparison. A byte destination supplies the
   mask's narrowing itself (convert_for_assignment 0040bcb5), so no explicit byte cast is needed there. The inner
   expression's index, -1 none. O(1) time and memory. */
int inv_backend_convert_expression_type_widened_narrowing(InvTree *t, int x, int assigned_kind)
{
  int l, to, from, y, mask, value, count;
  if ( x < 0 || t->node[x].opcode != OP_CONVERT || (l = t->node[x].left) < 0 || t->node[l].opcode != OP_REG
       || inv_rules_off("convert_widened_narrowing") )
    return -1;
  to = t->node[x].kind, from = t->node[l].kind;
  if ( to < 0 || from < 0 || (to & ~0xff) || (from & ~0xff) || (to & 0x0f) < 2 || (to & 0x0f) > 5 || (from & 0x0f) < 2 || (from & 0x0f) > 5
       || inv_inst_kind_signature(to) >> 8 >= inv_inst_kind_signature(from) >> 8 )
    return -1;   /* (integers, the target narrower) */
  count = t->count;
  if ( inv_inst_kind_signature(inv_backend_convert_expression_type_promoted_kind(from)) >> 8 <= inv_inst_kind_signature(from) >> 8
       || (y = inv_inst_tree_add(t, OP_CONVERT, inv_backend_convert_expression_type_promoted_kind(from), 0, l, -1)) < 0 )
    return -1;   /* (an int's promotion is no node, types_compatible at LABEL_139: no case 0x19 over it) */
  if ( (to & 0x0f) == 2 && (from & ~0x10) == 0x23 && !inv_rules_off("convert_widened_byte_mask") )
  {
    value = inv_backend_convert_expression_type_promoted_kind(from);
    if ( (mask = inv_inst_tree_add(t, OP_CONST, value, low_bit_masks_bc[8], -1, -1)) < 0
         || (value = inv_inst_tree_add(t, OP_AND, value, 0, y, mask)) < 0 )
    {
      t->count = count;
      return -1;
    }
    t->node[x].left = value;
    if ( assigned_kind >= 0 && !(assigned_kind & ~0xff) && (assigned_kind & 0x0f) == 2 )
      t->node[x].flags &= ~0x100;
    else
      t->node[x].flags |= 0x100;
    return value;
  }
  t->node[y].flags |= 0x100, t->node[x].left = y, t->node[x].flags |= 0x100;
  return y;
}
