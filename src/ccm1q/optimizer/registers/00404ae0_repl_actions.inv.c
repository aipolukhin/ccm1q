/* Inverse of opt_freq's changes to a function's actions, from the code of repl_actions
   (00404ae0), repl_local (004054bc), repl_param (004055af) and the lifetime labels of
   add_location_life (004518f0):

     repl_actions: every expression action's tree (kinds 1, 0x1c) through repl_tree at its
       statement's index, a temporary or parameter load's (2, 3) at the next index, every
       exit tree (3-5); an exit 6 becomes 4 returning the frame result (its records:
       get_ian_asn, allocate_frame_slot, frame_off; Phase 3: s30's returns without a value);
     repl_local: a local declaration (18) becomes a home note in place (10: class 1 its
       register, storage 97; class 2 its frame offset negated, an offset in +4; class 4
       none, unused), or a nop (20, the entry kept at +0x18) for a variant (storage 102)
       with a location (+4);
     repl_param: a parameter declaration's next action, 20 (a register parameter) or 21 (a
       promoted parameter's conversion), becomes a parameter load (3: ASSIGN(REG,
       INDIRECT(frame)) from 20; ASSIGN(home, CONVERT(INDIRECT(frame as promoted))) from
       21), or 20 for a parameter without a location;
     allocfreq's mark_register_lives (0040696f) and mark_frame_lives (00406aaa): a
       variant's location changes through add_location_life: a lifetime label (5, class
       81) and its home note (10: class 1 register, 2 frame, 5 dead) inserted at the
       event (ins_action2);
     the temporary loads (2: ASSIGN(REG, value)) inserted before their uses.

   inv_opt_freq undoes them on a chain (inverse.h): each tree through inv_repl_auto with
   the homes the notes before it give (in order) and the temporary loads reaching it (the
   flow's successors; a register holds one load's value along every path), then the
   actions: a note naming a fixed local (storage 97 or 96) or class 4 is its declaration
   again, a nop holding a variant's entry too; the lifetime labels, the variants' notes
   and the temporary loads go; a parameter load is the 21 it was when its value is
   converted, else the 20. */
#include "ccm1q_raw.h"
#include "inverse.h"

/* the note's entry, as the test's repl_note_entry: the local of the note's name (storage
   96, 97 or 102) whose own location is the note's (a variant's: its location record at
   the statement), else the newest; a dead or unused note's the one with a home now */
static int note_location(int entry, int note_class, int note_value, int statement)
{
  unsigned char storage = *(unsigned char *)(entry + 0x14);
  int value = note_class == 2 ? -note_value : note_value, wanted = note_class == 1 ? 1 : 2;
  int *record, located = 0;
  if ( note_class != 1 && note_class != 2 && note_class != 3 )
    return 0;
  if ( storage == 97 )
    return note_class == 1 && *(int *)(entry + 4) == value;
  if ( storage == 96 )
    return note_class != 1 && *(int *)(entry + 4) == value;
  /* the variant's location at the note: the last record not after the statement after
     it (get_local_data's walk) */
  for ( record = *(int **)entry; record && *((unsigned char *)record + 20) == 81 && record[11] <= statement + 1; record = (int *)*record )
  {
    int location = record[1] & 0xFFFFFFF | ((record[1] & 0x8000000) ? 0xF0000000 : 0);
    located = ((record[1] >> 28) & 7) == wanted && location == value;
  }
  return located;
}

static int note_entry(const InvFlowItem *x, const InvHomes *h)
{
  int entries[16], m = inv_ccm_symbol_text_entries((const char *)x->ident, entries, 16), e, found = 0, locals = 0, located = 0;
  for ( e = 0; e < m; ++e )
  {
    unsigned char storage = *(unsigned char *)(entries[e] + 0x14);
    if ( storage == 96 || storage == 97 || storage == 102 )
    {
      if ( !locals++ )
        found = entries[e];
      if ( (x->note_class == 4 || x->note_class == 5 ? inv_repl_auto_homes_has(h, entries[e])
                                                       : note_location(entries[e], x->note_class, x->note_value, x->statement))
           && !located++ )
        found = entries[e];
    }
  }
  return found;
}

/* a block's successors (find_block_predecessors' cases): exit 1 the next block; 2, 4, 6,
   7 the target; 3 the target and the next; 5 the target and the case blocks */
static int successors(const InvFlow *f, int b, int *out)
{
  const InvFlowBlock *fb = &f->block[b];
  int n = 0, k;
  switch ( fb->exit )
  {
    case 1:
      out[n++] = b + 1;
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      out[n++] = fb->target;
      break;
    case 3:
      out[n++] = fb->target;
      out[n++] = b + 1;
      break;
    case 5:
      out[n++] = fb->target;
      for ( k = 0; k < fb->cases; ++k )
        out[n++] = f->case_block[fb->case_first + k];
      break;
    default:
      break;
  }
  return n;
}

#define LOADS 1024
static InvHomes homes;
static InvTree *load_value, undone;   /* (load_value on the heap: inv_chain_trees) */
static short gen[INV_FLOW_BLOCKS][16], in[INV_FLOW_BLOCKS][16], out_[INV_FLOW_BLOCKS][16];   /* load + 1, 0 none, -1 two loads meet */
static int note_entries[INV_FLOW_ITEMS], succ[INV_FLOW_CASES + 2];

/* a temporary load's register and loaded value, or -1 */
static int load(const InvChain *c, const InvFlowItem *x, InvTree *value)
{
  const InvTree *t;
  if ( x->tree < 0 )
    return -1;
  t = &c->tree[x->tree];
  if ( t->root < 0 || t->node[t->root].opcode != OP_ASSIGN || t->node[t->node[t->root].left].opcode != OP_REG )
    return -1;
  inv_make_binary_folded_subtree(t, t->node[t->root].right, value);
  return t->node[t->node[t->root].left].value;
}

static int is_action(const InvFlowItem *x, int kind)
{
  return x->kind == INV_IT_ACTION && x->value == kind;
}

/* types alike but for the volatile and const qualifiers */
static int alike(const InvType *x, const InvType *y)
{
  return (x->kind_qualifiers & ~0xc0) == (y->kind_qualifiers & ~0xc0) && x->derivation_count == y->derivation_count
         && x->derivation_index == y->derivation_index && x->derivation_table == y->derivation_table;
}

/* how consistently the front end types an undone tree: a variable's read has its
   declared type (make_indirection of make_variable_node's address), an assignment its
   left's (make_assignment); one point per node so typed */
static int typing_score(const InvTree *t, int i)
{
  const InvTreeNode *n;
  int score = 0;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( n->opcode == OP_INDIRECT && n->left >= 0 && t->node[n->left].opcode == OP_VARIABLE && n->kind >= 0
       && !(n->kind & (INV_KIND_SET | INV_KIND_RETYPED)) && inv_ccm_symbol_text_known(t->node[n->left].value)
       && alike(inv_inst_kind_type(n->kind), (const InvType *)(t->node[n->left].value + 0x18)) )
    ++score;
  if ( n->opcode >= OP_ASSIGN && n->opcode <= OP_MOD_ASSIGN && n->left >= 0 && n->kind == t->node[n->left].kind )
    ++score;
  return score + typing_score(t, n->left) + typing_score(t, n->right);
}

/* an item's alternatives each undone with the homes as they are; the best typed kept
   (the first of the best), the homes advanced by it */
static InvHomes trial_homes, best_homes;
static InvTree trial_tree;
static int undo_alternatives(InvChain *c, InvFlowItem *x, InvHomes *h, InvTree *out)
{
  int a, best = -1, best_score = -1;
  for ( a = 0; a < x->alternatives; ++a )
  {
    const InvTree *t = &c->tree[x->tree + a];
    int score;
    trial_homes = *h;
    if ( t->root < 0 || !inv_repl_auto(t, &trial_homes, &trial_tree) )
      continue;
    score = typing_score(&trial_tree, trial_tree.root);
    if ( score > best_score )
      best = a, best_score = score, *out = trial_tree, best_homes = trial_homes;
  }
  if ( best < 0 )
    return 0;
  *h = best_homes;
  x->alternatives = 1;
  return 1;
}

int inv_opt_freq(InvChain *c, int *trees, int *undone_count)
{
  InvFlow *f = &c->flow;
  int b, k, r, loads = 0, changed, ok = 1;
  if ( !load_value )
    load_value = inv_chain_trees(LOADS);
  /* pass A, in order: each temporary load's value undone with the homes before it */
  inv_repl_auto_homes_clear(&homes);
  for ( b = 0, k = 0; b < f->nblocks; ++b )
  {
    for ( r = 0; r < 16; ++r )
      gen[b][r] = 0;
    for ( ; k < f->nitems && f->item[k].block == b; ++k )
    {
      InvFlowItem *x = &f->item[k];
      int e;
      if ( is_action(x, 10) && (e = note_entry(x, &homes)) )
        inv_repl_auto_homes_note(&homes, x->note_class, x->note_value, e);
      else if ( is_action(x, 19) && (e = x->ident) && *(unsigned char *)(e + 0x14) == 96 )
        inv_repl_auto_homes_note(&homes, 3, *(int *)(e + 4), e);   /* a parameter in the frame (repl_param keeps its record) */
      else if ( is_action(x, 2) && loads < LOADS && (r = load(c, x, &undone)) >= 0 && r < 16 )
      {
        inv_repl_auto_homes_temporary(&homes, r, &undone);
        load_value[loads] = homes.temp_value[r];
        gen[b][r] = ++loads;
      }
    }
  }
  /* the loads reaching each block */
  for ( b = 0; b < f->nblocks; ++b )
    for ( r = 0; r < 16; ++r )
      in[b][r] = 0, out_[b][r] = gen[b][r];
  do
  {
    changed = 0;
    for ( b = 0; b < f->nblocks; ++b )
    {
      int n = successors(f, b, succ), q;
      for ( q = 0; q < n; ++q )
      {
        int t = succ[q];
        if ( t < 0 || t >= f->nblocks )
          continue;
        for ( r = 0; r < 16; ++r )
        {
          short v = out_[b][r], i = in[t][r], merged = !i ? v : !v || v == i ? i : -1;
          if ( merged != i )
          {
            in[t][r] = merged, changed = 1;
            if ( !gen[t][r] )
              out_[t][r] = merged;
          }
        }
      }
    }
  }
  while ( changed );
  /* pass B, in order: each tree undone with the homes before it and the loads reaching it */
  inv_repl_auto_homes_clear(&homes);
  *trees = *undone_count = 0;
  for ( b = 0, k = 0; b < f->nblocks; ++b )
  {
    InvFlowBlock *fb = &f->block[b];
    for ( r = 0; r < 16; ++r )
    {
      homes.temp[r] = in[b][r] > 0;
      if ( in[b][r] > 0 )
        homes.temp_value[r] = load_value[in[b][r] - 1], homes.temp_stamp[r] = ++homes.stamp;
    }
    for ( ; ; ++k )
    {
      int is_exit = k >= f->nitems || f->item[k].block != b, e, t;
      InvFlowItem *x = is_exit ? 0 : &f->item[k];
      if ( x )
        note_entries[k] = 0;
      if ( x && is_action(x, 10) )
      {
        if ( (e = note_entries[k] = note_entry(x, &homes)) )
          inv_repl_auto_homes_note(&homes, x->note_class, x->note_value, e);
      }
      else if ( x && is_action(x, 19) && (e = x->ident) && *(unsigned char *)(e + 0x14) == 96 )
        inv_repl_auto_homes_note(&homes, 3, *(int *)(e + 4), e);
      else if ( x && is_action(x, 2) )
      {
        if ( (r = load(c, x, &undone)) >= 0 && r < 16 )
          inv_repl_auto_homes_temporary(&homes, r, &undone);
      }
      else if ( (t = x ? (x->kind == INV_IT_EXPR ? x->tree : -1) : fb->exit >= 3 && fb->exit <= 5 ? fb->exit_tree : -1) >= 0
                || (x && x->kind == INV_IT_EXPR) )
      {
        ++*trees;
        if ( x && x->alternatives > 1 && t >= 0 )
        {
          if ( undo_alternatives(c, x, &homes, &undone) )
          {
            c->tree[t] = undone;
            ++*undone_count;
          }
          else
            ok = 0;
        }
        else if ( t >= 0 && c->tree[t].root >= 0 && inv_repl_auto(&c->tree[t], &homes, &undone) )
        {
          c->tree[t] = undone;
          ++*undone_count;
        }
        else
          ok = 0;
      }
      if ( is_exit )
        break;
    }
  }
  /* the actions back */
  for ( k = 0; k < f->nitems; )
  {
    InvFlowItem *x = &f->item[k];
    int e = is_action(x, 10) ? note_entries[k] : 0;
    unsigned char storage = e ? *(unsigned char *)(e + 0x14) : 0;
    if ( (x->kind == INV_IT_LABEL && x->value == 81) || is_action(x, 2)
         || (is_action(x, 10) && !(x->note_class == 4 || ((x->note_class == 1 || x->note_class == 2) && (storage == 97 || storage == 96)))) )
    {
      int q;
      inv_chain_remove(c, k);
      for ( q = k; q < f->nitems; ++q )
        note_entries[q] = note_entries[q + 1];
      continue;
    }
    if ( is_action(x, 10) )
      x->value = 18, x->ident = e, x->note_class = x->note_value = 0;
    else if ( is_action(x, 20) && inv_ccm_symbol_text_known(x->ident) && *(unsigned char *)(x->ident + 0x14) == 102 )
      x->value = 18;
    else if ( is_action(x, 3) )
    {
      const InvTree *t = x->tree >= 0 ? &c->tree[x->tree] : 0;
      x->value = t && t->root >= 0 && t->node[t->root].right >= 0 && t->node[t->node[t->root].right].opcode == OP_CONVERT ? 21 : 20;
      x->tree = -1, x->ident = 0;
    }
    ++k;
  }
  return ok;
}

/* The trace inverse of repl_actions, from its code: over the blocks (the list from the
   argument) and each block's actions (+0x10, by next), each action counting the poll counter
   (poll_break at 50 or more); an expression action (1, 0x1c) sets the event index (its
   statement's +0x18) and has its tree replaced (repl_tree, allow 1); a temporary or parameter
   load (2, 3) at the next index (allow 0); a statement (4, 0x17, 0x1d, 0x1e) sets the index; a
   local declaration (0x12) through repl_local (its kind changes there: its record tells it); a
   parameter (0x13) through repl_param (it changes the NEXT action's kind, read after); the
   others skipped; an unknown kind an internal error.  Each block's exit: 3..5 its tree
   replaced (+0x30, allow 1) at the index; 6 made 4 returning the frame result (the registers
   kept around: get_ian_asn, allocate_frame_slot of the return type, frame_off, set_ian_asn).
   So the blocks after and the trace give the calls' count and which exits were 6
   (inv_repl_actions_member: 1, 0, or -1 for the internal error). */
extern InvType return_type_actions __asm__("DAT_004bd680");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int tree_record(const InvDriverCall *calls, int count, int k, unsigned int event_index, unsigned int tree, int allow_direct)
{
  return record_is(calls, count, k, INV_DRIVER_REPL_TREE, event_index) && calls[k].b == tree && calls[k].c == (unsigned int)allow_direct;
}

int inv_repl_actions_member(const void *blocks, const InvDriverCall *calls, int count, unsigned int *visits, int *exits_made_4)
{
  const unsigned int *block;
  const SdsCompilerActionCandidate *action;
  unsigned int event_index = 0;
  int k = 0, kind;
  *visits = 0, *exits_made_4 = 0;
  for ( block = blocks; block; block = (const unsigned int *)block[0] )
  {
    for ( action = (const SdsCompilerActionCandidate *)block[4]; action; action = action->next )
    {
      ++*visits;
      kind = action->kind_15;
      if ( record_is(calls, count, k, INV_DRIVER_REPL_LOCAL, (unsigned int)action) )
      {
        ++k;   /* (a local declaration: repl_local rewrote its kind) */
        continue;
      }
      switch ( kind )
      {
        case 1: case 0x1c:
          event_index = *(const unsigned int *)(action->polymorphic_0c + 24);
          if ( !tree_record(calls, count, k, event_index, action->polymorphic_payload_18, 1) )
            return 0;
          ++k;
          break;
        case 2: case 3:
          if ( record_is(calls, count, k, INV_DRIVER_REPL_TREE, event_index + 1) && calls[k].b == action->polymorphic_payload_18 && calls[k].c == 0 )
            ++k;
          else
            return 0;
          break;
        case 4: case 0x17: case 0x1d: case 0x1e:
          event_index = *(const unsigned int *)(action->polymorphic_0c + 24);
          break;
        case 0x12:
          return 0;   /* (a local declaration has its record) */
        case 0x13:
          if ( !record_is(calls, count, k, INV_DRIVER_REPL_PARAM, (unsigned int)action) )
            return 0;
          ++k;
          break;
        case 5: case 6: case 7: case 8: case 9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x14: case 0x15:
        case 0x18: case 0x19: case 0x1a: case 0x1b:
          break;
        default:
          return -1;   /* (unknown action: ccm_template_error) */
      }
    }
    switch ( ((const unsigned char *)block)[36] )
    {
      case 3: case 5:
        if ( !tree_record(calls, count, k, event_index, block[12], 1) )
          return 0;
        ++k;
        break;
      case 4:
        if ( tree_record(calls, count, k, event_index, block[12], 1) )
          ++k;
        else if ( k + 2 < count && calls[k].kind == INV_DRIVER_GET_IAN_ASN && calls[k].a == block[7] && calls[k + 1].kind == INV_DRIVER_FRAME_SLOT
                  && calls[k + 1].a == (unsigned int)&return_type_actions && !calls[k + 1].b && calls[k + 2].kind == INV_DRIVER_FRAME_OFF
                  && calls[k + 2].a == calls[k + 1].value && calls[k + 2].b == (unsigned int)&return_type_actions && calls[k + 2].value == block[12] )
          k += 3, ++*exits_made_4;   /* (an exit 6 made 4: get_ian_asn, the frame result's slot (allocate_frame_slot) and its node (frame_off)) */
        else
          return 0;
        break;
      default:
        break;
    }
  }
  return k == count;
}
