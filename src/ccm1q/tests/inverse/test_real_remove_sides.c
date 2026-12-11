/* inv_remove_sides_merge on the real conditions of a compilation (the generating direction, Phase 12 task 12).

   The truth: bb_ebcc 00408da0 on a condition (its lines 85-87): remove_sides 00457e30 (flag 4) leaves a call of a
   memory result type as a COMMA (49) of its assignment to a temporary and the temporary, and hoist_comma_effects
   004593cb (flag 4) adds the COMMA's head to the block (bb_aen_blk 00407e21) and gives the condition reading the
   temporary, the branch's exit tree (+0x30 of the block bb_ebcc returns).  The wrappers take the condition's tree
   before bb_ebcc (inv_inst_tree_of_node with exact types, below the logical nots), the trees bb_aen_blk receives
   inside it, in order, and the exit tree after; the temporaries make_temporary 00455624 made (its VARIABLE nodes' symbols) become
   anonymous ones (INV_TEMPORARY | k), as inv_repl_auto reads an unhomed frame slot.  A condition with a head in
   remove_sides' value form (inv_remove_sides_value) must come back, merged (inv_remove_sides_merge over the heads and
   the condition), to one tree, the tree before; any other result is wrong (exit 1).  Others are counted.
   With the input's `@expect cse_generate <n>`: local_subexpressions 00475cc0 (replace_common_subexpression 0047699e) on
   each block, its expression actions' trees before and after, the temporaries anonymous; a changed block's trees after,
   through inv_replace_common_subexpression_generate (the core's segment merge), must be the trees before; at least n.
   Usage: test_real_remove_sides OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl remove_sides_real(InvNode *tree, InvNode **side_effects, int parent_opcode, int assigned_slot) __asm__("FUN_00457e30_real");
extern InvNode *__cdecl make_temporary_real(void *type_header) __asm__("FUN_00455624_real");
extern int __cdecl bb_ebcc_real(InvNode *condition) __asm__("FUN_00408da0_real");
extern void *__cdecl bb_aen_blk_real(int block, int tree, int flags) __asm__("FUN_00407e21_real");
extern int __cdecl local_subexpressions_real(void *first_block) __asm__("FUN_00475cc0_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
char *getenv(const char *name);

#define SIDES_TEMPORARIES 256
static unsigned int temporary_symbol[SIDES_TEMPORARIES];
static int temporaries, depth, conditions, with_values, merged, wrong, collecting;
static InvTree before;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* make_temporary (INDIRECT(VARIABLE) of a new temporary: make_indirection of make_variable_node): its symbol
   recorded.  O(1) besides the call */
InvNode *__cdecl make_temporary_wrapper(void *type_header) __asm__("FUN_00455624");
InvNode *__cdecl make_temporary_wrapper(void *type_header)
{
  InvNode *n = make_temporary_real(type_header);
  if ( n && n->left_1c && temporaries < SIDES_TEMPORARIES )
    temporary_symbol[temporaries++] = ((const InvNode *)n->left_1c)->left_1c;   /* (its INDIRECT(VARIABLE)'s symbol) */
  return n;
}

/* a node as a tree (below its logical nots: bb_ebcc's "!c", the converter's opcode 18 none), the recorded
   temporaries' variables anonymous.  1, else 0.  O(nodes x temporaries) */
static int as_tree(InvNode *n, InvTree *t)
{
  int index, reason, k, j;
  inv_inst_tree_of_node_exact_types = 1;   /* (comparisons too: the converter's exact types) */
  while ( n && n->opcode_0a == 18 )
    n = (InvNode *)n->left_1c;
  if ( !n )
    return 0;
  t->count = 0;
  if ( !inv_inst_tree_of_node(n, t, &index, &reason) )
    return 0;
  t->root = index;
  for ( k = 0; k < t->count; ++k )
    for ( j = 0; t->node[k].opcode == OP_VARIABLE && j < temporaries; ++j )
      if ( (unsigned int)t->node[k].value == temporary_symbol[j] )
        t->node[k].value = INV_TEMPORARY | j;
  return 1;
}

static InvTree trees[16];
static int heads;

/* bb_aen_blk: an action bb_ebcc adds, taken while collecting.  O(the tree) */
void *__cdecl bb_aen_blk_wrapper(int block, int tree, int flags) __asm__("FUN_00407e21");
void *__cdecl bb_aen_blk_wrapper(int block, int tree, int flags)
{
  if ( collecting && heads < 15 && tree && !as_tree((InvNode *)tree, &trees[heads++]) )
    collecting = 0, heads = 0;   /* (an action outside the converter: the condition not checked) */
  return bb_aen_blk_real(block, tree, flags);
}

/* bb_ebcc on a condition (the outermost; not a COMMA's or a conditional's, which it splits itself): the tree before,
   the actions it adds, the exit tree after, merged back.  O(the trees) */
int __cdecl bb_ebcc_wrapper(InvNode *condition) __asm__("FUN_00408da0");
int __cdecl bb_ebcc_wrapper(InvNode *condition)
{
  InvNode *n = condition;
  int r, k, values = 0, check;
  char a[2000], b[2000], row[4200];
  while ( n && n->opcode_0a == 18 )
    n = (InvNode *)n->left_1c;
  check = depth == 0 && n && n->opcode_0a != OP_COMMA && n->opcode_0a != OP_COMMA_VALUE && n->opcode_0a != 96 && n->opcode_0a != 97
          && as_tree(condition, &before);
  collecting = check, heads = 0, ++depth;
  r = bb_ebcc_real(condition);
  --depth;
  check = check && collecting && r;
  collecting = 0;
  if ( !check )
    return r;
  ++conditions;
  for ( k = 0; k < heads; ++k )
    values += inv_remove_sides_value(&trees[k]);
  if ( !values || heads > 14 || !as_tree(*(InvNode **)(r + 48), &trees[heads]) )
    return r;
  ++with_values;
  k = inv_remove_sides_merge(trees, 0, heads + 1);
  inv_inst_tree_text(&before, before.root, a, sizeof(a));
  if ( k == 1 )
    inv_inst_tree_text(&trees[0], trees[0].root, b, sizeof(b));
  else
    b[0] = 0;
  if ( k == 1 && !strcmp(a, b) )
    ++merged;
  else
    ++wrong, snprintf(row, sizeof(row), "condition %d: %d trees after the merge\n  before %s\n  merged %s\n", conditions, k, a, b), say(row);
  return r;
}

#define CSE_TREES 256
static int wanted_cse = -1, cse_blocks, cse_recovered, cse_wrong;
/* (a block's expression actions, kinds 1-3, as trees, the temporaries anonymous; -1 one unreadable.  O(actions x nodes)) */
static int block_trees(void *block, InvTree *out, int max)
{
  int n = 0;
  char *a;
  for ( a = *(char **)((char *)block + 0x10); a && n < max; a = *(char **)a )
  {
    int kind = (unsigned char)a[0x15];
    InvNode *node = *(InvNode **)(a + 0x18);
    if ( kind < 1 || kind > 3 || !node )
      continue;
    if ( !as_tree(node, &out[n]) )
      return -1;
    ++n;
  }
  return n;
}
int __cdecl local_subexpressions_wrapper(void *first_block) __asm__("FUN_00475cc0");
/* local_subexpressions: each block's expression actions as trees before and after the pass, a changed block's after
   trees merged back (inv_replace_common_subexpression_generate) against the before ones.  O(blocks x trees^2 x nodes) */
int __cdecl local_subexpressions_wrapper(void *first_block)
{
  static InvTree all[1024], after[CSE_TREES];
  static int counts[256], starts[256];
  static char a[2000], b[2000], row[4200];
  char *block;
  int nb = 0, used = 0, r, k, q;
  if ( wanted_cse < 0 )
    return local_subexpressions_real(first_block);
  for ( block = first_block; block && nb < 256; block = *(char **)block, ++nb )
  {
    starts[nb] = used;
    counts[nb] = block_trees(block, all + used, 1024 - used < CSE_TREES ? 1024 - used : CSE_TREES);
    used += counts[nb] > 0 ? counts[nb] : 0;
  }
  r = local_subexpressions_real(first_block);
  for ( block = first_block, k = 0; block && k < nb; block = *(char **)block, ++k )
  {
    int n = block_trees(block, after, CSE_TREES), m, same;
    if ( counts[k] < 0 || n < 0 || n == counts[k] )
      continue;   /* (unreadable, or no assignment inserted: unchanged) */
    ++cse_blocks;
    m = inv_replace_common_subexpression_generate(after, 0, n);
    same = m == counts[k];
    for ( q = 0; same && q < m; ++q )
    {
      inv_inst_tree_text(&all[starts[k] + q], all[starts[k] + q].root, a, sizeof(a));
      inv_inst_tree_text(&after[q], after[q].root, b, sizeof(b));
      same = !strcmp(a, b);
    }
    if ( same )
      ++cse_recovered;
    else
      ++cse_wrong, snprintf(row, sizeof(row), "CSE block %d: %d trees before, %d merged\n", k, counts[k], m), say(row);
  }
  return r;
}

/* the counts at the compiler's exit.  O(1) */
/* a spill taken back (`@expect spill_merge <n>`): crunch's ccm_spill_all_temporaries 004211db stores the operand of a
   commutative operation crunched first (its left) to a frame slot before the other operand's call, inst reading the slot
   as the operation's other operand; the core's emissions end at the store (split_calls_spill_store) and read the slot as
   an anonymous temporary.  For a statement's front tree (codexp's) with such an operation (a call on both sides), the
   two trees the core has (ASSIGN(temporary, left); the statement with op(right, temporary)) must merge back
   (inv_remove_sides_merge: inv_ccm_spill_all_temporaries_value, _order) to the statement's tree; at least n.  O(nodes) */
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
static int wanted_spill = -1, spills, spills_merged;
static int has_call_rs(const InvTree *t, int i)
{
  return i >= 0 && (t->node[i].opcode == OP_CALL || t->node[i].opcode == OP_ARGUMENT_SEQUENCE || has_call_rs(t, t->node[i].left)
                    || has_call_rs(t, t->node[i].right));
}
/* (the first commutative operation below i with a call on both sides: its index, -1 none.  O(nodes)) */
static int spilled_operation(const InvTree *t, int i)
{
  const InvTreeNode *x;
  int k;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  if ( (x->opcode == OP_ADD || x->opcode == OP_MUL) && has_call_rs(t, x->left) && has_call_rs(t, x->right) )
    return i;
  return (k = spilled_operation(t, x->left)) >= 0 ? k : spilled_operation(t, x->right);
}
/* (t's subtree k copied into out, the operation at i as op(its right, the temporary's read).  O(nodes)) */
static int with_temporary(InvTree *out, const InvTree *t, int k, int i, int temporary)
{
  const InvTreeNode *x;
  int l, r, n;
  if ( k < 0 )
    return -1;
  x = &t->node[k];
  if ( k == i )
  {
    int v = inv_inst_tree_add(out, OP_VARIABLE, t->node[x->left].kind, temporary, -1, -1), read;
    if ( v < 0 || (read = inv_inst_tree_add(out, OP_INDIRECT, t->node[x->left].kind, 0, v, -1)) < 0
         || (r = inv_make_binary_folded_tree_copy_into(out, t, x->right)) < 0 )
      return -1;
    return inv_inst_tree_add(out, x->opcode, x->kind, x->value, r, read);
  }
  l = x->left >= 0 ? with_temporary(out, t, x->left, i, temporary) : -1;
  r = x->right >= 0 ? with_temporary(out, t, x->right, i, temporary) : -1;
  if ( (x->left >= 0 && l < 0) || (x->right >= 0 && r < 0) )
    return -1;
  if ( (n = inv_inst_tree_add(out, x->opcode, x->kind, x->value, l, r)) >= 0 )
    out->node[n].flags = x->flags, out->node[n].value2 = x->value2, out->node[n].converted = x->converted;
  return n;
}
/* a local's constant assignment inside an expression (`@expect nested_constant <n>`): `*p = checksum = 0x53` reaches
   remove_sides 00457e30 as ASSIGN(*p, CONVERT(ASSIGN(INDIRECT(VAR checksum), 0x53))); remove_sides gives the inner
   assignment's foldable value to the outer (codexp's `*p = (short) (char) 0x53`, crunch reusing the local's register,
   find_reused_register 00484db6: MOVE.B D6,D0), and the core's two trees from the code are the local's assignment and
   the statement reading the local; they must merge back (inv_remove_sides_merge: nested_constant) to the tree before
   remove_sides; at least n.  O(nodes) */
static int wanted_nested = -1, nesteds, nesteds_merged;
/* (the first ASSIGN(INDIRECT(VAR v), CONST) below the root: its index, -1 none.  O(nodes)) */
static int nested_store(const InvTree *t, int i, int root)
{
  const InvTreeNode *x;
  int k;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  if ( i != root && x->opcode == OP_ASSIGN && x->left >= 0 && x->right >= 0 && t->node[x->left].opcode == OP_INDIRECT
       && t->node[x->left].left >= 0 && t->node[t->node[x->left].left].opcode == OP_VARIABLE && t->node[x->right].opcode == OP_CONST
       && !(t->node[x->right].flags & 8) )
    return i;
  return (k = nested_store(t, x->left, root)) >= 0 ? k : nested_store(t, x->right, root);
}
/* (t's subtree k into out, its node `cut` replaced by the node `read`'s copy.  O(nodes)) */
static int with_read(InvTree *out, const InvTree *t, int k, int cut, int read)
{
  const InvTreeNode *x;
  int l, r, n;
  if ( k < 0 )
    return -1;
  if ( k == cut )
    return inv_make_binary_folded_tree_copy_into(out, t, read);
  x = &t->node[k];
  l = x->left >= 0 ? with_read(out, t, x->left, cut, read) : -1;
  r = x->right >= 0 ? with_read(out, t, x->right, cut, read) : -1;
  if ( (x->left >= 0 && l < 0) || (x->right >= 0 && r < 0) )
    return -1;
  if ( (n = inv_inst_tree_add(out, x->opcode, x->kind, x->value, l, r)) >= 0 )
    out->node[n].flags = x->flags, out->node[n].value2 = x->value2, out->node[n].converted = x->converted;
  return n;
}
/* (the statement's tree before remove_sides split at its nested store and merged back, the verdict counted.
   O(nodes)) */
static void nested_check(const InvTree *truth)
{
  static InvTree split[2];
  static char a[2000], b[2000], row[4200];
  int i = nested_store(truth, truth->root, truth->root), k;
  if ( i < 0 )
    return;
  split[0].count = split[1].count = 0;
  if ( (split[0].root = inv_make_binary_folded_tree_copy_into(&split[0], truth, i)) < 0
       || (split[1].root = with_read(&split[1], truth, truth->root, i, truth->node[i].left)) < 0 )
    return;
  ++nesteds;
  k = inv_remove_sides_merge(split, 0, 2);
  inv_inst_tree_text(truth, truth->root, a, sizeof(a));
  if ( k == 1 )
    inv_inst_tree_text(&split[0], split[0].root, b, sizeof(b));
  else
    b[0] = 0;
  if ( k == 1 && !strcmp(a, b) )
    ++nesteds_merged;
  else
    ++wrong, snprintf(row, sizeof(row), "nested %d: %d trees after the merge\n  before %s\n  merged %s\n", nesteds, k, a, b), say(row);
}
/* a loop test's assignment inside its condition (`@expect nested_assignment <n>`): `while (i < (temp = XSize * YSize))`
   reaches remove_sides 00457e30 as LT(i, ASSIGN(INDIRECT(VAR temp), MUL)), which hoists the assignment before the
   condition and reads temp (00457e30_remove_sides.c 424-430); the core's trees are the assignment and the condition
   reading the variable, taken back by inv_remove_sides_nested_assignment to the tree before remove_sides; at least n.
   O(nodes) */
static int wanted_assigned = -1, assigneds, assigneds_merged;
/* (the first ASSIGN(INDIRECT(VAR v), e) below the root, e no constant: its index, -1 none.  O(nodes)) */
static int assigned_store(const InvTree *t, int i, int root)
{
  const InvTreeNode *x;
  int k;
  if ( i < 0 )
    return -1;
  x = &t->node[i];
  if ( i != root && x->opcode == OP_ASSIGN && x->left >= 0 && x->right >= 0 && t->node[x->left].opcode == OP_INDIRECT
       && t->node[x->left].left >= 0 && t->node[t->node[x->left].left].opcode == OP_VARIABLE && t->node[x->right].opcode != OP_CONST )
    return i;
  return (k = assigned_store(t, x->left, root)) >= 0 ? k : assigned_store(t, x->right, root);
}
/* (the condition's tree before remove_sides split at its assignment and taken back, the verdict counted.  O(nodes)) */
static void assigned_check(const InvTree *truth)
{
  static InvTree split[2], back;
  static char a[2000], b[2000], row[4200];
  int i = assigned_store(truth, truth->root, truth->root), k;
  if ( i < 0 )
    return;
  split[0].count = split[1].count = 0;
  if ( (split[0].root = inv_make_binary_folded_tree_copy_into(&split[0], truth, i)) < 0
       || (split[1].root = with_read(&split[1], truth, truth->root, i, truth->node[i].left)) < 0 )
    return;
  ++assigneds;
  k = inv_remove_sides_nested_assignment(&split[0], &split[1], &back);
  inv_inst_tree_text(truth, truth->root, a, sizeof(a));
  if ( k == 1 )
    inv_inst_tree_text(&back, back.root, b, sizeof(b));
  else
    b[0] = 0;
  if ( k == 1 && !strcmp(a, b) )
    ++assigneds_merged;
  else
    ++wrong, snprintf(row, sizeof(row), "assigned %d: %d\n  before %s\n  taken back %s\n", assigneds, k, a, b), say(row);
}
/* remove_sides at a statement's tree (its own recursion unseen): the tree before checked.  O(nodes) besides the call */
int __cdecl remove_sides_wrapper(InvNode *tree, InvNode **side_effects, int parent_opcode, int assigned_slot) __asm__("FUN_00457e30");
int __cdecl remove_sides_wrapper(InvNode *tree, InvNode **side_effects, int parent_opcode, int assigned_slot)
{
  static InvTree truth;
  if ( wanted_nested >= 0 && tree && as_tree(tree, &truth) )
    nested_check(&truth);
  if ( wanted_assigned >= 0 && tree && as_tree(tree, &truth) )
    assigned_check(&truth);
  return remove_sides_real(tree, side_effects, parent_opcode, assigned_slot);
}
/* (codexp on a statement: its tree split at the spilled operation and merged back.  O(nodes) besides the call) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  static InvTree truth, split[2];
  int i;
  if ( wanted_spill >= 0 && node && as_tree(node, &truth) && (i = spilled_operation(&truth, truth.root)) >= 0 )
  {
    const int temporary = INV_TEMPORARY | 99;
    static char a[2000], b[2000], row[4200];
    int v, read, x, k;
    split[0].count = split[1].count = 0;
    if ( (v = inv_inst_tree_add(&split[0], OP_VARIABLE, truth.node[truth.node[i].left].kind, temporary, -1, -1)) >= 0
         && (read = inv_inst_tree_add(&split[0], OP_INDIRECT, truth.node[truth.node[i].left].kind, 0, v, -1)) >= 0
         && (x = inv_make_binary_folded_tree_copy_into(&split[0], &truth, truth.node[i].left)) >= 0
         && (split[0].root = inv_inst_tree_add(&split[0], OP_ASSIGN, truth.node[truth.node[i].left].kind, 0, read, x)) >= 0
         && (split[1].root = with_temporary(&split[1], &truth, truth.root, i, temporary)) >= 0 )
    {
      ++spills;
      k = inv_remove_sides_merge(split, 0, 2);
      inv_inst_tree_text(&truth, truth.root, a, sizeof(a));
      if ( k == 1 )
        inv_inst_tree_text(&split[0], split[0].root, b, sizeof(b));
      else
        b[0] = 0;
      if ( k == 1 && !strcmp(a, b) )
        ++spills_merged;
      else
        ++wrong, snprintf(row, sizeof(row), "spill %d: %d trees after the merge\n  before %s\n  merged %s\n", spills, k, a, b), say(row);
    }
  }
  return codexp_real(rule, node);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[200];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "remove_sides: %d conditions, %d with a call's value in a temporary, %d merged back, %d wrong\n", conditions, with_values,
           merged, wrong);
  say(text);
  if ( wanted_cse >= 0 )
  {
    snprintf(text, sizeof(text), "common subexpressions: %d blocks changed, %d merged back, %d wrong\n", cse_blocks, cse_recovered, cse_wrong);
    say(text);
  }
  if ( wanted_spill >= 0 )
  {
    snprintf(text, sizeof(text), "spills: %d statements, %d merged back\n", spills, spills_merged);
    say(text);
  }
  if ( wanted_nested >= 0 )
  {
    snprintf(text, sizeof(text), "nested constants: %d statements, %d merged back\n", nesteds, nesteds_merged);
    say(text);
  }
  if ( wanted_assigned >= 0 )
  {
    snprintf(text, sizeof(text), "nested assignments: %d statements, %d taken back\n", assigneds, assigneds_merged);
    say(text);
  }
  if ( wrong || cse_wrong || (wanted_cse >= 0 && cse_recovered < wanted_cse) || (wanted_spill >= 0 && spills_merged < wanted_spill)
       || (wanted_nested >= 0 && nesteds_merged < wanted_nested) || (wanted_assigned >= 0 && assigneds_merged < wanted_assigned) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  on_exit(report, 0);
  {
    /* (the input's `@expect cse_generate <n>`) */
    static char line[512];
    FILE *f = fopen(argv[2], "r");
    const char *at;
    while ( f && fgets(line, sizeof(line), f) )
      if ( (at = strstr(line, "@expect cse_generate ")) )
        wanted_cse = (int)strtol(at + 21, 0, 10);
      else if ( (at = strstr(line, "@expect spill_merge ")) )
        wanted_spill = (int)strtol(at + 20, 0, 10);
      else if ( (at = strstr(line, "@expect nested_constant ")) )
        wanted_nested = (int)strtol(at + 24, 0, 10);
      else if ( (at = strstr(line, "@expect nested_assignment ")) )
        wanted_assigned = (int)strtol(at + 26, 0, 10);
    if ( f )
      fclose(f);
  }
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
