/* Inverse of fold_expressions' (004431f6) fold of a block's last definition into the
   block's exit (004448fb, fold_complex 00444c43), from their code:

     an item whose tree d is a definition (class 0x84) and whose next item (with a2: the
     next item with a tree) is the block end (action 23), when 004448fb accepts it:
       d's left L has no side effects;
       exit kind 3 (a condition): the exit tree is LNOT (18); u = its operand;
       exit kind 4 (a return): u = the exit tree;
       u is L (ccm_same_expression, the same type 00484806, no ARGUMENT_SEQUENCE in it:
         00420c5a(u, 48)), or d is ASSIGN and u is its right side R (R not reading L:
         00420b3b), and the lifetime tests 00444b90 / 004443a5 pass;
     fold_complex(block, item, d, u):
       d = ASSIGN(L, CONST c) (c not a frame offset): u becomes c converted to u's type
         (backend_convert_expression_type), d stays;
       otherwise: u becomes a copy of d's node (copy_words48: ASSIGN(L, R) with the same
         children), d's action becomes kind 29 (removed) and its item is unlinked
         (0044485a).

   The removed action keeps its statement: genblk gives a kind-29 action with a source
   statement a pending statement label (opt_30 and opt_32), so the folded exit's code
   carries the definition's label and emit_folded_exit puts the exit statement's label
   on the branch (genblk's inverse: a statement run, a statement label and a lone
   conditional branch).  Compiled from `if (!(x = e))` instead the code is the same but
   has one statement label less (measured on example_symbol: 7 folds, the same 1047
   instruction lines, 7 statement labels and 7 .S statement records less).

   inv_fold_complex undoes the definition branch for a block whose exit carries a folded
   statement: the exit's u = ASSIGN(L, R) gives the definition ASSIGN(L, R) (the block's
   last expression action) and u = L.  (u = R, `x = e; if (!e)`, folds to the same tree;
   the inverse gives the u = L form.)  The constant branch leaves no removed statement
   and is not inverted here. */
#include "ccm1q_raw.h"
#include "inverse.h"

/* t with its subtree at `at` replaced by the subtree `with` of `source` */
static int replaced(InvTree *out, const InvTree *t, int i, int at, const InvTree *source, int with)
{
  const InvTreeNode *n = &t->node[i];
  int l, r;
  if ( i == at )
    return inv_make_binary_folded_tree_copy_into(out, source, with);
  l = n->left >= 0 ? replaced(out, t, n->left, at, source, with) : -1;
  r = n->right >= 0 ? replaced(out, t, n->right, at, source, with) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

int inv_fold_complex(const InvTree *exit, int exit_kind, InvTree *definition, InvTree *unfolded_exit)
{
  int u;
  const InvTreeNode *d;
  if ( exit->root < 0 )
    return 0;
  if ( exit_kind == 3 )
  {
    if ( exit->node[exit->root].opcode != OP_LNOT || exit->node[exit->root].left < 0 )
      return 0;
    u = exit->node[exit->root].left;
  }
  else if ( exit_kind == 4 )
    u = exit->root;
  else
    return 0;
  d = &exit->node[u];
  if ( d->opcode != OP_ASSIGN || d->left < 0 || d->right < 0 )
    return 0;
  inv_make_binary_folded_subtree(exit, u, definition);
  unfolded_exit->count = 0;
  unfolded_exit->root = replaced(unfolded_exit, exit, exit->root, u, exit, d->left);
  return unfolded_exit->root >= 0;
}

/* the same on a chain: a block with exit 3 or 4 whose last expression-like action (1, 2,
   3, 29) is a removed one (29) and whose exit tree unfolds: the removed action is the
   definition again, the exit tree the unfolded one */
int inv_fold_complex_chain(InvChain *c)
{
  InvFlow *f = &c->flow;
  static InvTree definition, unfolded;
  int b, k, last = -1, n = 0;
  for ( b = 0, k = 0; b < f->nblocks; ++b )
  {
    InvFlowBlock *fb = &f->block[b];
    for ( last = -1; k < f->nitems && f->item[k].block == b; ++k )
    {
      const InvFlowItem *x = &f->item[k];
      if ( x->kind == INV_IT_EXPR || (x->kind == INV_IT_ACTION && (x->value == 2 || x->value == 3 || x->value == 29)) )
        last = k;
    }
    if ( last < 0 || f->item[last].kind != INV_IT_ACTION || f->item[last].value != 29 || (fb->exit != 3 && fb->exit != 4)
         || fb->exit_tree < 0 || !inv_fold_complex(&c->tree[fb->exit_tree], fb->exit, &definition, &unfolded) )
      continue;
    if ( (f->item[last].tree = inv_chain_add(c, &definition)) < 0 )
      continue;
    f->item[last].kind = INV_IT_EXPR, f->item[last].value = 1;
    c->tree[fb->exit_tree] = unfolded;
    ++n;
  }
  return n;
}

/* fold_expressions' folds of a loop entry's condition (the copy set_node_record puts on
   the entry jump, exit 7: a constant once the initializer's values reach it; rule 0x10000
   of fold_branches then makes the entry a fall-through) undone from the front end's code:
   the entry carries a copy of the loop's condition, the test block's (bb_ebcc(!!c), the
   entry's target) */
int inv_fold_expressions_entry_conditions_chain(InvChain *c)
{
  InvFlow *f = &c->flow;
  int b, n = 0;
  for ( b = 0; b < f->nblocks; ++b )
  {
    InvFlowBlock *fb = &f->block[b];
    int t = fb->target, copy;
    if ( fb->exit != 7 || t < 0 || t >= f->nblocks || f->block[t].exit != 3 || f->block[t].exit_tree < 0 )
      continue;
    if ( fb->exit_tree >= 0 && inv_inst_tree_equal(&c->tree[fb->exit_tree], c->tree[fb->exit_tree].root, &c->tree[f->block[t].exit_tree],
                                              c->tree[f->block[t].exit_tree].root) )
      continue;
    if ( (copy = inv_chain_add(c, &c->tree[f->block[t].exit_tree])) < 0 )
      continue;
    fb->exit_tree = copy;
    ++n;
  }
  return n;
}

/* The trace inverse of fold_expressions, from its code: the changed word cleared; nothing
   without opt_67; over the blocks (the list from the argument, by their first word) and each
   block's items (from +0x18 by +4; the items its records name, each owned by the block +0x0c):
   an item with a sole definition reference (sole_definition_reference) folds a constant
   definition (foldable_constant_definition: item_tree, fold_constants), or, with uses allowed,
   its use found (find_fold_use: 1 fold_exp, 4 in mode fold_last) and the moved objects copied
   (mode: copy_ian_asn) or refreshed (refresh_moved_objects of the use's item, +4); an item
   without one, uses allowed, a test-class tree (class flags 0x84) followed by a branch (the next
   item with a tree, its action 23): an intermediate fold (is_fold_inter, fold_intermediate), else
   (in mode the next tree searched again) a complex fold (can_fold_complex, fold_complex), each
   followed by the objects copied (mode, then the next item) or refreshed (the block's +0x1c); a
   changed block's code flag and lives repaired (bbc_hascode, lv_repair_block).  The value 1 when
   anything changed.  So the blocks, the mode, the flag and the trace give the value (the
   changed word before free) (inv_fold_expressions_member: 1, or 0). */
extern char opt_67_fold __asm__("DAT_004be6a7");
extern unsigned char backend_opcode_class_flags_expressions[98] __asm__("DAT_004bd5a0");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* the objects after a fold: copied (mode) or refreshed */
static int moved(const InvDriverCall *calls, int count, int *at, int mode, unsigned int block, unsigned int item, unsigned int other)
{
  int k = *at;
  if ( mode ? !record_is(calls, count, k, INV_DRIVER_COPY_IAN, other) || calls[k].b != item
            : !record_is(calls, count, k, INV_DRIVER_REFRESH_MOVED, block) || calls[k].b != item || calls[k].c != other )
    return 0;
  *at = k + 1;
  return 1;
}

/* the next item with a tree, from an item's next: its record's item (0 none) */
static int next_tree(const InvDriverCall *calls, int count, int *at, unsigned int item, unsigned int *found)
{
  unsigned int j;
  int k = *at;
  for ( j = *(const unsigned int *)(item + 4); j; j = *(const unsigned int *)(j + 4) )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, j) )
      return 0;
    if ( calls[k++].value )
      break;
  }
  *found = j, *at = k;
  return 1;
}

int inv_fold_expressions_member(const void *block_list, int fold_mode, int allow_uses, int value, const InvDriverCall *calls, int count)
{
  unsigned int block, item, use, tree, found, other;
  int k = 0, block_changed, any = 0, kind, folded;
  if ( !opt_67_fold )
    return count == 0 && !value;
  for ( block = (unsigned int)block_list; block; block = *(const unsigned int *)block )
  {
    block_changed = 0;
    for ( item = *(const unsigned int *)(block + 24); item; item = *(const unsigned int *)(item + 4) )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_SOLE_DEF, item) )
        return 0;
      if ( (use = calls[k++].value) )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_FOLDABLE_DEF, item) || calls[k].b != use )
          return 0;
        if ( calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, item) || !record_is(calls, count, k + 1, INV_DRIVER_FOLD_CONSTANTS, item)
               || calls[k + 1].b != use || calls[k + 1].c != calls[k].value )
            return 0;
          block_changed |= (int)calls[k + 1].value, k += 2;
          continue;
        }
        if ( !allow_uses )
          continue;
        if ( !record_is(calls, count, k, INV_DRIVER_FIND_FOLD_USE, item) || calls[k].b != use || calls[k].c != (unsigned int)fold_mode )
          return 0;
        kind = (int)calls[k].value, found = calls[k++].out, folded = 0;
        if ( kind == 1 )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_FOLD_EXP, block) || calls[k].b != item || calls[k].c != found )
            return 0;
          folded = (int)calls[k++].value;
        }
        else if ( kind == 4 && fold_mode )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_FOLD_LAST, block) || calls[k].b != item || calls[k].c != found )
            return 0;
          folded = (int)calls[k++].value;
        }
        if ( folded )
        {
          other = *(const unsigned int *)(found + 4);
          if ( !moved(calls, count, &k, fold_mode, block, item, other) )
            return 0;
          block_changed |= folded;
        }
        continue;
      }
      if ( !allow_uses )
        continue;
      if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, item) )
        return 0;
      if ( !(tree = calls[k++].value) || !(backend_opcode_class_flags_expressions[(signed char)((const InvNode *)tree)->opcode_0a] & 0x84) )
        continue;
      if ( !next_tree(calls, count, &k, item, &found) )
        return 0;
      if ( !found )
        continue;
      if ( record_is(calls, count, k, INV_DRIVER_IS_FOLD_INTER, block) && calls[k].b == item && calls[k].c == tree )   /* (the next action 23) */
      {
        if ( calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_FOLD_INTERMEDIATE, block) || calls[k].b != item || calls[k].c != tree || calls[k].d != calls[k - 1].out )
            return 0;
          ++k, block_changed = 1;
          if ( !moved(calls, count, &k, fold_mode, block, item, *(const unsigned int *)(block + 28)) )
            return 0;
          continue;
        }
      }
      if ( fold_mode && !next_tree(calls, count, &k, item, &found) )
        return 0;
      if ( record_is(calls, count, k, INV_DRIVER_CAN_FOLD_COMPLEX, block) && calls[k].b == item && calls[k].c == tree )
      {
        if ( calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_FOLD_COMPLEX, block) || calls[k].b != item || calls[k].c != tree || calls[k].d != calls[k - 1].out )
            return 0;
          if ( calls[k++].value )
          {
            block_changed = 1;
            if ( !moved(calls, count, &k, fold_mode, block, item, *(const unsigned int *)(block + 28)) )
              return 0;
          }
        }
      }
    }
    if ( block_changed )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_HASCODE, block) || !record_is(calls, count, k + 1, INV_DRIVER_LV_BLOCK, block) )
        return 0;
      k += 2;
    }
    any |= block_changed;
  }
  return k == count && any == value;
}
