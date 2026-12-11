/* Inverse of split_calls (00459663) for the argument sequences, from its code:

     0045a397 on each expression action (and a block's exit tree): 0045a44b finds an
       argument sequence (ARGUMENT_SEQUENCE 48) to split; 0045a685 turns its arguments'
       list into statements before the action, in the list's order (the left subtree
       first: bcall's 0040c4c5 stored each 50 node's children swapped, so the last
       argument comes first), each PUSH (33) through 0045a397 itself (its own calls first)
       and inserted by bb_iexp_an (with svstk push/pop actions around: no trees); the
       sequence node becomes CALL 31 with the callee at +0x1c and still at +0x20 (the
       trees mark it: value2 1), its +0x24 (the argument bytes) kept.

   inv_split_calls merges them back on a block's expression trees: for each split CALL
   (in order, so an argument's own call is merged before the argument), the PUSH
   statements right before its action whose bytes (the pushed type's size, rounded to
   the stack alignment: 004345e8 for an argument already promoted) add up to the call's
   bytes become the right-nested list (50 p1 (50 p2 ... pk)) in statement order, each 50
   node typed like its left child, and the CALL the ARGUMENT_SEQUENCE(list, callee).
   (The comma and conditional splits of 00459c2d are not inverted yet.) */
#include "ccm1q_raw.h"
#include "inverse.h"
char *getenv(const char *name);

extern int stack_alignment __asm__("DAT_004bc810");
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
int write(int fd, const void *buffer, unsigned int size);
int inv_split_debug;
static int strlen_local(const char *t)
{
  int n = 0;
  while ( t[n] )
    ++n;
  return n;
}
extern int __cdecl backend_type_size_bytes(const InvType *type) __asm__("FUN_004866cd");

static int push_bytes(const InvTree *t)
{
  const InvTreeNode *n = &t->node[t->root];
  int bytes = backend_type_size_bytes(inv_inst_kind_type(n->kind)), a = stack_alignment > 0 ? stack_alignment : 1;
  return (bytes + a - 1) / a * a;
}

/* the first split CALL in t (value2 1): its index, or -1 */
static int split_call(const InvTree *t, int i)
{
  const InvTreeNode *n;
  int k;
  if ( i < 0 )
    return -1;
  n = &t->node[i];
  if ( n->opcode == OP_CALL && n->value2 == 1 )
    return i;
  if ( (k = split_call(t, n->left)) >= 0 )
    return k;
  return split_call(t, n->right);
}

/* t's subtree i into out, the node `call` replaced by the sequence over the pushes; the argument list then the head of a
   COMMA per effect, the effects its tails in order (remove_sides 00457e30's argument effects, split_argument_sequence
   0045a685's case 49: the head's pushes first, the tail a statement after them; traced: the front end's own tree at
   split_calls' entry, test_real_read_kinds.c's probe, `(48 (49 (50 ... pushes) (52 Y 1)) callee)`).  O(nodes) */
static int rebuilt(InvTree *out, const InvTree *t, int i, int call, const InvTree *pushes, int np, const InvTree *effects, int ne)
{
  const InvTreeNode *n = &t->node[i];
  int l, r;
  if ( i == call )
  {
    int list = -1, k, callee = inv_make_binary_folded_tree_copy_into(out, t, n->left);
    for ( k = np - 1; k >= 0; --k )
    {
      int p = inv_make_binary_folded_tree_copy_into(out, &pushes[k], pushes[k].root);
      if ( p < 0 )
        return -1;
      list = list < 0 ? p : inv_inst_tree_add(out, 50, out->node[p].kind, 0, p, list);
    }
    for ( k = 0; k < ne && list >= 0; ++k )
    {
      int e = inv_make_binary_folded_tree_copy_into(out, &effects[k], effects[k].root);
      list = e < 0 ? -1 : inv_inst_tree_add(out, OP_COMMA, out->node[e].kind, 0, list, e);
    }
    if ( callee < 0 || list < 0 )
      return -1;
    k = inv_inst_tree_add(out, OP_ARGUMENT_SEQUENCE, n->kind, n->value, list, callee);
    if ( k >= 0 )
      out->node[k].flags = n->flags;
    return k;
  }
  l = n->left >= 0 ? rebuilt(out, t, n->left, call, pushes, np, effects, ne) : -1;
  r = n->right >= 0 ? rebuilt(out, t, n->right, call, pushes, np, effects, ne) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

/* an argument's pending effect left before its call: remove_sides 00457e30 moves a postfix increment's effect
   (make_increment's v += 1, the node's +0x10) into the effects slot, the argument list's effects its COMMA tail
   ((48 (49 list effect) callee) at split_calls' entry), and split_argument_sequence 0045a685 splits the head's pushes
   first, the tail a statement after them (traced: the original compiler trace arg-postinc-v1.txt: PEA 1 ; ADDQ.W #1,D6 ; BSR).  A
   variable's (or register's) increment by a constant: 1.  O(1) */
static int hoisted_effect(const InvTree *t)
{
  const InvTreeNode *n = t->root >= 0 ? &t->node[t->root] : 0, *l, *r;
  if ( !n || (n->opcode != OP_ADD_ASSIGN && n->opcode != OP_SUB_ASSIGN) || n->left < 0 || n->right < 0 || inv_rules_off("split_calls_hoisted_effect") )
    return 0;
  l = &t->node[n->left], r = &t->node[n->right];
  return r->opcode == OP_CONST && !(r->flags & 8)
         && (l->opcode == OP_REG || (l->opcode == OP_INDIRECT && l->left >= 0 && t->node[l->left].opcode == OP_VARIABLE));
}

/* ids (or 0): each tree's statement number, moved with the trees; a merged statement (at its first push, the gap
   closed) takes its call's number, the source statement the call ends (split_calls put the pushes before that
   statement's action).  The effects between the pushes and the call (hoisted_effect) the argument list's COMMA tails, as
   remove_sides left them (rebuilt).  O(count^2 * nodes) at worst, as before: one shift per
   merge. */
int inv_split_calls_ids(InvTree *trees, int *ids, int count)
{
  int i = 0;
  while ( i < count )
  {
    int call = trees[i].root >= 0 ? split_call(&trees[i], trees[i].root) : -1, bytes, first, j, effects = 0, attempt, unknown = 0;
    InvTree merged;
    if ( call < 0 )
    {
      ++i;
      continue;
    }
    bytes = trees[i].node[call].value;
    while ( i - effects > 0 && hoisted_effect(&trees[i - effects - 1]) )
      ++effects;
    for ( attempt = 0, j = -1; attempt < 2 && j != bytes; ++attempt )
    {
      unknown = 0;
      if ( attempt )
        effects = 0;   /* (not an argument's effects: the pushes right before the call) */
      for ( first = i - effects, j = 0; first > 0 && j < bytes; )
      {
        if ( trees[first - 1].root < 0 )
        {
          /* a push outside the model (its size unknown): the merged statement is outside
             the model too */
          --first;
          unknown = 1;
          continue;
        }
        if ( trees[first - 1].node[trees[first - 1].root].opcode != OP_PUSH )
          break;
        j += push_bytes(&trees[--first]);
      }
      if ( unknown && j < bytes )
        break;
    }
    if ( unknown && j < bytes )
    {
      /* (a push outside the model, its size unknown: the merged statement outside the model too) */
      trees[first].count = 0;
      trees[first].root = -1;
      if ( ids )
        ids[first] = ids[i];
      for ( j = first + 1; j + (i - first) < count; ++j )
      {
        trees[j] = trees[j + (i - first)];
        if ( ids )
          ids[j] = ids[j + (i - first)];
      }
      count -= i - first;
      i = first + 1;
      continue;
    }
    if ( j != bytes && inv_split_debug )
    {
      char text[1200];
      int q;
      lib_sprintf(text, "split call: %d bytes, the pushes before give %d:", bytes, j);
      write(2, text, strlen_local(text));
      for ( q = i - 1; q >= 0 && q >= i - 4; --q )
      {
        lib_sprintf(text, " [%d bytes] ", trees[q].node[trees[q].root].opcode == OP_PUSH ? push_bytes(&trees[q]) : -1);
        write(2, text, strlen_local(text));
        inv_inst_tree_text(&trees[q], trees[q].root, text, 1000);
        write(2, text, strlen_local(text));
      }
      inv_inst_tree_text(&trees[i], trees[i].root, text, 1000);
      write(2, " || ", 4);
      write(2, text, strlen_local(text));
      write(2, "\n", 1);
    }
    if ( j != bytes )
    {
      /* not the pushes of this call: leave it (marked) */
      trees[i].node[call].value2 = 0;
      continue;
    }
    merged.count = 0;
    merged.root = rebuilt(&merged, &trees[i], trees[i].root, call, &trees[first], i - effects - first, &trees[i - effects], effects);
    if ( merged.root < 0 )
      merged.count = 0;    /* the merged tree is over INV_TREE_NODES: outside the model (root -1) */
    trees[first] = merged;
    if ( ids )
      ids[first] = ids[i];
    for ( j = first + 1; j + (i - first) < count; ++j )
    {
      trees[j] = trees[j + (i - first)];
      if ( ids )
        ids[j] = ids[j + (i - first)];
    }
    count -= i - first;
    i = merged.root < 0 ? first + 1 : first;   /* (the merged action may hold another split call) */
  }
  return count;
}

int inv_split_calls(InvTree *trees, int count)
{
  return inv_split_calls_ids(trees, 0, count);
}

/* the same on a chain: per expression action with a split CALL (in order), the PUSH
   actions before it in its block (over the svstk push/pop actions 26/27 around each)
   whose bytes add up to the call's merged into it; the pushes and their 26/27 go.
   O(actions x nodes) */
int inv_split_calls_chain(InvChain *c)
{
  InvFlow *f = &c->flow;
  static InvTree pushes[64], merged;
  int k, n = 0;
  for ( k = 0; k < f->nitems; ++k )
  {
    InvFlowItem *x = &f->item[k];
    InvTree *t;
    int call, bytes, j = 0, first = k, q, np = 0, unknown = 0;
    if ( x->kind != INV_IT_EXPR || x->tree < 0 )
      continue;
    t = &c->tree[x->tree];
    if ( t->root < 0 || (call = split_call(t, t->root)) < 0 )
      continue;
    bytes = t->node[call].value;
    for ( q = k - 1; q >= 0 && f->item[q].block == x->block && j < bytes; --q )
    {
      const InvFlowItem *p = &f->item[q];
      const InvTree *pt;
      if ( p->kind == INV_IT_ACTION && (p->value == 26 || p->value == 27) )
        continue;
      if ( p->kind != INV_IT_EXPR )
        break;
      pt = p->tree >= 0 ? &c->tree[p->tree] : 0;
      if ( !pt || pt->root < 0 )
        unknown = 1;      /* a push outside the model (its size unknown) */
      else if ( pt->node[pt->root].opcode != OP_PUSH )
        break;
      else
        j += push_bytes(pt);
      first = q;
      if ( np < 64 )
        pushes[np++] = pt ? *pt : merged;
    }
    if ( first > 0 && f->item[first - 1].block == x->block && f->item[first - 1].kind == INV_IT_ACTION && f->item[first - 1].value == 26 )
      --first;
    if ( unknown && j < bytes )
      merged.count = 0, merged.root = -1;
    else if ( j != bytes || np >= 64 )
    {
      t->node[call].value2 = 0;   /* not the pushes of this call: leave it (marked) */
      continue;
    }
    else
    {
      /* the pushes in statement order */
      for ( q = 0; q < np / 2; ++q )
        merged = pushes[q], pushes[q] = pushes[np - 1 - q], pushes[np - 1 - q] = merged;
      merged.count = 0;
      merged.root = rebuilt(&merged, t, t->root, call, pushes, np, 0, 0);
      if ( merged.root < 0 )
        merged.count = 0;    /* over INV_TREE_NODES: outside the model */
    }
    *t = merged;
    if ( merged.root < 0 )
      x->tree = -2;
    for ( q = first; q < k; ++q )
      inv_chain_remove(c, first);
    k = first - (merged.root >= 0 ? 1 : 0);   /* (the merged action may hold another split call) */
    ++n;
  }
  return n;
}

/* The trace inverse of split_calls (the layered inversion), from its code: over the blocks
   (+0 the next, +0x10 the first action) and their actions (+0 the next): each expression
   action (kind 1, +0x15) and each conditional, return or switch exit (block +0x24 3, 4, 5)
   of a block's end action (kind 0x17) has its conditional values split
   (split_conditional_values into the walked block, the block after it the walk's; the result
   copied over the tree); kinds 2 and 3 and other exit kinds internal errors; then, while
   calls were split, the marked ones (+0x14 bit 4) split again (unmarked when nothing split)
   and the marked ones' calls split (the mark cleared; split_calls_in_tree into the walked
   block); the value 1.  The block and action words the walk reads are the structure's as each
   callee left it (the wrapper's snapshots: before the call and after each record), and the
   code's own writes (the marks cleared).  So the snapshots and the trace give the value
   (inv_split_calls_member: 1, 0, or -1 for the internal errors and a word no snapshot
   gives). */
typedef struct { unsigned int pointer, words[4]; } SplitCallsWords;
typedef struct
{
  const InvListWords *snapshots;
  int snapshot_count, j;
  void *root;
  SplitCallsWords *pool;
  int pool_count, pool_max, full;
  const InvDriverCall *calls;
  int count, k;
} SplitCallsState;

static int compare_words(const void *a, const void *b)
{
  unsigned int x = ((const SplitCallsWords *)a)->pointer, y = ((const SplitCallsWords *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept_words(void *node)
{
  (void)node;
}

static void words_set(SplitCallsState *s, unsigned int pointer, const unsigned int *words)
{
  SplitCallsWords **found;
  if ( s->pool_count >= s->pool_max )
  {
    s->full = 1;
    return;
  }
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_words)) )
  {
    s->full = 1;
    return;
  }
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  memcpy((*found)->words, words, sizeof((*found)->words));
}

static unsigned int *words_of(SplitCallsState *s, unsigned int pointer)
{
  SplitCallsWords key, **found;
  key.pointer = pointer;
  found = tfind(&key, &s->root, compare_words);
  if ( !found )
    s->full = 1;
  return found ? (*found)->words : 0;
}

static void synced_words(SplitCallsState *s)
{
  for ( ; s->j < s->snapshot_count && s->snapshots[s->j].record <= s->k; ++s->j )
    words_set(s, s->snapshots[s->j].pointer, s->snapshots[s->j].words);
}

/* split_conditional_values or split_calls_in_tree of an action's tree: its record */
static const InvDriverCall *split_record(SplitCallsState *s, int kind, unsigned int block, unsigned int action, unsigned int tree)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || s->calls[s->k].b != action || s->calls[s->k].c != tree )
    return 0;
  c = &s->calls[s->k];
  if ( kind == INV_DRIVER_SPLIT_CONDITIONAL ? c->d != 4 : c->d != block )
    return 0;
  ++s->k;
  synced_words(s);
  return c;
}

/* a pass over the blocks: 0 the first (every action), 1 the marked ones split again, 2 their calls */
static int walked(SplitCallsState *s, unsigned int first_block, int pass, int *pending)
{
  unsigned int block, next_block, action;
  unsigned int *b, *a;
  for ( block = first_block; block; block = next_block )
  {
    if ( !(b = words_of(s, block)) )
      return -1;
    next_block = b[0];
    for ( action = b[1]; action; action = a[0] )
    {
      const InvDriverCall *c;
      unsigned int tree;
      int kind, marked;
      if ( !(a = words_of(s, action)) )
        return -1;
      kind = (unsigned char)(a[1] >> 8), marked = a[1] & 4;
      if ( kind == 2 || kind == 3 )
        return -1;   /* (split_calls: bad action) */
      if ( kind == 1 )
        tree = a[2];
      else if ( kind == 0x17 )
      {
        int exit_kind;
        if ( !(b = words_of(s, block)) )
          return -1;
        exit_kind = (unsigned char)b[2];
        if ( exit_kind == 0 || exit_kind == 1 || exit_kind == 2 || exit_kind == 6 || exit_kind == 7 )
          continue;
        if ( exit_kind < 3 || exit_kind > 5 )
          return -1;   /* (split_calls: an exit kind other) */
        tree = b[3];
      }
      else
        continue;
      if ( pass == 0 || (pass == 1 && marked) )
      {
        if ( !(c = split_record(s, INV_DRIVER_SPLIT_CONDITIONAL, block, action, tree)) )
          return 0;
        block = c->out;
        if ( pass == 1 && !c->e && (a = words_of(s, action)) )
          a[1] &= ~4u;
      }
      else if ( pass == 2 && marked )
      {
        a[1] &= ~4u;
        if ( !(c = split_record(s, INV_DRIVER_SPLIT_TREE, block, action, tree)) )
          return 0;
        *pending |= (int)c->value, block = c->out;
      }
      if ( !(a = words_of(s, action)) )
        return -1;
    }
  }
  return 1;
}

int inv_split_calls_member(const void *first_block, int value, const InvListWords *snapshots, int snapshot_count, const InvDriverCall *calls, int count,
                           void *work, unsigned int work_size)
{
  SplitCallsState s;
  int pending = 0, got, result;
  s.snapshots = snapshots, s.snapshot_count = snapshot_count, s.j = 0, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(SplitCallsWords)), s.full = 0, s.calls = calls, s.count = count, s.k = 0;
  synced_words(&s);
  if ( (result = walked(&s, (unsigned int)first_block, 0, &pending)) == 1 )
    do
    {
      if ( pending && (result = walked(&s, (unsigned int)first_block, 1, &pending)) != 1 )
        break;
      pending = 0;
      if ( (result = walked(&s, (unsigned int)first_block, 2, &pending)) != 1 )
        break;
    }
    while ( pending );
  got = result == 1 ? (s.full ? -1 : s.k == count && value == 1) : result;
  tdestroy(s.root, kept_words);
  return got;
}

/* The codexp emissions of one source statement's lines: between two of the debug records' statement marks (the line
   records of the statement labels), the block's closing branch taken off.  genblk (004479d4) prints one codexp
   (00421c63) per action, each after a statement label of its own (emit_pending_label, "_8<octal>"); the assembler
   drops the labels (no bytes) and the debug records keep only the source statements' first, so the boundaries
   inside a statement are lost with the labels.  They follow from how the actions were made (trace:
   .work/phase12/trace/<unit>/trace.txt, the original compiler trace measured by the original compiler trace
     split_calls (00459663, 0045a685) makes every argument of a call an action of its own before the call's: a PUSH,
       whose code ends with the push itself (crunch 00421eaf prints a node after its operands; the PUSH rules print
       "...,-(A7)", "CLR.L -(A7)" or "PEA ..."; an 8-byte value is one inst 0044db64 call printing two pushes, the
       "+4" half first);
     the call's action: the call, its stack pop (emit_stack_pop 00474913 and its drop region) and the result's use;
       it ends at the pop when the result (D0) is not read after it;
     hoist_comma_effects (004593cb) makes a comma's left operand an action of its own (its value unused): within an
       action every line but the root writes a value a later line of the action reads (crunch prints the operands
       before the node), so a line ends an action when
         - a register it writes is not read by a later line of the statement before written again (a data register
           by its parts: .B bits 0-7, .W 8-15, .L 16-31, the 68000's partial writes keep the rest), or
         - it stores to a location no later line reads (by the operand's text; a read-modify-write reads its
           destination, a compare or test all its operands), or
         - it is a compare or test whose condition codes no later line reads (a value computed and dropped);
       and the condition codes it sets are not read by the next lines (an Scc / Bcc / DBcc / ADDX ... consumer: the
       node's value is its condition, e.g. "MOVE.L A4,D0 ; SEQ D0" testing A4);
     a store inside a drop region (".++" ... ".+-") is crunch's (a spill of backend_materialize_expression 0042101d,
       a stack pop of emit_stack_pop), never an action's root;
     a temporary load (genblk action 2: opt_freq's address cache): a constant or a symbol's address moved into an
       allocatable register (D2-D7, A2-A6) no variable is declared in (`declared`, a register mask) — an action of
       its own; codexp's own intermediates use the scratch registers (D0/D1, A0/A1), but those shift_register 00447709
       gave a saved register at the output (inv_split_calls_shifted, the caller's: no code of the function used them);
     a block closing with a conditional branch (`condition`, the branch reads the condition codes): genblk's exit
       prints the condition last (condition_code 00421dc1); its effects were hoisted into actions and a call in it
       is condition_code's own, so the lines after the last root store, push or variable write are the condition's
       emission.
   Lost (the tree decides, not the lines): whether find_argument_sequence (0045a44b) reached a call (split arguments)
   or crunch printed its pushes inside a larger action; whether an assignment's value is used by its parent or a
   later action reads the variable (the same lines).
   ends[k] the end (exclusive) of the k-th emission, roles[k] its INV_EMISSION_* role; returns the count.
   O(n log n) time (one backward pass for the registers, the condition codes and the memory operands read later, a
   tree of the operands' texts; one forward pass), O(n) memory. */
typedef struct
{
  unsigned int read, written;             /* registers: D0-D7 bits 0-7, A0-A7 8-15 */
  unsigned int read_parts, written_parts; /* data registers by part: D<r> part p (0: .B, 1: the rest of .W, 2: of .L) bit 3r+p */
  int memory, push, call, pop, marker, address_load, cc_read, cc_write, test;
  int result_push;                        /* (a helper's destination address pushed: the helper writes there) */
  char stored[64], sources[INV_LINE], pushed[64];
} LineEffect;

/* the registers named in an operand text: D0-D7 -> bits 0-7, A0-A7 -> 8-15 */
static unsigned int named_registers(const char *text, const char *end)
{
  unsigned int mask = 0;
  const char *t;
  for ( t = text; t + 1 < end; ++t )
    if ( (*t == 'D' || *t == 'A') && t[1] >= '0' && t[1] <= '7' && (t == text || !((t[-1] >= 'A' && t[-1] <= 'Z') || (t[-1] >= 'a' && t[-1] <= 'z') || (t[-1] >= '0' && t[-1] <= '9') || t[-1] == '_'))
         && !((t[2] >= 'A' && t[2] <= 'Z') || (t[2] >= 'a' && t[2] <= 'z') || (t[2] >= '0' && t[2] <= '9') || t[2] == '_') )
      mask |= 1u << ((*t == 'A' ? 8 : 0) + t[1] - '0');
  return mask;
}

/* (a frame slot line k stores to is read again only after a later call: the next call comes before any read of it, the
   arguments' lines between.  O(n - k)) */
static int spilled_before_call(char (*lines)[INV_LINE], const LineEffect *effect, int k, int n)
{
  int j;
  for ( j = k + 1; j < n; ++j )
  {
    if ( effect[j].call )
      return 1;
    if ( strstr(lines[j], effect[k].stored) )
      return 0;
  }
  return 0;
}

/* the data registers of a mask, each with the parts `parts` (a 3-bit set) */
static unsigned int data_parts(unsigned int registers, unsigned int parts)
{
  unsigned int out = 0;
  int r;
  for ( r = 0; r < 8; ++r )
    if ( registers >> r & 1 )
      out |= parts << 3 * r;
  return out;
}

/* an operand that is a data register itself ("Dn"): its number, else -1 */
static int bare_data_register(const char *text, const char *end)
{
  return end - text == 2 && text[0] == 'D' && text[1] >= '0' && text[1] <= '7' ? text[1] - '0' : -1;
}

static int destination_register(const char *line)
{
  /* the last operand of "\tOP\tsrc,Rn": its register number 0-15, else -1 */
  const char *comma = strrchr(line, ',');
  if ( !comma || (comma[1] != 'D' && comma[1] != 'A') || comma[2] < '0' || comma[2] > '7' || (comma[3] && comma[3] != '\n') )
    return -1;
  return (comma[1] == 'A' ? 8 : 0) + comma[2] - '0';
}

/* a condition of the 68000's ("EQ", ..., "T", "F") at op + 1 / op + 2 followed by the operand's tab or a size */
static int condition_at(const char *op)
{
  static const char conditions[] = "EQNELTLEGTGEHILSCCCSMIPLVCVSHSLO";
  int c;
  for ( c = 0; conditions[c]; c += 2 )
    if ( op[0] == conditions[c] && op[1] == conditions[c + 1] && (op[2] == '\t' || op[2] == '.') )
      return 1;
  return (op[0] == 'T' || op[0] == 'F') && op[1] == '\t';
}

/* one line's effect: registers read, register written, a memory store, a push, a call, a stack pop, a marker, the
   condition codes read or set (68000 semantics).  O(the line) */
/* The registers a helper's call reads (its operand loaded into them first: `MOVE.L D7,D0 / PEA tmp / BSR __sltod`, and
   none when a register holding the value was reused: `PEA tmp / BSR __sltod` after the store of D0): inst's rules
   (rules_by_opcode, init_parent_rule_tables 004681a0) whose template calls the helper ($N and its name) take their
   operand by the right list: a register rule (10, or a list 40 of them: ccm_rule_list_accepts_register 0044da7c) or
   an operation (a conversion 25) whose operands' lists are register rules.  the recorded example's `(temp - Int[3]) *
   60.0` after `Int[3] = temp`: D0's value the reuse list's.  Traced: the original compiler trace
   analysis/phase12/traces/helper-operand-v1.txt (switch split_calls_helper_operand). */
extern InvRule **rules_by_opcode_sc[98] __asm__("DAT_004bd260");
typedef struct { char name[32]; unsigned int registers; } HelperReads;
static HelperReads helper_reads[256];
static int helper_count = -1;
static int compare_helper(const void *a, const void *b)
{
  return strcmp(((const HelperReads *)a)->name, ((const HelperReads *)b)->name);
}
/* (a list's registers as a mask: ccm_rule_list_accepts_register's for every class.  O(the list's rules)) */
static unsigned int list_registers(InvRule **list)
{
  InvValueSet registers;
  unsigned int mask = 0;
  int k;
  if ( !list )
    return 0;
  inv_ccm_rule_list_accepts_register((unsigned char **)list, ~0u, 0, 1, &registers);
  for ( k = 0; k < registers.count; ++k )
    if ( registers.value[k] >= 0 && registers.value[k] < 16 )
      mask |= 1u << registers.value[k];
  return mask;
}
/* (the helpers' table built once: each rule calling a helper, its operand registers united by name; sorted.  O(rules
   log rules)) */
static void build_helper_reads(void)
{
  int op, k, j;
  helper_count = 0;
  for ( op = 0; op < 98; ++op )
    for ( k = 0; rules_by_opcode_sc[op] && rules_by_opcode_sc[op][k]; ++k )
    {
      const InvRule *rule = rules_by_opcode_sc[op][k];
      const char *at = rule->template_10 ? strstr(rule->template_10, "$N__") : 0;
      unsigned int mask = 0;
      HelperReads key;
      if ( !at || !rule->right_rules_0c )
        continue;
      snprintf(key.name, sizeof(key.name), "%.*s", (int)strcspn(at + 2, "$\n \t"), at + 2);
      for ( j = 0; rule->right_rules_0c[j]; ++j )
      {
        const InvRule *r = rule->right_rules_0c[j];
        mask |= r->node_opcode_05 == 10 || r->node_opcode_05 == 40 ? list_registers(rule->right_rules_0c)
                                                                    : list_registers(r->left_rules_08) | list_registers(r->right_rules_0c);
      }
      for ( j = 0; j < helper_count && strcmp(helper_reads[j].name, key.name); ++j )
        ;
      if ( j < helper_count )
        helper_reads[j].registers |= mask;
      else if ( helper_count < 256 )
        key.registers = mask, helper_reads[helper_count++] = key;
    }
  qsort(helper_reads, (unsigned int)helper_count, sizeof(HelperReads), compare_helper);
}
/* (the registers a call of `callee` reads as its helper's operand: 0 another callee.  O(log helpers)) */
static unsigned int helper_operand_registers(const char *callee, int length)
{
  HelperReads key, *hit;
  if ( inv_rules_off("split_calls_helper_operand") )
    return 0;
  if ( helper_count < 0 )
    build_helper_reads();
  snprintf(key.name, sizeof(key.name), "%.*s", length, callee);
  hit = bsearch(&key, helper_reads, (unsigned int)helper_count, sizeof(HelperReads), compare_helper);
  return hit ? hit->registers : 0;
}
/* (a line's effect, LineEffect above; a helper's call reading its operand's registers.  O(line + log helpers)) */
static LineEffect line_effect(const char *line)
{
  static const char *const read_modify[] = {"ADD", "SUB", "AND", "OR.", "OR\t", "EOR", "MUL", "DIV", "ASL", "ASR", "LSL", "LSR",
                                            "ROL", "ROR", "NEG", "NOT", "BSET", "BCLR", "BCHG", 0};
  static const char *const tests[] = {"CMP", "TST", "BTST", 0};
  LineEffect e;
  const char *op = line + 1, *args, *comma, *end = line + strlen(line), *dot;
  unsigned int size = 3;   /* the operation's parts: .B 1, .W 3 (the 68000's default), .L 7 */
  int k, modify = 0;
  memset(&e, 0, sizeof(e));
  if ( line[0] != '\t' )
  {
    e.marker = line[0] == '.';
    return e;
  }
  args = strchr(op, '\t');
  if ( !args )
    return e;
  ++args;
  if ( end > args && end[-1] == '\n' )
    --end;
  dot = memchr(op, '.', (unsigned int)(args - op));
  if ( dot )
    size = dot[1] == 'B' ? 1 : dot[1] == 'W' ? 3 : 7;
  if ( !strncmp(op, "BSR", 3) || !strncmp(op, "JSR", 3) )
  {
    /* the call reads A1 (a structure result's address: codexp's structure result through A1, the SDS convention)
       and leaves the scratch registers D0/D1, A0/A1 and the condition codes */
    e.call = 1, e.read = named_registers(args, end) | 1u << 9, e.written = 0x0303, e.cc_write = 1;
    if ( args[0] == '_' )
      e.read |= helper_operand_registers(args, (int)strcspn(args, " \t\n;"));
    e.read_parts = data_parts(e.read, 7), e.written_parts = data_parts(e.written, 7);
    return e;
  }
  if ( op[0] == 'B' && (condition_at(op + 1) || !strncmp(op, "BRA", 3)) )
  {
    e.cc_read = strncmp(op, "BRA", 3) != 0;   /* a branch ("Bcc" with or without a size): no data written */
    return e;
  }
  if ( op[0] == 'D' && op[1] == 'B' && (condition_at(op + 2) || !strncmp(op, "DBRA", 4)) )
  {
    e.cc_read = 1, e.read = e.written = named_registers(args, end);   /* DBcc Dn,label: Dn.W counted down */
    e.read_parts = e.written_parts = data_parts(e.read, 3);
    return e;
  }
  if ( op[0] == 'S' && condition_at(op + 1) )
  {
    /* Scc Dn: the byte set from the condition codes (the rest kept) */
    int r = bare_data_register(args, end);
    e.cc_read = 1;
    if ( r >= 0 )
      e.written = 1u << r, e.written_parts = 1u << 3 * r;
    else
      e.memory = 1, snprintf(e.stored, sizeof(e.stored), "%.*s", (int)(end - args), args), e.read = named_registers(args, end);
    e.read_parts = data_parts(e.read & ~e.written, 7);
    return e;
  }
  e.cc_read = !strncmp(op, "ADDX", 4) || !strncmp(op, "SUBX", 4) || !strncmp(op, "NEGX", 4) || !strncmp(op, "ROX", 3);
  if ( !strncmp(op, "PEA", 3) )
  {
    e.push = 1, e.read = named_registers(args, end), e.read_parts = data_parts(e.read, 7);
    snprintf(e.pushed, sizeof(e.pushed), "#%.*s", (int)(end - args), args);
    return e;
  }
  for ( k = 0; tests[k]; ++k )
    if ( !strncmp(op, tests[k], strlen(tests[k])) )
    {
      /* a compare or test reads all its operands, memory ones too, and sets the condition codes */
      const char *c = memrchr(args, ',', (unsigned int)(end - args));
      int r1 = c ? bare_data_register(args, c) : bare_data_register(args, end), r2 = c ? bare_data_register(c + 1, end) : -1;
      e.test = 1, e.cc_write = 1, e.read = named_registers(args, end);
      e.read_parts = data_parts(e.read, 7);
      if ( !strncmp(op, "BTST", 4) )
        size = 7;   /* (a data register's bit tested: the whole register) */
      if ( r1 >= 0 )
        e.read_parts = (e.read_parts & ~(7u << 3 * r1)) | size << 3 * r1;
      if ( r2 >= 0 )
        e.read_parts = (e.read_parts & ~(7u << 3 * r2)) | size << 3 * r2;
      snprintf(e.sources, sizeof(e.sources), "%.*s", (int)(end - args), args);
      return e;
    }
  if ( !strncmp(op, "JMP", 3) || !strncmp(op, "RTS", 3) || !strncmp(op, "RTD", 3) )
  {
    e.read = named_registers(args, end), e.read_parts = data_parts(e.read, 7);
    return e;
  }
  /* genblk's temporary load (action kind 2): a constant or a symbol's address moved into a register */
  e.address_load = !strncmp(line, "\tMOVE.L\t#", 9) || !strncmp(line, "\tLEA\t", 5);
  for ( k = 0; read_modify[k]; ++k )
    modify |= !strncmp(op, read_modify[k], strlen(read_modify[k]));
  comma = memrchr(args, ',', (unsigned int)(end - args));
  {
    const char *destination = comma ? comma + 1 : args;
    int plain_register = (destination[0] == 'D' || destination[0] == 'A') && destination[1] >= '0' && destination[1] <= '7' && destination + 2 == end;
    if ( !e.address_load && !strncmp(line, "\tMOVE.W\t#", 9) && plain_register && destination[0] == 'A'
         && !inv_rules_off("split_calls_word_address_load") )
      e.address_load = 1;   /* (a constant a word holds moved into an address register, sign-extended whole: genblk's
                               temporary load of opt_freq's constant there prints MOVE.W, `; A4 <- (temp 2) = 0xFFFFFFFF`
                               then MOVE.W #0xFFFFFFFF,A4 (analysis/phase12/traces/temp-pointer-operand-v1.txt); the recorded example's
                               MOVE.W #-0x3F3,A4, 0xFFFFFC0D cached, beside its pointer pt's own web in A4) */
    if ( e.address_load && !plain_register && !inv_rules_off("split_calls_address_load_register") )
      e.address_load = 0;   /* (genblk's temporary load writes the temporary's register; a constant stored through an address
                               register it advances, `MOVE.L #_STKTOP,(A0)+`, is a pointer variable's store and increment
                               (scrub_expressions 00468dff absorbing `p += c`), no temporary: an opt_freq temporary is only
                               read, repl_auto 00404ec3.  Traced: the original compiler trace */
    unsigned int read_destination = 0, written_destination = size;   /* the destination data register's parts */
    if ( comma )
    {
      int r = bare_data_register(args, comma);
      e.read = named_registers(args, comma);
      /* a source data register read with the operation's size, an index register whole */
      e.read_parts = data_parts(e.read, 7);
      if ( r >= 0 )
        e.read_parts = (e.read_parts & ~(7u << 3 * r)) | ((!strncmp(op, "MOVEQ", 5) ? 7 : size) & 7) << 3 * r;
      snprintf(e.sources, sizeof(e.sources), "%.*s", (int)(end - args), args);   /* (the memory operands read) */
      e.sources[comma - args] = 0;
      if ( (comma - args >= 2 && comma[-2] == ')' && comma[-1] == '+') || !strncmp(args, "-(", 2) )
        e.written |= named_registers(args, comma) & 0x7f00;   /* (a source (An)+ / -(An) updated too: inst's block copy
                                                                 templates' "($r:z:1)+", 0xb13a0; the stack's own aside) */
    }
    if ( modify )
      read_destination = size;
    if ( !strncmp(op, "MOVEQ", 5) || !strncmp(op, "SWAP", 4) || !strncmp(op, "EXG", 3) )
      written_destination = 7, read_destination = op[0] == 'M' ? 0 : 7;
    else if ( !strncmp(op, "EXTB", 4) )
      read_destination = 1, written_destination = 7;
    else if ( !strncmp(op, "EXT", 3) )
      read_destination = size == 7 ? 3 : 1, written_destination = size;
    else if ( !strncmp(op, "MUL", 3) || !strncmp(op, "DIV", 3) )
      read_destination = !strncmp(op, "MUL", 3) ? size : 7, written_destination = 7;   /* a 32-bit result */
    e.cc_write = 1;
    if ( destination + 5 <= end && !strncmp(end - 5, "-(A7)", 5) )
    {
      e.push = 1;
      if ( comma )
        snprintf(e.pushed, sizeof(e.pushed), "%.*s", (int)(comma - args), args);
    }
    else if ( plain_register )
    {
      int r = (destination[0] == 'A' ? 8 : 0) + destination[1] - '0';
      if ( r >= 8 && strncmp(op, "CMP", 3) )
        e.cc_write = 0;   /* an address register's MOVEA / ADDA / SUBA / LEA: the condition codes kept */
      if ( r == 15 )
        e.pop = 1;   /* the stack pointer's own update (a call's arguments taken off) */
      else
      {
        e.written = 1u << r;
        if ( r < 8 )
          e.written_parts = written_destination << 3 * r;
      }
      if ( r < 8 && read_destination )
        e.read |= 1u << r, e.read_parts |= read_destination << 3 * r;
      else if ( r >= 8 && (modify || !strncmp(op, "EXG", 3)) )
        e.read |= 1u << r;
    }
    else
    {
      /* a memory operand: its address registers read (and an (An)+ / -(An) one updated) */
      unsigned int address = named_registers(destination, end);
      e.read |= address, e.read_parts |= data_parts(address, 7);
      if ( (end - destination >= 2 && end[-2] == ')' && end[-1] == '+') || !strncmp(destination, "-(", 2) )   /* (An)+, -(An) */
        e.written |= address & 0xff00;
      else
      {
        e.memory = 1;
        snprintf(e.stored, sizeof(e.stored), "%.*s", (int)(end - destination), destination);
        if ( modify )
          /* a read-modify-write (68000: ADD/AND/OR/EOR/... to memory, NOT/NEG/...) reads its destination too */
          snprintf(e.sources, sizeof(e.sources), "%.*s", (int)(end - args), args);
      }
    }
  }
  if ( !strncmp(op, "LEA", 3) || !strncmp(op, "MOVEM", 5) )
    e.cc_write = 0;
  return e;
}

/* a line's registers for the owners' webs (00402c7f_alloc_register_binding.inv.c): line_effect's registers read and
   written (D0-D7 bits 0-7, A0-A7 8-15), the data registers read and written by part (D<r> part p bit 3r + p), a
   temporary load (a constant or an address moved into a register), a call.  A source (An)+ / -(An) is an update of An
   besides a register destination's write (`MOVE.B (A5)+,D0` writes A5 and D0; line_effect, the emission split's,
   keeps the destination's register alone there: its roots read so).  O(line) */
int inv_split_calls_line_registers(const char *line, unsigned int *read, unsigned int *written, unsigned int *read_parts,
                                   unsigned int *written_parts, int *address_load, int *call)
{
  static char named[INV_LINE + 64];
  LineEffect e;
  const char *args, *k;
  int depth = 0;
  snprintf(named, sizeof(named), "%s", line);
  inv_lines_register_names(named);
  e = line_effect(named);
  *read = e.read, *written = e.written, *read_parts = e.read_parts, *written_parts = e.written_parts, *address_load = e.address_load;
  *call = e.call;
  args = named[0] == '\t' ? strchr(named + 1, '\t') : 0;
  for ( k = args ? args + 1 : 0; k && *k && *k != '\n' && !(*k == ',' && !depth); ++k )
    depth += *k == '(' ? 1 : *k == ')' ? -1 : 0;   /* (the operands' top-level comma) */
  if ( args && k && *k == ',' && !inv_rules_off("split_calls_source_update")
       && ((k - args >= 3 && k[-2] == ')' && k[-1] == '+') || !strncmp(args + 1, "-(", 2)) )
    *written |= named_registers(args + 1, k) & 0x7f00;
  {
    /* (a bit test of a data register by a constant bit, BTST #b,Dn: the instruction reads bit b alone, the part holding
       it (.B below 8, the rest of .W below 16, the rest of .L), not the long the operation's size names; crunch prints
       `(v & 0x40) == 0` of a byte variable so.  the recorded example's `MOVE.B 0xFFFFFC0D,D7 / BTST #6,D7` of bVar1
       beside sVar2's `MOVE.W 0xFFFFFC0E,D7` in the outer loop: the word's definition does not reach the byte's test.
       Traced: the original compiler trace */
    int bit, r;
    if ( sscanf(named, "\tBTST\t#%d,D%d", &bit, &r) == 2 && bit >= 0 && bit < 32 && r >= 0 && r < 8
         && !inv_rules_off("owners_bit_test_part") )
      *read_parts = (*read_parts & ~(7u << 3 * r)) | (1u << (3 * r + (bit < 8 ? 0 : bit < 16 ? 1 : 2)));
  }
  return 1;
}

/* whether dofunc 00445424 may shift (at 677, shift_registers: no function call, no interrupt return; inline assembly
   is not seen in the code, lossy_rules.md): no line a call (BSR / JSR, an internal helper's), none an RTE.  O(n) */
int inv_split_calls_shifting(char (*lines)[INV_LINE], int n)
{
  unsigned int read, written, read_parts, written_parts;
  int k, address_load, call = 0;
  for ( k = 0; k < n && !call; ++k )
  {
    if ( lines[k][0] == '.' )
      continue;
    if ( !strncmp(lines[k], "\tRTE", 4) )
      return 0;
    inv_split_calls_line_registers(lines[k], &read, &written, &read_parts, &written_parts, &address_load, &call);
  }
  return !call;
}

/* The scratch registers shift_register 00447709 may have given a saved register's binding at the output.  dofunc
   00445424 shifts only when shift_registers holds (at 677: no function call, no inline assembly, no interrupt
   function), the declared variables' registers first (861-888, shift_record_registers 004477a3), then each register
   left in registers_taken (890-900); scratch_substitute 0046800a gives D1 (A1), else D0 (A0), when the code's
   scratch_registers_used lacks it.  A register so given is written only by its binding: an opt_freq temporary's by
   genblk's temporary loads (action 2: a constant or an address moved in).  So the mask: D1 and A1, in a function with
   no call (BSR / JSR, an internal helper's too: its template's call clobbers, sds_replace's ":z") and no RTE, every
   line writing them such a load, no declared variable in them; inv_split_calls_emissions then takes such a load at an
   emission's first line as the temporary's own action when D0 (A0) is not read after it in the statement: the code's
   own load there takes the first free register of the load rules (codexp 00421c63 leaves no register busy between
   actions; the matcher's pending choice over rules_by_opcode[51]'s load lists gives D0 for an integer, A0 for a
   pointer, unless the action reads it); D0 (A0) as well when D1 (A1) is in the mask, written by such loads alone (the
   substitute after D1, split_calls_shifted_second), its load at an emission's first line the temporary's.  Inline
   assembly (no shift, any text) is not seen in the code: lossy_rules.md.
   Traced: the original compiler trace analysis/phase12/traces/shifted-temporary-v1.txt.  O(n) */
unsigned int inv_split_calls_shifted;
unsigned int inv_split_calls_bindings;   /* (the caller's: the registers a binding holds past the statement) */
unsigned int inv_split_calls_temporary_webs;   /* (the caller's: the registers whose web the statement defines is no variable's,
                                                 the owners' deduction) */

unsigned int inv_split_calls_shifted_registers(char (*lines)[INV_LINE], int n, unsigned int declared)
{
  unsigned int loads = 0, others = 0, read, written, read_parts, written_parts;
  int k, address_load, call;
  if ( !inv_split_calls_shifting(lines, n) )
    return 0;   /* (a call, an interrupt function: no shift) */
  for ( k = 0; k < n; ++k )
    if ( lines[k][0] != '.' )
    {
      inv_split_calls_line_registers(lines[k], &read, &written, &read_parts, &written_parts, &address_load, &call);
      *(address_load ? &loads : &others) |= written;
    }
  {
    /* (the second temporary shifted: D0 (A0) once D1 (A1) is taken, by a temporary or by a declared variable the
       shift gave it first, when no code of the function used D0 either: written by such loads alone;
       the recorded example's MOVE.L #-0x3F4,D1 then MOVE.L #-0x3E1,D0) */
    unsigned int only = loads & ~others & ~declared, mask = only & (1u << 1 | 1u << 9), taken = mask | declared;
    if ( !inv_rules_off("split_calls_shifted_second") )
      mask |= ((taken >> 1) & only & 1u) | ((taken >> 1) & only & 1u << 8);
    return mask;
  }
}

/* a frame object's text as the key of the memory read later: `%...` (A7's frame, or a copy of A7's) without its base
   register and without the 8-byte push's address edits (`$l:x4` a "+4" after it, `$l:x0%-4%` a "-4" after the `%`),
   so the halves a push through a copy reads are the object a helper's result stored (`PEA %-_998-8(A7) ; BSR __stod`
   then `MOVE.L %-_998-8+4(A0),-(A7) ; MOVE.L %-4-_998-8(A0),-(A7)`: one emission; traced:
   analysis/phase12/traces/double-push-v1.txt).  In place.  O(text) */
static void frame_key(char *text)
{
  char *paren, *last;
  size_t length;
  if ( text[0] != '%' || !(paren = strchr(text, '(')) )
    return;
  *paren = 0;
  if ( !strncmp(text + 1, "-4", 2) && (text[3] == '-' || text[3] == '+') )
    memmove(text + 1, text + 3, strlen(text + 3) + 1);
  length = strlen(text);
  last = length > 2 ? text + length - 2 : 0;
  if ( last && last > text + 1 && !strcmp(last, "+4") )
    *last = 0;   /* (a term before it: the object's own, `%+4` alone a parameter) */
}

/* the memory operands read after a line (a tree of their texts: tsearch / tdelete) */
static int by_text(const void *a, const void *b)
{
  return strcmp((const char *)a, (const char *)b);
}

static void no_free(void *node)
{
  (void)node;
}

/* an 8-byte push's two halves: "X+4..." pushed first, then "X..." (one inst call) */
/* The assembler's folded number (the adapter's "_x+0xE" for the compiler's "_x+0xA+4") is the same text as two
   objects 4 bytes apart pushed or stored one after the other: as68000 loses which (lossy_rules.md).  The halves only
   where the second's address is a global's 8-byte object as SDS debug records declares it (a double at that offset:
   inv_parse_operator_c_scalar_at of the symbol's declared type); a register's or the frame's address not so.  O(text) */
static int eight_byte_object(const char *text)
{
  char name[INV_LINE];
  int entries[8], offset = 0, n;
  InvType scalar;
  const char *plus;
  if ( text[0] != '_' || strchr(text, '(') )
    return 0;
  plus = text + 1 + strcspn(text + 1, "+-");
  snprintf(name, sizeof(name), "%.*s", (int)(plus - text - 1), text + 1);
  if ( *plus )
    offset = (int)strtol(plus, 0, 0);
  n = inv_ccm_symbol_text_entries(name, entries, 8);
  return n > 0 && inv_parse_operator_c_scalar_at((const InvType *)(entries[0] + 24), offset, 8, &scalar) && !scalar.derivation_count
         && (scalar.kind_qualifiers & 0x0f) == 7;
}
/* an indexed address's 8-byte object through a register (the folded first half's case; lossy_rules.md): the register
   holds a global's address by opt_freq's temporary load (the core's homes, inv_split_calls_homes: TEMP of the symbol),
   and the global's declared type has a double at the symbol's offset plus the displacement (an array's element the
   same at every index: inv_parse_operator_c_scalar_at): 1, 0 when it has none there; -1 when nothing is known yet (no
   homes: the core's prepass, inv_crunch_conditional_arms' arms before the owners), as pointee_double's (switch
   split_calls_indexed_halves_unknown).  O(text) */
const InvHomes *inv_split_calls_homes;
static int eight_byte_register_object(const char *text)
{
  char *end;
  long displacement = strtol(text, &end, 0);
  const InvHomes *h = inv_split_calls_homes;
  const InvTreeNode *s;
  InvType scalar;
  int r;
  if ( end == text || end[0] != '(' || end[1] != 'A' || end[2] < '0' || end[2] > '7' || end[3] != ',' )
    return 0;
  if ( !h )
    return inv_rules_off("split_calls_indexed_halves_unknown") ? 0 : -1;
  r = 8 + end[2] - '0';
  if ( h->reg[r] || !h->temp[r] || h->temp_value[r].root < 0 )
    return 0;
  s = &h->temp_value[r].node[h->temp_value[r].root];
  return (s->opcode == 12 || s->opcode == 13) && s->value
         && inv_parse_operator_c_scalar_at((const InvType *)(s->value + 24), s->value2 + (int)displacement, 8, &scalar)
         && !scalar.derivation_count && (scalar.kind_qualifiers & 0x0f) == 7;
}
/* a frame slot's 8-byte object (the folded first half's case; lossy_rules.md): "%-_998<d>(A7)" (a local's, below the
   frame) or "%+<d>(A7)" (a parameter's) homed by a frame variable (the core's homes, inv_split_calls_homes:
   inv_repl_auto_homes_frame) whose declared type has a double at the offset into it (traced:
   the original compiler trace frame_halves: `MOVE.L %-_998-8(A7),(A0)` / `MOVE.L %-_998-8+4(A7),4(A0)`, one
   action).  O(text) */
static int eight_byte_frame_object(const char *text)
{
  char *end;
  long offset;
  int entry, into;
  InvType scalar;
  if ( !inv_split_calls_homes || text[0] != '%' )
    return 0;
  offset = !strncmp(text, "%-_998", 6) ? strtol(text + 6, &end, 0) : text[1] == '+' ? strtol(text + 1, &end, 0) : (end = (char *)text, 0);
  if ( end == text || end == text + 6 || strcmp(end, "(A7)") )
    return 0;
  return inv_repl_auto_homes_frame(inv_split_calls_homes, (int)offset, &entry, &into)
         && inv_parse_operator_c_scalar_at((const InvType *)(entry + 24), into, 8, &scalar) && !scalar.derivation_count
         && (scalar.kind_qualifiers & 0x0f) == 7;
}
/* a frame slot no frame variable homes (the core's homes, inv_split_calls_homes: inv_repl_auto_homes_frame): "%-_998<d>(A7)"
   below the frame (the compiler's text braced), the compiler's own slot (allocate_frame_slot 00434378:
   backend_materialize_expression 0042101d's).  O(text) */
static int unhomed_frame_slot(const char *text)
{
  char *end;
  long offset;
  int entry, into, brace = text[0] == '{';
  if ( !inv_split_calls_homes || strncmp(text + brace, "%-_998", 6) )
    return 0;   /* (the compiler's text "{%-_998<n>}(A7)", the image's "%-_998<n>(A7)") */
  offset = strtol(text + brace + 6, &end, 0);
  return end != text + brace + 6 && !strcmp(end, brace ? "}(A7)" : "(A7)") && !inv_repl_auto_homes_frame(inv_split_calls_homes, (int)offset, &entry, &into);
}
/* (the first half of an indexed address's 8-byte push: the compiler's "<d>+4(An,Xn...)" ($l:x4 through
   ccm_edit_displacement 0041ff4c: "+4" after the first token, the indexed mode's text "<d>(An,Xn...)" always with its
   number) as the assembler folds it, "<d+4>(An,Xn...)"; the halves where the register's object has a double there,
   else two objects 4 bytes apart (traced: the original compiler trace analysis/phase12/traces/
   indexed-halves-v1.txt: `MOVE.L 0+4(A0,D7.L*8),-(A7)` of vals[i], `MOVE.L 4(A4,D7.L*8),-(A7)` of pairs[i].b).
   O(text) */
static int indexed_halves(const char *first, const char *second)
{
  char *after_first, *after_second;
  long d1 = strtol(first, &after_first, 0), d2 = strtol(second, &after_second, 0);
  return after_first != first && after_second != second && d1 == d2 + 4 && !strncmp(after_first, "(A", 2)
         && strchr(after_first, ',') && !strcmp(after_first, after_second) && eight_byte_register_object(second) != 0;
}
/* the halves of a double member pushed through an address register an earlier line of the statement loaded with a
   structure pointer (`MOVE.L _p,A0` or through opt_freq's temporary of &p, `MOVE.L (A4),A0`), the first half's
   "<d>+4(An)" folded by the assembler ("<d+4>(An)"; lossy_rules.md, as68000's terms): the halves where the pointer's
   pointee has a double at d (inv_parse_operator_c_scalar_at), else two objects 4 bytes apart.  Traced:
   the original compiler trace analysis/phase12/traces/loaded-halves-v1.txt (the recorded example's
   `fabs(pHSurvey->Longitude)` under fabs's prototype).  O(k x the lines' length) */
extern void __cdecl base_step_split(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
static int loaded_halves(char (*lines)[INV_LINE], int k, const char *first, const char *second)
{
  static char undone[INV_LINE], want[16];
  char *end;
  long d = strtol(second, &end, 0);
  int r, j, entries[8];
  const InvType *type = 0;
  InvType pointee, scalar;
  snprintf(undone, sizeof(undone), "%s", first);
  if ( inv_rules_off("split_calls_loaded_halves") || !first[0] || inv_lines_undo_displacement(4, undone, (int)strlen(undone)) < 0
       || strcmp(undone, second) || end == second || strncmp(end, "(A", 2) || end[2] < '0' || end[2] > '6' || strcmp(end + 3, ")") )
    return 0;
  r = end[2] - '0';
  snprintf(want, sizeof(want), ",A%d", r);
  for ( j = k - 1; j >= 0; --j )
  {
    const char *t = lines[j], *comma = strrchr(t, ',');
    if ( !comma || strncmp(comma, want, strlen(want)) || (comma[strlen(want)] && comma[strlen(want)] != '\n') )
      continue;   /* (the line's text, its newline aside) */
    if ( strncmp(t, "\tMOVE.L\t", 8) )
      return 0;   /* (the register written otherwise) */
    if ( t[8] == '_' && comma - t - 9 < 60 )
    {
      static char name[64];
      snprintf(name, sizeof(name), "%.*s", (int)(comma - t - 9), t + 9);
      if ( !strpbrk(name, "+-(") && inv_ccm_symbol_text_entries(name, entries, 8) > 0 )
        type = (const InvType *)(entries[0] + 24);
    }
    else if ( t[8] == '(' && t[9] == 'A' && t[10] >= '0' && t[10] <= '6' && t[11] == ')' && comma == t + 12 && inv_split_calls_homes )
    {
      const InvHomes *h = inv_split_calls_homes;
      int m = 8 + t[10] - '0';
      const InvTreeNode *sym = h->temp[m] && !h->reg[m] && h->temp_value[m].root >= 0 ? &h->temp_value[m].node[h->temp_value[m].root] : 0;
      if ( sym && (sym->opcode == 12 || sym->opcode == 13) && sym->value && !sym->value2 )
        type = (const InvType *)(sym->value + 24);
    }
    break;
  }
  if ( !type || !type->derivation_count )
    return 0;
  base_step_split(type, &pointee);
  return inv_parse_operator_c_scalar_at(&pointee, (int)d, 8, &scalar) && !scalar.derivation_count && (scalar.kind_qualifiers & 0x0f) == 7;
}
/* (a push or store through an address register a declared variable homes, "<d>(An)" or "(An)": 1 when the variable's
   pointee has an 8-byte double at d (the pair one push's halves, the first's "<d>+4(An)" folded by the assembler), 0
   when it has none there (two objects 4 bytes apart: the recorded example's `int *rawpt`, rawpt[1] and rawpt[0] pushed,
   MOVE.L 4(A5),-(A7) / MOVE.L (A5),-(A7), the text a double's halves print, inst's `$l:x4` edited in by
   ccm_edit_displacement 0041ff4c), -1 when nothing is known (no variable homes the register; traced:
   the original compiler trace analysis/phase12/traces/pointee-halves-v1.txt; switch
   split_calls_pointee_halves).  O(text)) */
static int pointee_double(const char *second)
{
  char *paren = (char *)second;
  long d = second[0] == '(' ? 0 : strtol(second, &paren, 0);
  int entry;
  const InvType *type;
  InvType pointee, scalar;
  if ( !inv_split_calls_homes || inv_rules_off("split_calls_pointee_halves") || (second[0] != '(' && paren == second)
       || strncmp(paren, "(A", 2) || paren[2] < '0' || paren[2] > '6' || strcmp(paren + 3, ")") )
    return -1;
  if ( !(entry = inv_split_calls_homes->reg[8 + paren[2] - '0']) || !(type = (const InvType *)(entry + 24))->derivation_count )
    return -1;
  base_step_split(type, &pointee);
  return inv_parse_operator_c_scalar_at(&pointee, (int)d, 8, &scalar) && !scalar.derivation_count && (scalar.kind_qualifiers & 0x0f) == 7;
}
/* whether `second` is the second half of the 8-byte push or store whose first half is `first`.  O(text) */
static int second_half(const char *first, const char *second)
{
  const char *paren = strchr(second, '(');
  size_t at = paren ? (size_t)(paren - second) : strlen(second);
  if ( !strncmp(second, "%-4", 3) && first[0] == '%' )
  {
    /* (a frame object through a copy of A7: `$l:x0%-4%` puts -4 after the `%` for the first push, `%-4+4(A0)` after
       `%+4+4(A0)`; traced: analysis/phase12/traces/double-push-v1.txt) */
    return strlen(first) == strlen(second) && !strncmp(first + 1, second + 3, at - 3) && !strncmp(first + at - 2, "+4", 2)
           && !strcmp(first + at, second + at);
  }
  {
    /* (the first half's text is the second's with the 4 of `$l:x4` edited in, ccm_edit_displacement 0041ff4c: at the
       start of an address register's "(A" ("4(A0)" of "(A0)"), else "+4" after the first token ("0x10+4(A5)",
       "(_x+4,A2)", "_x+4"), or as the adapter shows the assembler's folded number (inv_lines_undo_displacement) for a
       global's double (eight_byte_object); traced:
       analysis/phase12/traces/double-push-address-v1.txt) */
    char undone[INV_LINE];
    snprintf(undone, sizeof(undone), "%s", first);
    if ( first[0] && inv_ccm_edit_displacement(4, undone, (int)strlen(undone)) >= 0 && !strcmp(undone, second) )
      return pointee_double(second) != 0;
    int folded;
    snprintf(undone, sizeof(undone), "%s", first);
    folded = first[0] && inv_lines_undo_displacement(4, undone, (int)strlen(undone)) >= 0 && !strcmp(undone, second);
    if ( folded && (eight_byte_object(second) || (!inv_rules_off("split_calls_frame_halves") && eight_byte_frame_object(second))
                    || pointee_double(second) == 1) )
      return 1;
    return !inv_rules_off("split_calls_indexed_halves") && indexed_halves(first, second);
  }
}

/* two push lines one push's halves, a double's (the emissions' rule: second_half, loaded_halves): crunch's unsplit
   argument list groups them in one argument (00421eaf_crunch.inv.c's argument_lists).  O(the lines' text) */
int inv_split_calls_push_halves(char (*lines)[INV_LINE], int k)
{
  LineEffect a = line_effect(lines[k]), b = line_effect(lines[k + 1]);
  return a.push && b.push && (second_half(a.pushed, b.pushed) || loaded_halves(lines, k, a.pushed, b.pushed));
}

/* an 8-byte assignment's two stores, one inst call: rules_by_opcode[51]'s "MOVE.L #$r:1,$l" / "MOVE.L #$r:2,$l:x4" (a
   double constant's words) and "MOVE.L $r,$l" / "MOVE.L $r:x4,$l:x4" (rputs prints both lines; traced:
   the original compiler trace analysis/phase12/traces/double-store-v1.txt).  1 when line b is line a's second
   store.  O(text) */
static int operands_split(const char *line, char *source, char *destination)
{
  const char *k;
  int depth = 0;
  if ( strncmp(line, "\tMOVE.L\t", 8) )
    return 0;
  for ( k = line + 8; *(k += strcspn(k, "(),\n")) && *k != '\n'; ++k )
  {
    /* (the delimiters only, strcspn: the comma between the operands is the one outside parentheses) */
    if ( *k == ',' && !depth )
    {
      snprintf(source, INV_LINE, "%.*s", (int)(k - line - 8), line + 8);
      snprintf(destination, INV_LINE, "%.*s", (int)strcspn(k + 1, "\n"), k + 1);
      return 1;
    }
    depth += *k == '(' ? 1 : *k == ')' ? -1 : 0;
  }
  return 0;
}
static int double_store_pair(const char *a, const char *b)
{
  static char sa[INV_LINE], da[INV_LINE], sb[INV_LINE], db[INV_LINE];
  if ( !operands_split(a, sa, da) || !operands_split(b, sb, db) || !strcmp(da, "-(A7)") )
    return 0;
  return second_half(db, da) && ((sa[0] == '#' && sb[0] == '#') || second_half(sb, sa));
}

/* (local_subexpressions 00475cc0 (replace_common_subexpression 0047699e): a block's expression met more than once is
   assigned to a temporary by an action of its own before the statement's first occurrence (bb_iexp_an), the occurrences
   reading it.  The temporary a variable the allocator gives a register (from D7 down, no record of SDS debug records names it),
   a codexp intermediate's value read once by its parent: so line k writing a non-scratch register no declaration
   names whole, the value read by two later lines or more before written again (the next line no write of it; an
   opt_freq temporary's load of a constant or an address is the TEMPORARY rule's), ends an
   action (the recorded example's D6 = (nMonth - 14) / 12 read by the three terms).  Traced:
   the original compiler trace analysis/phase12/traces/subexpression-action-v1.txt
   (split_calls_subexpression_temporary).  O(16)) */
static int subexpression_temporary(const LineEffect *effect, const unsigned char *reads, unsigned int declared, int k, int n, int excluded)
{
  int r;
  if ( excluded || effect[k].call || effect[k].push || effect[k].memory || effect[k].address_load || inv_rules_off("split_calls_subexpression_temporary") )
    return 0;
  for ( r = 2; r < 14; ++r )
    if ( r != 8 && r != 9 && (effect[k].written >> r & 1) && !(declared >> r & 1) && reads[r] >= 2
         && (r >= 8 || (effect[k].written_parts >> 3 * r & 7) == 7) && !(k + 1 < n && (effect[k + 1].written >> r & 1)) )
      return 1;
  return 0;
}
/* (the emissions, the comment above: "The codexp emissions of one source statement's lines").  O(lines log lines: the
   stored locations in a tsearch tree; a template loop's body once per loop) */
int inv_split_calls_emissions(char (*lines)[INV_LINE], int n, unsigned int declared, int condition, int *ends, int *roles, int max)
{
  static LineEffect effect[256];
  static unsigned int later[257], later_parts[257];   /* registers (data ones by part) read at or after a line, before written */
  static char cc_later[257];                          /* the condition codes read after a line before set again */
  static unsigned int survive[257], merge[257];       /* data register parts no later line writes; a later partial write */
  static unsigned char reads_after[256][16];          /* (the reads of the value a line writes to each register, before
                                                         the register is written again) */
  unsigned char read_count[16];
  static char stored_read_later[256];   /* a store's location read by a later line before written again */
  static short reader[256];             /* (that later line: the last one reading it before it is written again) */
  static char pieces[256][INV_LINE];    /* (each line's memory operands, the read texts' tree holds them) */
  static char root[256];                /* a line that ends an action by what it writes (a store, a dead value) */
  static int destination[256];
  static unsigned int loop_pointers[256];   /* (at a template loop's DBcc: the address registers its body uses, A7 aside) */
  static char loop_body[256];                /* (a line of a template loop's body: never an action's root; 2 its DBcc:
                                                no line an earlier action ends at) */
  static char in_region[256];                /* (a line inside a drop region) */
  void *read_later = 0, *true_reads = 0;   /* (the second: a helper's destination push a write, not a read) */
  int k, count = 0, start = 0, role = INV_EMISSION_PLAIN, after_call = 0, region = 0;
  int pending_reader = -1;   /* (the last line reading a value the current emission stored, -1 none) */
  unsigned int waiting = 0;  /* (the registers the temporary loads just before the emission loaded, not read yet) */
  if ( n > 256 )
    n = 256;
  for ( k = 0; k < n; ++k )
  {
    /* (the register placeholders peep substitutes, as their names: inv_lines_register_names) */
    static char named[INV_LINE + 64];
    snprintf(named, sizeof(named), "%s", lines[k]);
    inv_lines_register_names(named);
    effect[k] = line_effect(named);
    destination[k] = destination_register(named);
  }
  for ( k = 0; k < n; ++k )
  {
    /* an internal function inst's template calls (inv_inst_helper: "$N<name>...$J<d>", the floating-point and long
       helpers) is no call split_calls made: its argument pushes are the rule's loads inside one inst call (one action),
       the callee takes them off (no pop); its result in its register, or in memory through the last address pushed
       (the destination's) */
    int bytes, result, j, left;
    unsigned int reads;
    char name[INV_LINE];
    if ( !effect[k].call || sscanf(lines[k], "\t%*[BJ]SR\t%255s", name) != 1 || !inv_inst_helper_reads(name, &bytes, &result, &reads) )
      continue;
    effect[k].call = 0;
    effect[k].read |= reads, effect[k].read_parts |= data_parts(reads, 7);   /* (its operands inst loaded into registers) */
    for ( left = bytes, j = k - 1; j >= 0 && left > 0; --j )
      if ( effect[j].push )
      {
        /* the memory at the pushed address (PEA X: X; a register's address: the memory it points to), the callee's
           operand: read there (a store before it flows on), the destination stored */
        char memory[INV_LINE];
        if ( effect[j].pushed[0] == '#' )
          snprintf(memory, sizeof(memory), "%s", effect[j].pushed + 1);
        else
          snprintf(memory, sizeof(memory), "(%s)", effect[j].pushed);
        if ( left == bytes && result == -1 )
          effect[k].memory = 1, snprintf(effect[k].stored, sizeof(effect[k].stored), "%s", memory), effect[j].result_push = 1;
        snprintf(effect[j].sources, sizeof(effect[j].sources), "%s", memory);
        effect[j].push = 0;
        left -= strstr(lines[j], ".W\t") || strstr(lines[j], ".B\t") ? 2 : 4;
      }
    /* its writes its result's alone (the scratch registers it clobbers hold no value of the action): its register; a
       test's or comparison's (-2) D0, the template going on with "TST.W D0" (that line the test); memory none */
    effect[k].written = effect[k].written_parts = 0;
    if ( result == -2 )
      result = 0;
    if ( result >= 0 && result < 16 )
      effect[k].written = 1u << result, effect[k].written_parts = result < 8 ? 7u << 3 * result : 0;
  }
  later[n] = later_parts[n] = merge[n] = 0;
  survive[n] = 0xffffff;
  cc_later[n] = condition != 0;   /* the closing branch reads them */
  for ( k = n - 1; k >= 0; --k )
  {
    int r;
    /* a partial write (MOVE.B / .W, Scc) merges into the register's earlier value: "MOVEQ #0,D5 ; MOVE.B D0,D5" is
       one value, the MOVEQ's parts kept to the statement's end through the merge */
    survive[k] = survive[k + 1] & ~effect[k].written_parts;
    merge[k] = merge[k + 1];
    for ( r = 0; r < 8; ++r )
      if ( effect[k].written_parts >> 3 * r & 7 )
        merge[k] = (effect[k].written_parts >> 3 * r & 7) == 7 ? merge[k] & ~(1u << r) : merge[k] | 1u << r;
    later[k] = (later[k + 1] & ~effect[k].written) | effect[k].read;   /* read at or after line k, before written */
    later_parts[k] = (later_parts[k + 1] & ~effect[k].written_parts) | effect[k].read_parts;
    for ( r = 0; r < 16; ++r )
    {
      /* (going back: the reads counted since the next write; a line's own reads come before its write) */
      if ( k == n - 1 )
        read_count[r] = 0;
      reads_after[k][r] = read_count[r];
      if ( effect[k].written >> r & 1 )
        read_count[r] = 0;
      if ( (effect[k].read >> r & 1) && read_count[r] < 255 )
        ++read_count[r];
    }
    cc_later[k] = effect[k].cc_read || (cc_later[k + 1] && !effect[k].cc_write);
    /* the same for memory, by the operand's text: is the stored location read later (the store not the action's
       root: the value flows on, e.g. a return's "OR.L #k,_g ; MOVE.L _g,D0")? */
    {
      static char key[64];
      snprintf(key, sizeof(key), "%s", effect[k].stored), frame_key(key);
      void *found = key[0] ? tfind(key, &true_reads, by_text) : 0;
      stored_read_later[k] = key[0] && tfind(key, &read_later, by_text);
      reader[k] = found ? (short)((*(char **)found - pieces[0]) / INV_LINE) : -1;
      if ( key[0] )
        tdelete(key, &read_later, by_text), tdelete(key, &true_reads, by_text);
    }
    if ( effect[k].sources[0] )
    {
      /* each memory operand of the sources (split at the top-level commas) */
      char *t = pieces[k], *q;
      int depth = 0;
      snprintf(pieces[k], sizeof(pieces[k]), "%s", effect[k].sources);
      for ( q = t; ; ++q )
        if ( *q == '(' )
          ++depth;
        else if ( *q == ')' )
          --depth;
        else if ( (*q == ',' && !depth) || !*q )
        {
          int last = !*q;
          *q = 0;
          if ( strchr(t, '(') || t[0] == '_' || (t[0] >= '0' && t[0] <= '9') )
          {
            frame_key(t), tsearch(t, &read_later, by_text);
            if ( effect[k].result_push )
              tdelete(t, &true_reads, by_text);
            else
              tsearch(t, &true_reads, by_text);
          }
          if ( last )
            break;
          t = q + 1;
        }
    }
  }
  tdestroy(read_later, no_free), tdestroy(true_reads, no_free);
  {
    /* a rule template's loop inside the action (the copy templates' "$g / MOVE (r)+,(l)+ / DBF $1,$g", its label a line
       of the statement: join_template_rows, inv_backend_expand_rule_template_joins): the DBcc runs the body from its
       label again, so what the body reads is read after each of its lines before the DBcc (its post-increments live
       on), and the action ends at the DBcc unless the next line reads the pointers the body moved.  O(lines) per loop */
    int d, h, q;
    memset(loop_pointers, 0, sizeof(loop_pointers)), memset(loop_body, 0, sizeof(loop_body));
    for ( d = 0; d < n; ++d )
    {
      const char *comma = !strncmp(lines[d], "\tDB", 3) ? strrchr(lines[d], ',') : 0;
      size_t length = comma ? strcspn(comma + 1, "\n") : 0;
      for ( h = d - 1; comma && h >= 0; --h )
        if ( lines[h][0] != '\t' && lines[h][0] != '.' && !strncmp(lines[h], comma + 1, length) && (lines[h][length] == '\n' || !lines[h][length]) )
        {
          unsigned int reads = 0, parts = 0;
          for ( q = h; q <= d; ++q )
            reads |= effect[q].read, parts |= effect[q].read_parts;
          for ( q = h; q < d; ++q )
            later[q + 1] |= reads, later_parts[q + 1] |= parts, loop_pointers[d] |= (effect[q].read | effect[q].written) & 0x7f00, loop_body[q] = 1;
          loop_body[d] = 2;
          break;
        }
    }
  }
  for ( k = 0; k < n; ++k )
  {
    const LineEffect *e = &effect[k];
    unsigned int dead = e->written & ~later[k + 1] & 0x7f00;   /* an address register written, not read later */
    int r;
    /* a store inside a drop region (".++" ... ".+-") is crunch's: a spill of backend_materialize_expression
       (0042101d) or a stack pop of emit_stack_pop (00474913), never an action's root */
    if ( e->marker )
      region = lines[k][2] == '+';   /* ".++" (".-+" kept by keep_drop_region 00466712) opens, ".+-" (".--") closes */
    in_region[k] = (char)region;
    for ( r = 0; r < 8; ++r )
    {
      unsigned int parts = e->written_parts >> 3 * r & 7;
      if ( parts && !(parts & later_parts[k + 1] >> 3 * r) && !((parts & survive[k + 1] >> 3 * r) && (merge[k + 1] >> r & 1)) )
        dead |= 1u << r;   /* a data register none of whose written parts a later line reads or a later partial write keeps */
    }
    root[k] = !region && !e->marker && !(e->cc_write && cc_later[k + 1]) && !(k + 1 < n && (loop_pointers[k] & effect[k + 1].read)) && loop_body[k] != 1
              && ((e->memory && !stored_read_later[k]) || dead || (e->test && !e->memory));   /* (a template's DBcc: its
              counter dead after the loop by design; the action goes on when the next line reads the pointers its body
              moved, the template's tail "DBF $1,$g / MOVE.W ($r:1),($l:1)") */
  }
  for ( k = 1; k < n && !inv_rules_off("split_calls_junction_root"); ++k )
    if ( !strncmp(lines[k], ".R", 2) || !strncmp(lines[k], ".S", 2) )
    {
      /* (a junction, a tail taken back into its predecessor (opt_tail's inverse, inv_opt_tail_generate_rows' ".R"): the
         tail's code began at split_tail's label, a statement of its own, so the code before it ends an action
         (the recorded example' `Dir |= 2` (BSET #1,D7) before the copy of `Gdata.Line_Dir = Dir` reading D7; traced:
         the original compiler trace analysis/phase12/traces/switch-tail-branch-v1.txt: `_12 BSET #1,D7`
         then `_22 MOVE.B D7,_Gdir`, the label between; switch split_calls_junction_root).  A ".S" (the copy's next
         statement, inv_opt_tail_generate_rows': the predecessor's own statement, its mark gone) the same: a statement's
         actions end at its end.  O(lines)) */
      int j = k - 1;
      while ( j > 0 && lines[j][0] == '.' )
        --j;
      if ( lines[j][0] == '\t' )
        root[j] = 1;
    }
  if ( !inv_rules_off("split_calls_declared_root") )
  {
    /* a declared variable's register written whole whose next access only reads it: the variable's assignment ends an
       action.  remove_sides 00457e30 splits an assignment off the expression holding it (`RNEXTL = RLH = x` is two
       actions), and an action computing into the home changes it only in place ("OP src,$l"; a value needing more
       is computed in a scratch register and moved in), so no line of that action reads the home without writing it
       (traced: the original compiler trace analysis/phase12/traces/nested-home-v1.txt).  A saved register
       (0x7cfc, as the condition's variable write below): a scratch one the declarations name is a candidate's
       (SDS debug records's CANDIDATES), an index or a value an action computes in.  next[r]: 1 the next access of register r
       only reads it, 2 it writes it.  An opt_freq 00401cb0 temporary of an expression is such a binding too
       (alloc_expression 00403754 gives it a saved register no declaration names; its assignment, the AF_SPLIT action
       before the first reader's, ASSIGN(temp, e) codexp prints "... MOVE.L D0,A4", the readers "(A4)"; traced:
       the original compiler trace analysis/phase12/traces/expression-temporary-v1.txt): a saved
       register no variable is declared in and shift_register 00447709 gave no scratch binding (inv_split_calls_shifted),
       written whole and next only read, ends the temporary's action when a binding holds it past the statement (the
       caller's inv_split_calls_bindings: the registers live after it; codexp's intermediates in a free saved register,
       `MOVE.W D1,D2 / MULU.W #15,D2 / SUB.L D2,D0`, die in it) (switch split_calls_temporary_root).  O(lines x 16) */
    int next[16], r;
    unsigned int roots = declared | (inv_rules_off("split_calls_temporary_root") ? 0u : inv_split_calls_bindings & ~declared & ~inv_split_calls_shifted);
    memset(next, 0, sizeof(next));
    for ( k = n - 1; k >= 0; --k )
    {
      const LineEffect *e = &effect[k];
      unsigned int whole = e->written & 0xff00;
      for ( r = 0; r < 8; ++r )
        if ( (e->written_parts >> 3 * r & 7) == 7 )
          whole |= 1u << r;
      for ( r = 0; r < 15; ++r )
        if ( (whole & roots & 0x7cfc) >> r & 1 && next[r] == 1 && !in_region[k] && !e->marker && !(e->cc_write && cc_later[k + 1]) && !loop_body[k] )
          root[k] = 1;
      for ( r = 0; r < 16; ++r )
        if ( (e->written | e->read) >> r & 1 )
          next[r] = e->written >> r & 1 ? 2 : 1;
    }
  }
  if ( !inv_rules_off("split_calls_assignment_chain") )
  {
    /* an assignment's value assigned (`a = b = v`): remove_sides 00457e30 splits the inner assignment off, its action
       b = v, then a = b reading b's location again (traced: the original compiler trace
       analysis/phase12/traces/assignment-chain-v1.txt: MOVE.L #0,_Tavg / MOVE.L _Tavg,_Yavg / MOVE.L _Yavg,_Xavg, three
       actions); no action's own line stores a location its next line moves on whole, so such a store ends an action.
       The next line past opt_freq temporaries' loads (a constant or an address into a register: genblk 004479d4's action
       2 before the reader's, `MOVE.L #0,(A5) / MOVE.L #_Xbase,A0 / MOVE.L (A5),(A0)` of floats; traced:
       the original compiler trace analysis/phase12/traces/chain-temporaries-v1.txt).  The inner
       assignment's value an internal function's (`cal.s = g = 30.0 / x`): the helper writes g through its last pushed
       address, its call the store (the whole object, any size), then cal.s = g moves g's halves; a symbol's or a
       pointer's destination, no frame slot (crunch's own there, backend_materialize_expression 0042101d's: a helper's
       operand) (switch
       split_calls_helper_chain; traced: the original compiler trace
       analysis/phase12/traces/helper-chain-v1.txt, the recorded example's CAL.XANGLE_SENS = XANGLE_SENS = 30.0 / x3).
       The compiler's ".STK" note (no bytes) aside.  O(lines) */
    for ( k = 0; k + 1 < n; ++k )
    {
      int j = k + 1, helper = !strncmp(lines[k], "\tBSR\t", 5) || !strncmp(lines[k], "\tJSR\t", 5);
      while ( j + 1 < n && ((effect[j].address_load && destination[j] >= 0) || !strncmp(lines[j], "\t.STK", 5)) )
        ++j;
      if ( effect[k].memory && effect[k].stored[0] && !effect[k].push && !effect[k].call && !in_region[k] && !effect[k].marker
           && !loop_body[k] && !strncmp(lines[j], "\tMOVE.", 6)
           && ((strchr(lines[k], '.') && strchr(lines[k], '.')[1] == lines[j][6])
               || (helper && strncmp(effect[k].stored, "%-_998", 6) && strncmp(effect[k].stored, "{%-_998", 7) && !inv_rules_off("split_calls_helper_chain")))
           && !strcmp(effect[j].sources, effect[k].stored)
           && !(unhomed_frame_slot(effect[k].stored) && !effect[j].memory && !inv_rules_off("split_calls_materialized_slot")) )
        root[k] = 1;   /* (not a slot no variable homes moved into a register: inst 0044db64's last gasp (at 572-643)
                          materializes a helper's operand there, backend_materialize_expression 0042101d's store and the
                          retry's load one action, `MOVE.L D7,%-_998-0x10(A7) / MOVE.L %-_998-0x10(A7),D0` before
                          __sltod; traced: the original compiler trace
                          analysis/phase12/traces/materialized-slot-v1.txt; the recorded example) */
      if ( !root[k] && k >= 1 && j + 1 < n && effect[k - 1].memory && effect[k - 1].stored[0] && effect[k].memory && effect[k].stored[0]
           && double_store_pair(lines[k - 1], lines[k]) && double_store_pair(lines[j], lines[j + 1]) && !in_region[k] && !effect[k].marker
           && !loop_body[k] && !strcmp(effect[j].sources, effect[k - 1].stored) && !strcmp(effect[j + 1].sources, effect[k].stored)
           && !inv_rules_off("split_calls_chain_halves") )
        root[k] = 1;   /* (an 8-byte value's chain, `a = b = 0.0` of doubles: b's assignment two stores, one inst call
                          (double_store_pair), a's copy of b's halves the next action, its first line reading the first
                          half; traced: the original compiler trace analysis/phase12/traces/double-chain-v1.txt,
                          the recorded example's five frame doubles) */
    }
  }
  if ( getenv("INV_SPLIT_DEBUG") )
    for ( k = 0; k < n; ++k )
    {
      /* (diagnostics: each line's effect the decisions below read) */
      char text[INV_LINE + 120];
      extern int write(int fd, const void *buffer, unsigned int size);
      snprintf(text, sizeof(text), "SPLITDBG %d root %d memory %d stored [%s] read_later %d region %d loop %d push %d | %s", k, root[k],
               effect[k].memory, effect[k].stored, stored_read_later[k], in_region[k], loop_body[k], effect[k].push, lines[k]);
      if ( !strchr(text, '\n') )
        strcat(text, "\n");
      write(2, text, (unsigned int)strlen(text));
    }
  for ( k = 0; k < n && count < max; ++k )
  {
    const LineEffect *e = &effect[k];
    int r, end = 0;
    static char asm_text[INV_LINE + 32];
    if ( !in_region[k] && inv_add_asm_action_generate(lines[k], asm_text, (int)sizeof(asm_text)) )
    {
      /* (an asm statement's line: add_asm_action 004083a1's action of its own (kind 4), genblk 004479d4 prints its text
         between the actions as it is; the emission before it closed) */
      if ( k > start && count < max - 1 )
        ends[count] = k, roles[count++] = role;
      ends[count] = k + 1, roles[count++] = INV_EMISSION_PLAIN;
      start = k + 1, role = INV_EMISSION_PLAIN, after_call = 0, pending_reader = -1;
      continue;
    }
    if ( e->call )
    {
      role = role == INV_EMISSION_ARGUMENT ? INV_EMISSION_CALL_ARGUMENT : INV_EMISSION_CALL, after_call = 1;
      end = !(later_parts[k + 1] & 7) && (k + 1 >= n || !(effect[k + 1].pop || effect[k + 1].marker));   /* no pop, result unread */
    }
    else if ( e->push && pending_reader > k && !inv_rules_off("split_calls_nested_float_call") )
      ;   /* (a push whose emission stored earlier a value (a helper's result in a frame slot) a line after it reads: a
             call's argument crunch pushes inside a larger action: find_argument_sequence 0045a44b stops at a binary
             operation of floating classes (float_classes_allowed), no PUSH action split off; the action's earlier
             helper results, stored to frame slots, are read after the call: the recorded example' `abs(I[0]) + I[1] /
             60.0 + n[2] / 3600.0`, the __divd's before abs's push; switch split_calls_nested_float_call, traced:
             the original compiler trace analysis/phase12/traces/nested-float-call-v1.txt) */
    else if ( e->push )
      role = role == INV_EMISSION_CALL ? INV_EMISSION_CALL_ARGUMENT : INV_EMISSION_ARGUMENT,
      end = !(k + 1 < n && effect[k + 1].push && (second_half(e->pushed, effect[k + 1].pushed) || loaded_halves(lines, k, e->pushed, effect[k + 1].pushed)));
    else if ( k == start && e->address_load && (r = destination[k]) >= 0
              && ((((r >= 2 && r <= 7) || (r >= 10 && r <= 14)
                    || ((inv_split_calls_shifted >> r & 1)
                        && (r == 0 || r == 8 || !(later[k + 1] >> (r - 1) & 1)
                            || ((inv_split_calls_shifted >> (r - 1) & 1) && !inv_rules_off("split_calls_shifted_pair")))))
                   && !(declared >> r & 1))
                  || ((inv_split_calls_temporary_webs >> r & 1) && r != 15 && !inv_rules_off("split_calls_owner_temporary"))) )
      role = INV_EMISSION_TEMPORARY, end = 1;   /* (a web the owners found no variable's though a declaration names the
                    register: shift_register 00447709 gives D0 / D1 to a variable and, at other lines, to an opt_freq
                    temporary, the recorded example's cached addresses beside dummy and temp, switch
                    split_calls_owner_temporary; the register's name after the placeholders are substituted; D0 / A0
                    read after D1's / A1's load is no code's own when the shift gave it a temporary too: no code of
                    the function uses it then, so the code's own load would have taken it, switch
                    split_calls_shifted_pair, traced: the original compiler trace the recorded example) */
    else if ( after_call && (e->pop || e->marker) )
      end = !(later_parts[k + 1] & 7) && (k + 1 >= n || !(effect[k + 1].pop || effect[k + 1].marker));   /* the result unread */
    else if ( e->memory && !e->call && !strncmp(lines[k], "\tMOVE.", 6) && lines[k][7] == '\t' && (lines[k][8] == 'D' || lines[k][8] == 'A')
              && stored_read_later[k] && (!strncmp(e->stored, "%-_998", 6) || !strncmp(e->stored, "{%-_998", 7)) && k + 1 < n && !effect[k + 1].call
              && spilled_before_call(lines, effect, k, n) && !inv_rules_off("split_calls_spill_store") )
      end = 1;   /* (an operand's value spilled before a later call: crunch 00421eaf's ccm_spill_all_temporaries 004211db
                    stores the busy register to a frame slot (backend_materialize_expression 0042101d), the operation
                    reads the slot after the call; the call's argument pushes begin the next part, the slot the
                    temporary the core merges at the output: `bcd_hex(rtc.h) * 3600 + bcd_hex(rtc.m) * 60`, traced:
                    the original compiler trace the recorded example, the recorded example) */
    else if ( subexpression_temporary(effect, reads_after[k], declared, k, n, in_region[k] || loop_body[k]) )
      end = 1;   /* (local_subexpressions 00475cc0's temporary: its assignment an action of its own before the statement's) */
    else if ( root[k] && !(k + 1 < n && double_store_pair(lines[k], lines[k + 1])) )
      end = 1;   /* a root: a store, a value or a test no later line reads (a comma's hoisted effect); an 8-byte
                    assignment's first store none (its second one in the same inst call) */
    if ( role != INV_EMISSION_TEMPORARY )
      waiting &= ~e->read;
    if ( end && role != INV_EMISSION_TEMPORARY && (waiting & later[k + 1]) && !inv_rules_off("split_calls_temporary_reader") )
      end = 0;   /* (an opt_freq temporary's load is an action alloc_expression 00403754 inserts at its binding's event
                    (bb_acexp 004082c2, ins_action2 before the action there): its first reader's; so the action after a
                    run of such loads reads each of them, the lines up to the last first read one action:
                    `TILTX = TILTY = ... = 0` is MOVE.L #_TILTX,A4 / MOVE.L #_TILTY,A3 / CLR.L (A3) / CLR.L (A4)
                    (the recorded example), two statements load each before its own.  Traced:
                    the original compiler trace analysis/phase12/traces/temporary-reader-v1.txt) */
    if ( end && root[k] && k > start )
    {
      /* (an action's lines feed its root: codexp 00421c63 prints each action's crunch whole, and crunch / inst's lines
         before the root compute what the later ones read; so a line whose written registers no later line up to the
         root reads is no line of the root's action but ends an earlier one, a value a later action reads: remove_sides
         00457e30's temporary of a postfix value, `t = n` before `n -= 1` and the test of t; traced:
         the original compiler trace analysis/phase12/traces/postdec-condition-v1.txt) */
      unsigned int reads = e->read, r2;
      int j, splits[64], ns = 0;
      for ( r2 = 0; r2 < 8; ++r2 )
        if ( (e->written >> r2 & 1) && (e->written_parts >> 3 * r2 & 7) != 7 )
          reads |= 1u << r2;   /* (a partial write keeps the register's other parts: the earlier value goes on) */
      for ( j = k - 1; j >= start; --j )
      {
        const LineEffect *f = &effect[j];
        if ( f->written && !(f->written & reads) && !(f->written & 0x8000) && !f->memory && !f->push && !f->call && !f->marker && !f->pop
             && !loop_body[j] && ns < 64 )   /* (a template loop's body: its DBcc's action) */
          splits[ns++] = j;
        reads |= f->read;
        for ( r2 = 0; r2 < 8; ++r2 )
          if ( (f->written >> r2 & 1) && (f->written_parts >> 3 * r2 & 7) != 7 )
            reads |= 1u << r2;
      }
      while ( ns > 0 && count < max - 1 )
      {
        j = splits[--ns];
        ends[count] = j + 1, roles[count++] = role == INV_EMISSION_PLAIN ? INV_EMISSION_PLAIN : role;
        start = j + 1;
      }
    }
    if ( effect[k].memory && stored_read_later[k] && reader[k] > pending_reader )
      pending_reader = reader[k];
    if ( end || k == n - 1 )
    {
      waiting = role == INV_EMISSION_TEMPORARY && destination[k] >= 0 ? waiting | 1u << destination[k] : 0;
      ends[count] = k + 1, roles[count++] = role;
      start = k + 1, role = INV_EMISSION_PLAIN, after_call = 0, pending_reader = -1;
    }
  }
  if ( condition && count && count < max )
  {
    /* the condition: the last emission's lines after its last root (a store no later line reads), push or variable
       write; a store the condition reads again too (an assignment the condition held: split off before it).  A variable write: a
       register outside the scratch ones a binding holds, or a declared one the line modifies in place (a for loop's `i++` in a scratch
       register shift_register 00447709 gave the variable): bb_ebcc 00408da0 gives the condition to remove_sides 00457e30,
       which splits every assignment off, so condition_code's lines modify no variable */
    int first = count > 1 ? ends[count - 2] : 0, last_root = -1;
    unsigned int held = inv_rules_off("split_calls_condition_scratch_saved") ? 0x7cfcu : 0x7cfcu & (declared | inv_split_calls_bindings);
      /* (a saved register a binding holds: a declared variable's or one live past the statement; another is the
         condition's own intermediate, crunch's choice of a free register (the recorded example's index in D2 under
         the double compare's helpers, MOVEQ.L #0,D2 / MOVE.B D7,D2, MOVEM saving D2; traced:
         the original compiler trace analysis/phase12/traces/condition-saved-scratch-v1.txt),
         switch split_calls_condition_scratch_saved) */
    for ( k = first; k < ends[count - 1]; ++k )
      if ( (effect[k].memory && root[k]) || effect[k].push || (effect[k].written & held) || (effect[k].written & effect[k].read & declared)
           || (effect[k].memory && stored_read_later[k] && !effect[k].push && !effect[k].call && !in_region[k] && !effect[k].marker
               && !loop_body[k] && k + 1 < ends[count - 1] && effect[k].stored[0]
               && (!strncmp(lines[k + 1], "\tCMP", 4) || !strncmp(lines[k + 1], "\tTST", 4)) && strstr(effect[k + 1].sources, effect[k].stored)
               && !inv_rules_off("split_calls_condition_store")) )
        last_root = k;   /* (a call the condition prints; a store whose location the condition's compare or test reads
                            next: the assignment remove_sides split off it, `if (++x > 8)` ADDQ.B #1,(A5) then CMP.B #8,(A5) (traced:
                            the original compiler trace analysis/phase12/traces/condition-store-v1.txt)) */
    if ( last_root < 0 )
      roles[count - 1] = INV_EMISSION_CONDITION;
    else if ( last_root + 1 < ends[count - 1] )
    {
      ends[count] = ends[count - 1], roles[count] = INV_EMISSION_CONDITION;
      ends[count - 1] = last_root + 1;
      ++count;
    }
  }
  return count;
}

/* the bytes a line pushes (a call's argument: split_calls' PUSH, crunch 00421eaf printing the PUSH rules' "MOVE.<s>
   ...,-(A7)", "CLR.<s> -(A7)" or "PEA ..."; a byte or word push takes 2 bytes; a structure's "SUB.L #n,A7" (SUBQ to
   8), the room its block copy fills after it: traced in inverse-tests/test_real_stack_pop.c, synthetic-sides.i's
   mkbig2 argument `SUB.L #0x20,A7 / MOVE.L A7,A1 / MOVE.L #(0x20/4)-1,D0 / MOVE.L (A0)+,(A1)+ / DBF`), 0 for another
   line.  O(the line) */
int inv_split_calls_line_push(const char *line)
{
  static char named[INV_LINE + 64];
  char number[32], tail[8];
  const char *dot;
  LineEffect e;
  snprintf(named, sizeof(named), "%s", line);
  inv_lines_register_names(named);
  if ( (sscanf(named, "\tSUB.L\t#%31[0-9A-Fa-fx],A%7s", number, tail) == 2 || sscanf(named, "\tSUBQ.L\t#%31[0-9],A%7s", number, tail) == 2)
       && !strncmp(tail, "7", 2) )
    return (int)strtol(number, 0, 0);
  e = line_effect(named);
  if ( !e.push )
    return 0;
  if ( !strncmp(named, "\tPEA\t", 5) )
    return 4;
  if ( strncmp(named, "\tMOVE.", 6) && strncmp(named, "\tCLR.", 5) )
    return 0;
  dot = strchr(named, '.');
  return dot[1] == 'L' ? 4 : 2;
}

/* The register a common subexpression's temporary assignment ending at line k of a statement's lines writes
   (subexpression_temporary over the lines' effects: local_subexpressions 00475cc0's action), 0 none: the generation of
   that action takes the register as a variable's (the allocator's binding of make_temporary's temporary), crunch
   computing into it (the destination register's ASSIGN).  O(lines x 16) */
unsigned int inv_split_calls_subexpression_register(char (*lines)[INV_LINE], int n, unsigned int declared, int k)
{
  static LineEffect effect[256];
  unsigned char reads[16];
  unsigned int done = 0;
  int g, r;
  if ( k < 0 || k >= n || n > 256 )
    return 0;
  for ( g = k; g < n; ++g )
  {
    static char named[INV_LINE + 64];
    snprintf(named, sizeof(named), "%s", lines[g]);
    inv_lines_register_names(named);
    effect[g] = line_effect(named);
  }
  memset(reads, 0, sizeof(reads));
  for ( g = k + 1; g < n; ++g )
    for ( r = 0; r < 16; ++r )
      if ( !(done >> r & 1) )
      {
        reads[r] += (effect[g].read >> r & 1) && reads[r] < 255;
        if ( effect[g].written >> r & 1 )
          done |= 1u << r;
      }
  if ( !subexpression_temporary(effect, reads, declared, k, n, 0) )
    return 0;
  for ( r = 2; r < 14; ++r )
    if ( r != 8 && r != 9 && (effect[k].written >> r & 1) && !(declared >> r & 1) && reads[r] >= 2 )
      return 1u << r;
  return 0;
}
