/* Inverse of split_compound_assignment (0044f8ea), from its code: a compound assignment
   (class flags 0x40 and 4) of an arithmetic or pointer left side (a bit field for 67 and 68:
   header_is_bit_field) and an arithmetic right side (header_is_arithmetic, header_is_pointer)
   of another type class (backend_type_class of the right, then the left) is split: the first
   plain opcode (not 76 or 77) normalizing to it (backend_normalized_opcodes) is built of the
   left side's clone (backend_clone_expression_form, mode 0) and the right side
   (ccm1q_node_construct), converted to the left type (backend_convert_expression_type), and
   the node becomes the assignment 51 of the left side and it, crunched (crunch, flags 16);
   the value 1; else 0 and nothing changed.  The opcode and the right side the split
   overwrites come back from the trace: the opcode the constructed one normalizes to (its
   class flags and the first such: checked), the right side the constructor's second
   operand.  So the node (unsplit), or the trace (the tests, the classes, the clone, the
   constructor's pre-order record, the conversion's with the left type's word, crunch's and
   its node state) give the node before (inv_split_compound_assignment_member: 1 and the
   opcode and the right side before, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char backend_opcode_class_flags_split[98] __asm__("DAT_004bd5a0");
extern char backend_normalized_opcodes_split[98] __asm__("DAT_004bdb10");

static int is_compound(int opcode)
{
  return opcode >= 0 && opcode < 98 && (backend_opcode_class_flags_split[opcode] & 0x40) && (backend_opcode_class_flags_split[opcode] & 4);
}

/* the forward's plain opcode: the first (not 76 or 77) normalizing to the opcode, or -1 */
static int first_plain_opcode(int opcode)
{
  int q;
  for ( q = 0; q < 98; ++q )
    if ( q != 76 && q != 77 && backend_normalized_opcodes_split[q] == opcode )
      return q;
  return -1;
}

/* the tests in the forward order: 1 when one refuses (the trace ends there), -n when the
   classes differ after n records, 0 for another trace */
static int refused_in_order(int opcode, unsigned int left, unsigned int right, const InvDriverCall *calls, int count)
{
  int k = 0;
  if ( !is_compound(opcode) )
    return count == 0;
  if ( opcode == 67 || opcode == 68 )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_IS_BIT_FIELD || calls[k].a != left )
      return 0;
    if ( !calls[k++].value )
      return k == count;
  }
  if ( k >= count || calls[k].kind != INV_DRIVER_IS_ARITHMETIC || calls[k].a != left )
    return 0;
  if ( !calls[k++].value )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_IS_POINTER || calls[k].a != left )
      return 0;
    if ( !calls[k++].value )
      return k == count;
  }
  if ( k >= count || calls[k].kind != INV_DRIVER_IS_ARITHMETIC || calls[k].a != right )
    return 0;
  if ( !calls[k++].value )
    return k == count;
  if ( k + 1 >= count || calls[k].kind != INV_DRIVER_TYPE_CLASS || calls[k].a != right || calls[k + 1].kind != INV_DRIVER_TYPE_CLASS
       || calls[k + 1].a != left )
    return 0;
  return calls[k].value == calls[k + 1].value ? k + 2 == count : -(k + 2);   /* (classes differ: the split's records follow) */
}

int inv_split_compound_assignment_member(const unsigned char *assign_node, int value, const InvDriverCall *calls, int count, int *opcode_before,
                                         unsigned int *right_before)
{
  unsigned int left, right;
  int plain_opcode, opcode, k, r;
  if ( !value )   /* (nothing changed: the node is the one before) */
  {
    left = *(const unsigned int *)(assign_node + 28);
    *opcode_before = (signed char)assign_node[10], *right_before = *(const unsigned int *)(assign_node + 32);
    r = refused_in_order(*opcode_before, left, *right_before, calls, count);
    return r == 1 || (r == -count && first_plain_opcode(*opcode_before) < 0);
  }
  /* split: the constructor's record names the plain opcode and the right side; the left
     side is the first test's (crunch rewrites the node) */
  for ( k = 0; k < count && calls[k].kind != INV_DRIVER_NODE_CONSTRUCT; ++k )
    ;
  if ( value != 1 || k >= count || k < 2 )
    return 0;
  plain_opcode = (int)calls[k].a, right = calls[k].c, left = calls[0].a;
  if ( plain_opcode < 0 || plain_opcode >= 98 )
    return 0;
  opcode = backend_normalized_opcodes_split[plain_opcode];
  if ( first_plain_opcode(opcode) != plain_opcode || refused_in_order(opcode, left, right, calls, k - 1) != -(k - 1) )
    return 0;
  if ( calls[k - 1].kind != INV_DRIVER_CLONE || calls[k - 1].a != left || calls[k - 1].b || calls[k].b != calls[k - 1].value )
    return 0;
  if ( count != k + 4 || calls[k + 1].kind != INV_DRIVER_CONVERT || calls[k + 1].a != calls[k].value
       || (calls[k + 1].d & 0xffff) != *(const unsigned short *)left || calls[k + 2].kind != INV_DRIVER_CRUNCH || calls[k + 2].a != (unsigned int)assign_node
       || calls[k + 2].b || calls[k + 2].c != 16 || calls[k + 2].d || calls[k + 2].e || calls[k + 2].out || calls[k + 3].kind != INV_DRIVER_CRUNCH_STATE
       || calls[k + 3].a != 51 || calls[k + 3].b != left || calls[k + 3].c != calls[k + 1].value )
    return 0;
  *opcode_before = opcode, *right_before = right;
  return 1;
}

/* The generating direction (Phase 12.2 task 12): an op-assignment whose sides' type classes differ, its left a register
   inst could not take.  crunch 00421eaf at 551-572 (split_constant_compound_assignments, DAT_004ac118) puts the reused
   register holding L's value as the op-assignment's left (ASSIGN(L, OP=(reg, R)), R a leaf); inst 0044db64 finds no rule
   for OP=(reg, R) and calls this split (at 580-582): reg = (reg op R) converted, crunched with flags 16; the conversion's
   helper needs the register in memory, so inst's last gasp (at 572-643, backend_materialize_expression 0042101d)
   materializes it in a frame slot, its store printed first, the split's assignment writes the slot and the outer
   assignment copies the value into L.  The core reads three trees of one statement: ASSIGN(t1, V) (the spill: t1 an
   anonymous frame temporary, V the register), ASSIGN(t2, CONVERT(OP(CONVERT(t1 or V), R))) (the split's assignment, t2
   the slot's next value) and ASSIGN(L, t2) (the outer): together OP=(L, R), OP= the plain operator's assignment operator
   (backend_normalized_opcodes, the first plain opcode check of the split), L's and R's type classes differing.  Traced:
   the original compiler trace analysis/phase12/traces/mixed-compound-v1.txt (the recorded example
   `time += 86400000.0`; switch split_compound_mixed).  The trees' new count.  O(trees x nodes) */
/* (an anonymous temporary's read, INDIRECT(VARIABLE of INV_TEMPORARY): its entry, else 0.  O(1)) */
static int temporary_read(const InvTree *t, int i)
{
  return i >= 0 && t->node[i].opcode == OP_INDIRECT && t->node[i].left >= 0 && t->node[t->node[i].left].opcode == OP_VARIABLE
         && (t->node[t->node[i].left].value & 0xff000000) == INV_TEMPORARY ? t->node[t->node[i].left].value : 0;
}
/* (the three trees as above: the operation's and the right operand's nodes in the split's tree.  O(nodes)) */
static int mixed_triple(const InvTree *spill, const InvTree *split, const InvTree *store, int *operation, int *operand)
{
  const InvTreeNode *a, *b, *c, *x, *o, *y;
  int t1, t2, left;
  if ( spill->root < 0 || split->root < 0 || store->root < 0 )
    return 0;
  a = &spill->node[spill->root], b = &split->node[split->root], c = &store->node[store->root];
  if ( a->opcode != OP_ASSIGN || b->opcode != OP_ASSIGN || c->opcode != OP_ASSIGN || a->right < 0 || b->right < 0 || c->left < 0
       || !(t1 = temporary_read(spill, a->left)) || !(t2 = temporary_read(split, b->left)) || temporary_read(store, c->right) != t2 )
    return 0;
  x = &split->node[b->right];
  if ( x->opcode != OP_CONVERT || x->left < 0 || (o = &split->node[x->left])->opcode < 0 || o->opcode >= 98 || o->left < 0 || o->right < 0
       || first_plain_opcode(backend_normalized_opcodes_split[o->opcode]) != o->opcode || !is_compound(backend_normalized_opcodes_split[o->opcode]) )
    return 0;
  y = &split->node[o->left];
  left = y->opcode == OP_CONVERT && y->left >= 0 ? y->left : o->left;
  if ( temporary_read(split, left) != t1 && !inv_inst_tree_equal(split, left, spill, a->right) )
    return 0;   /* (the split's left: the slot or the register's value the spill stored) */
  if ( inv_inst_kind_class(store->node[c->left].kind) < 0 || inv_inst_kind_class(split->node[o->right].kind) < 0
       || inv_inst_kind_class(store->node[c->left].kind) == inv_inst_kind_class(split->node[o->right].kind) )
    return 0;   /* (split_compound_assignment's: the classes differ) */
  *operation = x->left, *operand = o->right;
  return 1;
}
/* (the statement's trees in order, each such triple one tree.  O(trees x nodes)) */
int inv_split_compound_assignment_merge(InvTree *trees, int *ids, int count)
{
  static InvTree out;
  int k, operation, operand, l, r, j;
  if ( inv_rules_off("split_compound_mixed") )
    return count;
  for ( k = 0; k + 2 < count; ++k )
  {
    if ( (ids[k] & INV_STATEMENT_PART) != (ids[k + 1] & INV_STATEMENT_PART) || (ids[k] & INV_STATEMENT_PART) != (ids[k + 2] & INV_STATEMENT_PART)
         || !mixed_triple(&trees[k], &trees[k + 1], &trees[k + 2], &operation, &operand) )
      continue;
    out.count = 0;
    if ( (l = inv_make_binary_folded_tree_copy_into(&out, &trees[k + 2], trees[k + 2].node[trees[k + 2].root].left)) < 0
         || (r = inv_make_binary_folded_tree_copy_into(&out, &trees[k + 1], operand)) < 0
         || (out.root = inv_inst_tree_add(&out, backend_normalized_opcodes_split[trees[k + 1].node[operation].opcode],
                                          trees[k + 2].node[trees[k + 2].root].kind, 0, l, r)) < 0 )
      continue;
    trees[k] = out;
    for ( j = k + 1; j + 2 < count; ++j )
      trees[j] = trees[j + 2], ids[j] = ids[j + 2];
    count -= 2;
  }
  return count;
}
