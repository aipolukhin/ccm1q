/* Inverse of replace_common_subexpression (0047699e), from its code: every marked candidate
   (+0x20) of subexpression_candidates (linked at +4) is replaced, the value their count: a
   temporary of its first occurrence's type (make_temporary; for an address-taken one (flag
   4) of a pointer to it, make_pointer_type, then the copy converted for address:
   copy_expression_tree, convert_for_address) is assigned the occurrence's copy (make_node
   0x33 with the type) by an action inserted before the first item (bb_iexp_an of its block
   and item), whose tree's objects are found again (item_tree, refind_item_objects) and its
   block's items rebuilt (rebuild_block_items); then each occurrence (linked at +0) takes a
   copy of the temporary's tree with its own type kept and has its item's objects found again.
   So the candidates, the occurrences, the trace (the records in that order, the temporary's
   type words at entry) and the occurrence trees after (the copies' words) give the value;
   the occurrence trees' words before are overwritten (each its candidate's expression, any)
   (inv_replace_common_subexpression_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *subexpression_candidates_replace __asm__("DAT_004b990c");
int inv_replace_common_subexpression_member(int value, const InvDriverCall *calls, int count)
{
  const unsigned int *candidate, *occurrence;
  int replaced = 0, k = 0;
  for ( candidate = subexpression_candidates_replace; candidate; candidate = (const unsigned int *)candidate[1] )
  {
    const unsigned int *tree, *first_item;
    unsigned int temporary, target, inserted;
    if ( !((const unsigned char *)candidate)[32] )
      continue;
    ++replaced;
    occurrence = (const unsigned int *)candidate[5], tree = (const unsigned int *)occurrence[4];
    if ( k < count && calls[k].kind == INV_DRIVER_MAKE_POINTER )   /* (an address-taken occurrence: the pointer's temporary) */
    {
      if ( k + 3 >= count || calls[k + 1].kind != INV_DRIVER_MAKE_TEMPORARY || calls[k + 1].a != calls[k].b || calls[k + 2].kind != INV_DRIVER_COPY_TREE
           || calls[k + 2].a != calls[k + 1].value || calls[k + 3].kind != INV_DRIVER_CONVERT_FOR_ADDRESS || calls[k + 3].a != calls[k + 2].value
           || calls[k + 3].b != calls[k].a )
        return 0;
      temporary = calls[k + 1].value, target = calls[k + 3].value, k += 4;
    }
    else
    {
      if ( k + 1 >= count || calls[k].kind != INV_DRIVER_MAKE_TEMPORARY || calls[k].c != tree[0] || calls[k].d != tree[1] || calls[k + 1].kind != INV_DRIVER_COPY_TREE
           || calls[k + 1].a != calls[k].value )
        return 0;
      temporary = calls[k].value, target = calls[k + 1].value, k += 2;
    }
    first_item = (const unsigned int *)occurrence[3];
    if ( k + 5 >= count || calls[k].kind != INV_DRIVER_COPY_TREE || calls[k].a != (unsigned int)tree || calls[k + 1].kind != INV_DRIVER_MAKE_NODE
         || calls[k + 1].a != 0x33 || calls[k + 1].b != target || calls[k + 1].c != calls[k].value || calls[k + 2].kind != INV_DRIVER_INSERT_EXPRESSION
         || calls[k + 2].a != first_item[3] || calls[k + 2].b != first_item[4] || calls[k + 2].c != calls[k + 1].value )
      return 0;
    inserted = ((const unsigned int *)calls[k + 2].value)[3];
    if ( calls[k + 3].kind != INV_DRIVER_ITEM_TREE || calls[k + 3].a != inserted || calls[k + 4].kind != INV_DRIVER_REFIND_OBJECTS || calls[k + 4].a != inserted
         || calls[k + 4].b != calls[k + 3].value || calls[k + 5].kind != INV_DRIVER_REBUILD_ITEMS || calls[k + 5].a != first_item[3] )
      return 0;
    k += 6;
    for ( ; occurrence; occurrence = (const unsigned int *)occurrence[0] )
    {
      const unsigned int *occurrence_tree = (const unsigned int *)occurrence[4], *copy;
      if ( k + 2 >= count || calls[k].kind != INV_DRIVER_COPY_TREE || calls[k].a != temporary || calls[k + 1].kind != INV_DRIVER_ITEM_TREE
           || calls[k + 1].a != occurrence[3] || calls[k + 2].kind != INV_DRIVER_REFIND_OBJECTS || calls[k + 2].a != occurrence[3]
           || calls[k + 2].b != calls[k + 1].value )
        return 0;
      copy = (const unsigned int *)calls[k].value;
      if ( memcmp(occurrence_tree + 2, copy + 2, 40) )   /* (the copy's words, its own type kept) */
        return 0;
      k += 3;
    }
  }
  return k == count && value == replaced;
}

/* ---------- the tree inverse (restored 2026-10-27 from commit fb0e928ab^: test_real_codexp calls it; the trace inverse above replaced it in batch 129) ----------

Inverse of the local subexpressions pass's replacement (0047699e; the pass 00475cc0
   runs it per block when opt_72 is set), from its code:

     for each common subexpression chosen (00476802's cost test):
       v7 = its first occurrence; t = 00455624(v7's type): a new temporary (00455682,
         named "_t_<n>", class 96), make_indirection(make_variable_node(t)); for an
         address (flag 4) the temporary is a pointer, converted for address arithmetic;
       an expression action ASSIGN(t, copy of v7) is inserted (bb_iexp_an) before the
         action of the first occurrence;
       every occurrence becomes a copy of t, retyped to the occurrence's type.

   inv_replace_common_subexpression_trees undoes it on a block's expression trees: an action
   ASSIGN(INDIRECT(VAR t), e) whose temporary t the caller names (fresh_temporary) is
   removed, and every later read of t, INDIRECT(VAR t), becomes e retyped to the read's
   type. */
/* t's subtree i into out with each read of the temporary `entry` replaced by e retyped */
static int trees_substituted(InvTree *out, const InvTree *t, int i, int entry, const InvTree *e, int *changed)
{
  const InvTreeNode *n = &t->node[i];
  int l, r, k;
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && t->node[n->left].opcode == OP_VARIABLE && t->node[n->left].value == entry )
  {
    k = inv_make_binary_folded_tree_copy_into(out, e, e->root);
    if ( k >= 0 )
      out->node[k].kind = n->kind;
    *changed = 1;
    return k;
  }
  l = n->left >= 0 ? trees_substituted(out, t, n->left, entry, e, changed) : -1;
  r = n->right >= 0 ? trees_substituted(out, t, n->right, entry, e, changed) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

/* the temporary an action ASSIGN(INDIRECT(VAR t), e) defines (0 if none) */
static int trees_temporary_definition(const InvTree *t, InvTree *e)
{
  const InvTreeNode *n = &t->node[t->root];
  if ( n->opcode != OP_ASSIGN || n->left < 0 || n->right < 0 )
    return 0;
  if ( t->node[n->left].opcode != OP_INDIRECT || t->node[n->left].left < 0 || t->node[t->node[n->left].left].opcode != OP_VARIABLE )
    return 0;
  inv_make_binary_folded_subtree(t, n->right, e);
  return t->node[t->node[n->left].left].value;
}

/* (the inverse above on the trees: ids, when given, move with their trees.  O(trees^2 x nodes)) */
int inv_replace_common_subexpression_trees(InvTree *trees, int *ids, int count, int (*fresh_temporary)(int entry))
{
  int k, j, m = 0;
  for ( k = 0; k < count; ++k )
  {
    InvTree e;
    int entry = trees_temporary_definition(&trees[k], &e);
    if ( entry && fresh_temporary(entry) )
    {
      for ( j = k + 1; j < count; ++j )
      {
        InvTree s;
        int changed = 0;
        s.count = 0;
        s.root = trees_substituted(&s, &trees[j], trees[j].root, entry, &e, &changed);
        if ( changed && s.root >= 0 )
          trees[j] = s;
      }
      continue;          /* the inserted action: removed */
    }
    if ( ids )
      ids[m] = ids[k];   /* (each tree's number moved with it) */
    trees[m++] = trees[k];
  }
  return m;
}

/* (the reads of the temporary `entry` below node i.  O(nodes)) */
static int temporary_reads(const InvTree *t, int i, int entry)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  return (n->opcode == OP_INDIRECT && n->left >= 0 && t->node[n->left].opcode == OP_VARIABLE && t->node[n->left].value == entry)
         + temporary_reads(t, n->left, entry) + temporary_reads(t, n->right, entry);
}

static const InvTree *generate_trees;
static int generate_count;
/* (an anonymous temporary the generation's trees read twice or more.  O(trees x nodes)) */
static int repeated_temporary(int entry)
{
  int j, reads = 0;
  for ( j = 0; j < generate_count && reads < 2; ++j )
  {
    const InvTree *t = &generate_trees[j];
    const InvTreeNode *a = t->root >= 0 ? &t->node[t->root] : 0;
    int defines = a && a->opcode == OP_ASSIGN && a->left >= 0 && t->node[a->left].opcode == OP_INDIRECT && t->node[a->left].left >= 0
                  && t->node[t->node[a->left].left].opcode == OP_VARIABLE && t->node[t->node[a->left].left].value == entry;
    reads += temporary_reads(t, defines ? a->right : t->root, entry);   /* (its assignment's target no read) */
  }
  return (entry & 0xff000000) == INV_TEMPORARY && reads >= 2;
}
/* The generating direction (the decompiler, Phase 12 task 12): a segment's chosen trees, the temporaries the core's
   homes named (inv_repl_auto: an assignment to a register no variable holds, INV_TEMPORARY, a new one at each).  A
   common subexpression's temporary (make_temporary 00455624, its register the allocator's like a variable's) is
   assigned a copy of the expression (no call: a call's value saved is remove_sides 00457e30's, inv_remove_sides_merge)
   and read at each occurrence, two at least (local_subexpressions 00475cc0 notes an expression seen again in the
   block), the occurrences the block's: so a temporary of a non-call value read twice or more by the later trees is
   one, its value put back at each read and its assignment dropped (inv_replace_common_subexpression_trees).  Traced:
   the original compiler trace analysis/phase12/traces/expression-temporary-v1.txt (the recorded example:
   `(unsigned long)add | 0xAAA` in A4, read by three statements).  The trees' new count.  O(trees^2 x nodes) */
int inv_replace_common_subexpression_generate(InvTree *trees, int *ids, int count)
{
  int k;
  if ( inv_rules_off("common_subexpression_merge") )
    return count;
  for ( k = 0; k < count; ++k )
    if ( inv_remove_sides_value(&trees[k]) )
      return count;   /* (a call's value saved: remove_sides' temporaries first, inv_remove_sides_merge) */
  generate_trees = trees, generate_count = count;
  return inv_replace_common_subexpression_trees(trees, ids, count, repeated_temporary);
}
