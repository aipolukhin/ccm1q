/* Inverse of scrub_expressions (00468dff), from its code: under opt_67 (the counter reset
   once, reset_counter_once 0) along the blocks (by word 0) and their actions (+0x10, by
   word 0) each of kind 1 has its tree's indexed address read (indexed_address_scale: the
   owner, the sign and scale), and an owner gives absorb_increment of the block, the
   action's item, the owner, the scale, the sign and the tree; a block where one absorbed
   has its sets repaired (lv_repair_block); the value whether any did.  absorb_increment
   makes the absorbed action kind 29.  So a candidate before (the actions' kinds) and the
   trace of the calls made (indexed_address_scale with its value and outputs,
   absorb_increment with its value, lv_repair_block) are a member when the code run on them
   gives the trace and the value (inv_scrub_expressions_member: 1, or 0; -1 past the
   candidate); each call's effects its own inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_67_scrub __asm__("DAT_004be6a7");

int inv_scrub_expressions_member(const unsigned int *first, int value, const unsigned char *kinds_before, int action_count, const InvDriverCall *calls, int count)
{
  const unsigned int *block, *action;
  int k = 0, t = 0, any = 0;
  if ( !opt_67_scrub )
    return !value && !count;
  for ( block = first; block; block = (const unsigned int *)block[0] )
  {
    int changed = 0;
    for ( action = (const unsigned int *)block[4]; action; action = (const unsigned int *)action[0], ++k )
    {
      const InvDriverCall *c;
      if ( k >= action_count )
        return -1;
      if ( kinds_before[k] != 1 )
        continue;
      if ( t >= count || (c = &calls[t++])->kind != INV_DRIVER_INDEXED || c->a != action[6] )
        return 0;
      if ( c->value )
      {
        const InvDriverCall *x;
        if ( t >= count || (x = &calls[t++])->kind != INV_DRIVER_ABSORB || x->a != (unsigned int)block || x->b != action[3] || x->c != c->value || x->d != c->c
             || x->e != (unsigned char)c->b || x->out != action[6] )
          return 0;
        changed |= (int)x->value;
      }
    }
    if ( changed )
    {
      if ( t >= count || calls[t].kind != INV_DRIVER_LV_BLOCK || calls[t].a != (unsigned int)block )
        return 0;
      ++t, any = 1;
    }
  }
  return k == action_count && t == count && value == any;
}

/* ---------- the tree inverse (restored 2026-10-27 from commit 7e5ea6192^: test_real_codexp calls it; the trace inverse above replaced it in batch 56) ----------

Inverse of scrub_expressions (00468dff), from its code:

   for each expression action whose tree is v += c (00468f2d: ADD_ASSIGN of a variable,
   c a constant: for a pointer the size of its targets, else +-1), the use of v before it
   (c > 0: the previous use, a2[2]) or after it (c < 0: the next use, a2[1]) that reads
   *v with the size |c| (004696e5 returns 1: an INDIRECT of class size |c| whose child
   is the INDIRECT of v's object) when the lifetimes allow (0046922f): that INDIRECT is
   marked 0x10 (post-increment, the 68k (An)+) or 0x20 (pre-decrement, -(An)), the
   v += c action becomes kind 29 (removed), the uses and lifetimes repaired.  (004696e5's
   other answer, a read of v itself in an assignment, rewrites the use as v - c: not
   inverted here, the corpus has none.)

   inv_scrub_expressions_trees gives the trees back: per tree with a marked INDIRECT, that mark cleared and
   v += c restored after it (0x10) or before it (0x20), c the INDIRECT's size (negated
   for 0x20), typed as make_assignment typed it (the assignment and its left the pointer's
   kind, the constant an int). */
extern int __cdecl backend_type_size_bytes_trees(const InvType *type) __asm__("FUN_004866cd");

/* the first marked INDIRECT of the tree (0x10 / 0x20), -1 none */
static int trees_marked_use(const InvTree *t, int i)
{
  const InvTreeNode *n;
  int r;
  if ( i < 0 )
    return -1;
  n = &t->node[i];
  if ( n->opcode == OP_INDIRECT && (n->flags & 0x30) && n->left >= 0 && t->node[n->left].opcode == OP_INDIRECT )
    return i;
  if ( (r = trees_marked_use(t, n->left)) >= 0 )
    return r;
  return trees_marked_use(t, n->right);
}

int inv_scrub_expressions_trees(const InvTree *trees, int count, InvTree *out, int max)
{
  int k, n = 0;
  for ( k = 0; k < count; ++k )
  {
    InvTree t = trees[k], effect;
    int u = trees_marked_use(&t, t.root), flag, size, pointer, read;
    if ( u < 0 )
    {
      if ( n < max )
        out[n++] = t;
      continue;
    }
    flag = t.node[u].flags & 0x30;
    t.node[u].flags &= ~0x30;
    size = backend_type_size_bytes_trees(inv_inst_kind_type(t.node[u].kind));
    /* v += c: ADD_ASSIGN(INDIRECT(v), CONST c), the pointer's kind */
    effect.count = 0;
    pointer = t.node[t.node[u].left].kind;
    read = inv_inst_tree_add_like(&effect, &t.node[t.node[t.node[u].left].left], -1, -1);
    read = inv_inst_tree_add(&effect, OP_INDIRECT, pointer, 0, read, -1);
    effect.root = inv_inst_tree_add(&effect, OP_ADD_ASSIGN, pointer, 0, read,
                               inv_inst_tree_add(&effect, OP_CONST, 4, flag == 0x10 ? size : -size, -1, -1));
    if ( flag == 0x20 && n < max )
      out[n++] = effect;
    if ( n < max )
      out[n++] = t;
    if ( flag == 0x10 && n < max )
      out[n++] = effect;
  }
  return n;
}

/* the same on a chain: per expression action with a marked use, the mark cleared and the
   removed action (29) after it (0x10) or before it (0x20) in its block the v += c again */
int inv_scrub_expressions_chain(InvChain *c)
{
  InvFlow *f = &c->flow;
  int k, n = 0;
  for ( k = 0; k < f->nitems; ++k )
  {
    InvFlowItem *x = &f->item[k];
    InvTree *t, effect;
    int u, flag, size, pointer, read, q, step;
    if ( x->kind != INV_IT_EXPR || x->tree < 0 )
      continue;
    t = &c->tree[x->tree];
    while ( (u = trees_marked_use(t, t->root)) >= 0 )
    {
      flag = t->node[u].flags & 0x30;
      step = flag == 0x10 ? 1 : -1;
      for ( q = k + step; q >= 0 && q < f->nitems && f->item[q].block == x->block
                          && !(f->item[q].kind == INV_IT_ACTION && f->item[q].value == 29); q += step )
        ;
      if ( q < 0 || q >= f->nitems || f->item[q].block != x->block )
        break;
      t->node[u].flags &= ~0x30;
      size = backend_type_size_bytes_trees(inv_inst_kind_type(t->node[u].kind));
      effect.count = 0;
      pointer = t->node[t->node[u].left].kind;
      read = inv_inst_tree_add_like(&effect, &t->node[t->node[t->node[u].left].left], -1, -1);
      read = inv_inst_tree_add(&effect, OP_INDIRECT, pointer, 0, read, -1);
      effect.root = inv_inst_tree_add(&effect, OP_ADD_ASSIGN, pointer, 0, read,
                                 inv_inst_tree_add(&effect, OP_CONST, 4, flag == 0x10 ? size : -size, -1, -1));
      if ( (f->item[q].tree = inv_chain_add(c, &effect)) < 0 )
        break;
      f->item[q].kind = INV_IT_EXPR, f->item[q].value = 1;
      ++n;
    }
  }
  return n;
}
