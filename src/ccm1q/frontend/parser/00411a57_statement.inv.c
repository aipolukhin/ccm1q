/* Inverse of statement (00411a57) with compound_statement (00411770) and dofunc's
   function frame (00445424): the statements a function's front-end blocks come from.

   The front end builds blocks as it parses (from the code):
     bb_beg: a new block after the current one when the current one has code or is
       closed (+4 flag 8: an expression action, bb_iexp's 0x18, or an exit), else the
       current one;
     place_new_label(n): a label action of class n (its symbol new_label_symbol(n)) in the
       current block; add_label_action(block, symbol) likewise in a given block; a label
       action reserved with no symbol gets one later (while/do/for: 80);
     add_statement_expression / bb_aen_blk: the expression's actions (side effects after
       it, a comma's left parts before it: hoist_comma_effects);
     exits: bb_ebcc (3, the condition), ccm1q_record_existing (2, a jump),
       close_with_labelled_jump (2 with a label symbol on +0x2c), set_node_record (7, a
       jump carrying a copy of a loop condition; 2 when the condition tests or contains
       a call), bb_eret (4, the returned value), bb_esw (5, the switch value and table);
       set_jump_target sets a target; prepare_record closes the current block with a
       jump on a jump list ({pending, target}) and begins a new block.
   The function: a first block with the entry action (30) and the parameters' actions
   (19 with 20 or 21), the body compound_statement(0x10), then (bb_beg) the exit block
   with label 17.  compound_statement: action 24 (scope begin), label 18 (the body: the
   block closed and a new one begun), the declarations (18 actions, an initializer
   label 32 and its assignment), the statements, action 25 (scope end) and label 19 (in
   the compound's first block when that is an empty jump block falling into an empty
   current block, else in the current one; the body begins a new block for it).
   statement by its first token: ';' label 33; '{' a compound; break label 70 and a
   labelled jump (80) on the break jumps; continue 68 likewise on the continue jumps;
   goto 65 and a labelled jump to the label's block (or pending until the label);
   return 34 and bb_eret; if 36, bb_ebcc(!c), the then part, with else a jump (unless
   the then part does not fall through), else 37 and the else part, the join; while:
   the entry jump with the condition (prepare_node_record on the continue jumps), the
   body, the continue block with 38 and 80 and bb_ebcc(!!c) to the body, the break
   block, 66; do: the body block with 39 and 80 (reserved), the body, the continue
   block with 67 and bb_ebcc(!!c) to the body, the break block; for: 40 and the
   initializer, the entry jump with the condition (set_node_record), the body, the
   continue block with 69, 71, 80 and the increment, the test block with 41 and 80 and
   bb_ebcc(!!c) to the body, the break block; switch: 42, bb_esw, the body (case: a new
   block, its table entries, 56; default: a new block the switch block targets, 44),
   the break block (the switch's default without one), 45; asm: 46 and the asm action;
   a label: its block (label 20), closed, then the labelled statement; else an
   expression statement: label 35 and its actions.

   inv_statement_list reads a function's front-end blocks (the flow) back into statements by
   these shapes: each statement's labels in the order the front end places them, its
   exits and trees; expression statements and declarations keep their actions.
   inv_statement_list_emit is the forward model of the same code (the statements back into
   blocks), so a statement tree whose blocks equal the real ones is the inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
extern unsigned int __cdecl node_has_side_effects(const void *node) __asm__("FUN_0040b7cf");
extern unsigned int __cdecl node_contains_call(const void *node) __asm__("_iswcntrl");

/* ---------- the forward model ---------- */

typedef struct
{
  int pending[512], npending, target;      /* a jump list: the jumps whose target is not known */
} JumpList;

typedef struct
{
  const InvFlow *source;
  InvFlow *f;
  int current;
  JumpList breaks, continues;
  int switch_block, switch_default, case_value[512], case_block[512], cases;
  int label_ident[512], label_block[512], labels;            /* user labels defined */
  int goto_block[512], goto_label[512], gotos;               /* gotos before their label */
  int error;
} Model;

static int m_new_block(Model *m)
{
  InvFlowBlock *b;
  if ( m->f->nblocks >= INV_FLOW_BLOCKS )
    return m->error = 1, m->current;
  b = &m->f->block[m->f->nblocks];
  b->exit = 1, b->target = -1, b->tree = 0, b->jump_label = 0, b->case_first = 0, b->cases = 0, b->flags = 0;
  return m->current = m->f->nblocks++;
}

static int m_bb_beg(Model *m)
{
  if ( m->f->block[m->current].flags & 8 )
    m_new_block(m);
  return m->current;
}

static int m_item(Model *m, int block, int kind, int value, int ident)
{
  InvFlowItem *it;
  if ( m->f->nitems >= INV_FLOW_ITEMS )
    return m->error = 1, -1;
  it = &m->f->item[m->f->nitems];
  it->kind = kind, it->value = value, it->ident = ident, it->block = block;
  if ( kind == INV_IT_EXPR )
    m->f->block[block].flags |= 8;           /* bb_iexp: 0x18 */
  if ( kind == INV_IT_ACTION && (value == 4 || value == 21) )
    m->f->block[block].flags |= 8;           /* an asm action (0x38), a parameter conversion (0x18) */
  return m->f->nitems++;
}

static void m_label(Model *m, int cls, int ident)
{
  m_item(m, m->current, INV_IT_LABEL, cls, ident);
}

static void m_exit(Model *m, int block, int kind, int tree)
{
  InvFlowBlock *b = &m->f->block[block];
  int k;
  b->exit = kind, b->tree = tree, b->flags |= 8, b->jump_label = 0, b->tree_lnot = -1, b->tree_negated = 0;
  /* the tree's LNOT polarity as the source flow saw it */
  for ( k = 0; tree && k < m->source->nblocks; ++k )
    if ( m->source->block[k].tree == tree )
    {
      b->tree_lnot = m->source->block[k].tree_lnot;
      break;
    }
}

static void m_target(Model *m, int block, int target)
{
  if ( block >= 0 )
    m->f->block[block].target = target;
}

static void m_list_add(Model *m, JumpList *l, int block)
{
  if ( l->target >= 0 )
    m_target(m, block, l->target);
  else if ( l->npending < 512 )
    l->pending[l->npending++] = block;
}

static void m_patch(Model *m, JumpList *l, int target)
{
  int k;
  for ( k = 0; k < l->npending; ++k )
    m_target(m, l->pending[k], target);
  l->npending = 0;
}

/* prepare_record: a jump (labelled when a symbol is given) on the list, a new block */
static void m_prepare_record(Model *m, JumpList *l, int label)
{
  int b = m->current;
  m_exit(m, b, 2, 0);
  m->f->block[b].jump_label = label;
  m_list_add(m, l, b);
  m_new_block(m);
}

/* the items of the source flow from..from+count into the current block */
static void m_copy_items(Model *m, int from, int count)
{
  int k;
  for ( k = 0; k < count; ++k )
  {
    const InvFlowItem *it = &m->source->item[from + k];
    m_item(m, m->current, it->kind, it->value, it->ident);
  }
}

static int emit_statement(Model *m, const InvStmts *s, int i, int flags);

/* bb_ebcc: a condition's blocks; the block whose exit branches when the condition holds */
static int emit_cond(Model *m, const InvStmts *s, int c)
{
  const InvStmt *st = &s->stmt[c];
  if ( st->kind == INV_ST_CONDITION )
  {
    int b;
    m_copy_items(m, st->item_first, st->items);        /* a comma's left parts */
    b = m->current;
    if ( st->value == 2 )
      return -1;                                       /* a false constant: no branch */
    if ( st->value == 1 )
    {
      m_exit(m, b, 2, 0);                              /* a true constant: a jump */
      return b;
    }
    m_exit(m, b, 3, st->ident[0]);
    if ( st->ident[1] )
      m->f->block[b].tree_lnot = st->ident[1] - 2;   /* the polarity the inverse read (folded flows) */
    return b;
  }
  {
    /* l ? r : t: branch on l to r's blocks, else t's; t false: on (Z) */
    int v14, v15, v16, v17, v18, v19;
    v14 = emit_cond(m, s, st->ident[0]);
    m_bb_beg(m);
    v19 = emit_cond(m, s, st->ident[2]);
    m_bb_beg(m);
    v18 = m->current;
    m_exit(m, v18, 2, 0);
    m_bb_beg(m);
    v15 = v17 = m->current;
    m_exit(m, v17, 2, 0);
    m_bb_beg(m);
    m_target(m, v14, m->current);
    v16 = emit_cond(m, s, st->ident[1]);
    m_bb_beg(m);
    m_target(m, v19, v15);
    m_target(m, v18, m->current);
    m_target(m, v16, v15);
    return v17;
  }
}

/* a statement list; the result is the last statement's no-fall-through flag (0x40) */
static int emit_list(Model *m, const InvStmts *s, int i, int flags)
{
  int r = flags & 0x40;
  for ( ; i >= 0; i = s->stmt[i].next )
    r = emit_statement(m, s, i, (flags & ~0x40) | r);
  return r;
}

static int emit_compound(Model *m, const InvStmts *s, int i, int flags)
{
  const InvStmt *st = &s->stmt[i];
  int first, r, top = flags & 0x10;
  m_item(m, m->current, INV_IT_ACTION, 24, 0);
  m_label(m, 18, st->ident[0]);
  first = m->current;
  if ( top )
  {
    m->f->block[m->current].flags |= 8;
    m_bb_beg(m);
  }
  if ( st->items )
    m_copy_items(m, st->item_first, st->items);   /* the declarations */
  r = emit_list(m, s, st->child, flags & ~0x10);
  m_item(m, m->current, INV_IT_ACTION, 25, 0);
  if ( st->value & 1 )
    m_item(m, first, INV_IT_LABEL, 19, st->ident[1]);   /* the empty-jump-block case */
  else
  {
    if ( top )
      m_bb_beg(m);
    m_label(m, 19, st->ident[1]);
  }
  return r;
}

static int emit_statement(Model *m, const InvStmts *s, int i, int flags)
{
  const InvStmt *st = &s->stmt[i];
  int r = 0, b, body, cont;
  JumpList saved_breaks, saved_continues;
  switch ( st->kind )
  {
    case INV_ST_EMPTY:
      m_label(m, 33, st->ident[0]);
      return flags & 0x40;
    case INV_ST_COMPOUND:
      return emit_compound(m, s, i, flags);
    case INV_ST_EXPR:
      m_label(m, 35, st->ident[0]);
      m_copy_items(m, st->item_first, st->items);
      return 0;
    case INV_ST_DECL:
      m_copy_items(m, st->item_first, st->items);
      return flags & 0x40;
    case INV_ST_RETURN:
      m_label(m, 34, st->ident[0]);
      m_copy_items(m, st->item_first, st->items);
      m_exit(m, m->current, 4, st->ident[1]);
      m_bb_beg(m);
      return 64;
    case INV_ST_BREAK:
      m_label(m, 70, st->ident[0]);
      m_prepare_record(m, &m->breaks, st->ident[1]);
      return 64;
    case INV_ST_CONTINUE:
      m_label(m, 68, st->ident[0]);
      m_prepare_record(m, &m->continues, st->ident[1]);
      return 64;
    case INV_ST_GOTO:
    {
      int k;
      m_label(m, 65, st->ident[0]);
      b = m->current;
      m_exit(m, b, 2, 0);
      m->f->block[b].jump_label = st->ident[1];
      for ( k = 0; k < m->labels && m->label_ident[k] != st->ident[2]; ++k )
        ;
      if ( k < m->labels )
        m_target(m, b, m->label_block[k]);
      else if ( m->gotos < 512 )
        m->goto_block[m->gotos] = b, m->goto_label[m->gotos++] = st->ident[2];
      m_bb_beg(m);
      return 64;
    }
    case INV_ST_LABEL:
    {
      int k;
      m_bb_beg(m);
      m_label(m, 20, st->ident[0]);
      if ( m->labels < 512 )
        m->label_ident[m->labels] = st->ident[0], m->label_block[m->labels++] = m->current;
      for ( k = 0; k < m->gotos; ++k )
        if ( m->goto_label[k] == st->ident[0] )
          m_target(m, m->goto_block[k], m->current), m->goto_label[k] = 0;
      m->f->block[m->current].flags |= 8;
      m_bb_beg(m);
      return emit_list(m, s, st->child, flags & ~0x40);
    }
    case INV_ST_ASM:
      m_bb_beg(m);
      m_label(m, 46, st->ident[0]);
      m_copy_items(m, st->item_first, st->items);
      m_bb_beg(m);
      return 0;
    case INV_ST_IF:
    {
      int jump = -1, then_r, else_r;
      m_label(m, 36, st->ident[0]);
      b = emit_cond(m, s, st->ident[1]);
      m_bb_beg(m);
      then_r = emit_list(m, s, st->child, flags & ~0x40);
      if ( st->child2 >= 0 || (st->value & 2) )
      {
        if ( !(then_r & 0x40) )
        {
          jump = m->current;
          m_exit(m, jump, 2, 0);
        }
        m_bb_beg(m);
        m_target(m, b, m->current);
        b = jump;
        m_label(m, 37, st->ident[2]);
        else_r = emit_list(m, s, st->child2, flags & ~0x40);
        r = then_r & else_r & 0x40;
      }
      if ( b >= 0 )
      {
        m_bb_beg(m);
        m_target(m, b, m->current);
      }
      return r;
    }
    case INV_ST_WHILE:
      saved_breaks = m->breaks, saved_continues = m->continues;
      m->breaks.npending = m->continues.npending = 0, m->breaks.target = m->continues.target = -1;
      if ( st->value & 1 )
      {
        /* a constant condition: the continue block first (38 and 80), a false one's jump
           to the break block, the body, the jump back */
        m->continues.target = m_bb_beg(m);
        m_label(m, 38, st->ident[0]);
        m_label(m, 80, st->ident[1]);
        if ( !(st->value & 2) )
          m_prepare_record(m, &m->breaks, 0);
        m_bb_beg(m);
        emit_list(m, s, st->child, (flags & 0x204) | 0x10a);
        m_prepare_record(m, &m->continues, 0);
        m_patch(m, &m->breaks, m_bb_beg(m));
        m_label(m, 66, st->ident[2]);
        m->breaks = saved_breaks, m->continues = saved_continues;
        return st->value & 2 ? 64 : 0;
      }
      /* the entry jump with the condition's copy (7, or 2) on the continue jumps */
      b = m->current;
      m_exit(m, b, st->value & 4 ? 2 : 7, st->value & 4 ? 0 : st->ident[3]);
      m_list_add(m, &m->continues, b);
      m_new_block(m);
      body = m->current;
      emit_list(m, s, st->child, (flags & 0x204) | 0x10a);
      cont = m_bb_beg(m);
      m_patch(m, &m->continues, cont);
      m_label(m, 38, st->ident[0]);
      m_label(m, 80, st->ident[1]);
      m_target(m, emit_cond(m, s, st->ident[4]), body);
      m_patch(m, &m->breaks, m_bb_beg(m));
      m_label(m, 66, st->ident[2]);
      m->breaks = saved_breaks, m->continues = saved_continues;
      return 0;
    case INV_ST_DO:
      saved_breaks = m->breaks, saved_continues = m->continues;
      m->breaks.npending = m->continues.npending = 0, m->breaks.target = m->continues.target = -1;
      body = m_bb_beg(m);
      m_label(m, 39, st->ident[0]);
      m_label(m, 80, st->ident[1]);
      emit_list(m, s, st->child, (flags & 0x204) | 0xa);
      cont = m_bb_beg(m);
      m_patch(m, &m->continues, cont);
      m_label(m, 67, st->ident[2]);
      m_target(m, emit_cond(m, s, st->ident[4]), body);
      m_patch(m, &m->breaks, m_bb_beg(m));
      m->breaks = saved_breaks, m->continues = saved_continues;
      return 0;
    case INV_ST_FOR:
    {
      int entry, test;
      saved_breaks = m->breaks, saved_continues = m->continues;
      m->breaks.npending = m->continues.npending = 0, m->breaks.target = m->continues.target = -1;
      m_label(m, 40, st->ident[0]);
      m_copy_items(m, st->item_first, st->items);       /* the initializer */
      entry = m->current;
      m_exit(m, entry, st->value & 4 ? 2 : 7, st->value & 4 ? 0 : st->ident[6]);
      body = m_bb_beg(m);
      if ( st->child >= 0 )
        emit_list(m, s, st->child, (flags & 0x204) | 0x10a);
      else
        m_label(m, 33, st->ident[7]);
      cont = m_bb_beg(m);
      m_patch(m, &m->continues, cont);
      m_label(m, 69, st->ident[1]);
      m_label(m, 71, st->ident[2]);
      m_label(m, 80, st->ident[3]);
      m_copy_items(m, st->item2_first, st->items2);   /* the increment */
      test = m_bb_beg(m);
      m_target(m, entry, test);
      m_label(m, 41, st->ident[4]);
      m_label(m, 80, st->ident[5]);
      m_target(m, emit_cond(m, s, st->ident[8]), body);
      m_patch(m, &m->breaks, m_bb_beg(m));
      m->breaks = saved_breaks, m->continues = saved_continues;
      return 0;
    }
    case INV_ST_SWITCH:
    {
      int sb, saved_block = m->switch_block, saved_default = m->switch_default, saved_cases = m->cases, k, first_case;
      int saved_value[512], saved_bl[512];
      for ( k = 0; k < m->cases; ++k )
        saved_value[k] = m->case_value[k], saved_bl[k] = m->case_block[k];
      saved_breaks = m->breaks;
      m->breaks.npending = 0, m->breaks.target = -1;
      m_label(m, 42, st->ident[0]);
      m_copy_items(m, st->item_first, st->items);
      sb = m->current;
      m_exit(m, sb, 5, st->ident[1]);
      m->switch_block = sb, m->switch_default = 0, m->cases = 0;
      m_bb_beg(m);
      r = emit_list(m, s, st->child, (flags & 0x208) | 0x146);
      m_patch(m, &m->breaks, m_bb_beg(m));
      if ( !m->switch_default )
        m_target(m, sb, m->current);
      first_case = m->f->ncases;
      for ( k = 0; k < m->cases && m->f->ncases < INV_FLOW_CASES; ++k )
        m->f->case_value[m->f->ncases] = m->case_value[k], m->f->case_block[m->f->ncases++] = m->case_block[k];
      m->f->block[sb].case_first = first_case, m->f->block[sb].cases = m->cases;
      m->switch_block = saved_block, m->switch_default = saved_default, m->cases = saved_cases;
      for ( k = 0; k < m->cases; ++k )
        m->case_value[k] = saved_value[k], m->case_block[k] = saved_bl[k];
      m->breaks = saved_breaks;
      m_label(m, 45, st->ident[2]);
      return 0;
    }
    case INV_ST_CASE:
    {
      int k;
      for ( k = 0; k < st->items; ++k )
      {
        m_bb_beg(m);
        if ( m->cases < 512 )
          m->case_value[m->cases] = m->source->case_value[st->item_first + k], m->case_block[m->cases++] = m->current;
        m_label(m, 56, st->ident[k < INV_STMT_IDENTS ? k : 0]);
      }
      return emit_list(m, s, st->child, flags);
    }
    case INV_ST_DEFAULT:
      m_bb_beg(m);
      m_target(m, m->switch_block, m->current);
      m_label(m, 44, st->ident[0]);
      m->switch_default = 1;
      return emit_list(m, s, st->child, flags);
    default:
      m->error = 1;
      return 0;
  }
}

int inv_statement_list_emit(const InvStmts *s, int root, const InvFlow *source, InvFlow *out)
{
  static Model model;
  Model *m = &model;
  const InvStmt *fn = &s->stmt[root];
  int r;
  m->source = source, m->f = out, m->error = 0;
  m->breaks.npending = m->continues.npending = 0, m->breaks.target = m->continues.target = -1;
  m->labels = m->gotos = 0;
  out->nblocks = out->nitems = out->ncases = 0;
  m_new_block(m);
  /* the entry action and the parameters' actions */
  m_copy_items(m, fn->item_first, fn->items);
  r = emit_compound(m, s, fn->child, 0x10);
  (void)r;
  m_bb_beg(m);
  m_label(m, 17, fn->ident[0]);
  {
    /* the items by block, each block's in insertion order (a label added to an earlier
       block goes after that block's items) */
    static InvFlowItem sorted[INV_FLOW_ITEMS];
    static int start[INV_FLOW_BLOCKS + 1];
    int k, b;
    for ( b = 0; b <= out->nblocks; ++b )
      start[b] = 0;
    for ( k = 0; k < out->nitems; ++k )
      ++start[out->item[k].block + 1];
    for ( b = 0; b < out->nblocks; ++b )
      start[b + 1] += start[b];
    for ( k = 0; k < out->nitems; ++k )
      sorted[start[out->item[k].block]++] = out->item[k];
    for ( k = 0; k < out->nitems; ++k )
      out->item[k] = sorted[k];
  }
  return !m->error;
}

/* ---------- the inverse ---------- */

typedef struct
{
  const InvFlow *f;
  int pos;                 /* the next token: items in order, a block's exit after its items */
  int ntokens, token[INV_FLOW_ITEMS + INV_FLOW_BLOCKS];   /* >= 0 an item, -1 - b block b's exit */
  InvStmts *s;
  char *why;
  int why_size, error;
  int pending19;           /* a compound's label 19 its first block got (before that block's exit) */
  int switch_cases_first, switch_cases_next;   /* the open switch's table entries */
  int folded;              /* a folded flow (after remove_tail_recursion and fold_branches) */
  int compound_level, switch_block, switch_body_level, switch_default_seen;   /* the open switch (folded flows) */
  int while_body_block;    /* the block a while without its entry jump is being read from */
  int exit_block;          /* the function's exit block (label 17) */
  /* the labels fold_branches moved to a block's head, detached: per block the groups in
     head order (a group: a jump statement's labels, or a lone jump label 80) */
  int group_first[INV_FLOW_BLOCKS], group_count[INV_FLOW_BLOCKS];
  int group_item[4096][8], group_items[4096], group_used[4096], groups;
  int group_kind[4096];    /* 0 a jump's labels with its 80 (moved before the jump labels
                              were), 1 a lone 80, 2 a jump's labels without its 80 (moved
                              after: the 80 a lone one at the same block) */
  int cond_jump;           /* folded conditions read as an if's whose then part is a jump
                              (opt_fold's rule 4 negated it to the jump's target) */
  int cond_x;              /* the last folded condition's false target (-1 unknown) */
  int tail_from, tail_uses; /* the block whose opt_tail tail is being read back, its
                               statements read so far */
} Parser;

static int p_new(Parser *p, int kind)
{
  InvStmt *st;
  int k;
  if ( p->s->count >= INV_STMTS )
  {
    if ( !p->error )
      lib_sprintf(p->why, "statement pool full at token %d", p->pos);
    return p->error = 1, 0;
  }
  st = &p->s->stmt[p->s->count];
  st->kind = kind, st->child = st->child2 = st->next = -1, st->item_first = st->items = st->item2_first = st->items2 = 0, st->value = 0;
  for ( k = 0; k < INV_STMT_IDENTS; ++k )
    st->ident[k] = 0;
  return p->s->count++;
}

static void p_fail(Parser *p, const char *what)
{
  if ( !p->error )
  {
    int t = p->pos < p->ntokens ? p->token[p->pos] : 0;
    lib_sprintf(p->why, "%s at token %d (%s %d)", what, p->pos, p->pos >= p->ntokens ? "end" : t >= 0 ? "item" : "exit of block",
                p->pos >= p->ntokens ? 0 : t >= 0 ? t : -1 - t);
  }
  p->error = 1;
}

/* the token's item, or 0 */
static const InvFlowItem *p_item(Parser *p, int at)
{
  return at < p->ntokens && p->token[at] >= 0 ? &p->f->item[p->token[at]] : 0;
}

/* the exit token's block, or -1 */
static int p_exit_block(Parser *p, int at)
{
  return at < p->ntokens && p->token[at] < 0 ? -1 - p->token[at] : -1;
}

static int p_is_label(Parser *p, int at, int cls)
{
  const InvFlowItem *it = p_item(p, at);
  return it && it->kind == INV_IT_LABEL && it->value == cls;
}

/* skip the exit tokens of fall-through blocks (exit 1: a block boundary only; its target
   word is stale when a jump became one, 0x40, or split_tail made it one) */
static void p_skip_falls(Parser *p)
{
  int b;
  while ( (b = p_exit_block(p, p->pos)) >= 0 && p->f->block[b].exit == 1 )
    ++p->pos;
}

static int p_label(Parser *p, int cls)
{
  p_skip_falls(p);
  if ( !p_is_label(p, p->pos, cls) )
  {
    char what[32];
    lib_sprintf(what, "label %d expected", cls);
    p_fail(p, what);
    return 0;
  }
  return p_item(p, p->pos++)->ident;
}

/* the expression actions from here (with the following actions of kinds not starting a
   statement), into st */
static void p_items(Parser *p, InvStmt *st)
{
  st->item_first = -1, st->items = 0;
  for ( ;; )
  {
    const InvFlowItem *it = p_item(p, p->pos);
    if ( !it || it->kind != INV_IT_EXPR )
      break;
    if ( st->item_first < 0 )
      st->item_first = p->token[p->pos];
    ++st->items, ++p->pos;
  }
  if ( st->item_first < 0 )
    st->item_first = 0;
}

/* the exit token of the current block (kind wanted), its block */
static int p_exit(Parser *p, int kind)
{
  int b;
  /* compound_statement's label 19 in its first block, an empty jump or return block
     falling into an empty current block: after the block's items, before its exit */
  if ( p_is_label(p, p->pos, 19) && p_exit_block(p, p->pos + 1) >= 0 && (kind == 2 || kind == 4 || kind == 0) )
    p->pending19 = p_item(p, p->pos++)->ident;
  b = p_exit_block(p, p->pos);
  if ( b < 0 || (kind && p->f->block[b].exit != kind) )
  {
    char what[40];
    lib_sprintf(what, "exit %d expected", kind);
    p_fail(p, what);
    return -1;
  }
  ++p->pos;
  return b;
}

static int p_statement(Parser *p);
static int p_group_statement(Parser *p, int g, int target);
static int p_group_pop(Parser *p, int block, int kind);
static int p_tail_block(Parser *p);
static int p_tail_statement(Parser *p);
static int p_group_pop_class(Parser *p, int block, int kind, int cls);
static int p_list_until_label(Parser *p, int cls);
static int p_list_until_jump(Parser *p, int block);
static int p_first_token(Parser *p, int block);
static int p_cond_open(Parser *p, int constant_ok);

/* the first block of the token at `at` */
static int p_block_at(Parser *p, int at)
{
  return at >= p->ntokens ? -1 : p->token[at] >= 0 ? p->f->item[p->token[at]].block : -1 - p->token[at];
}

/* an empty block's jump (exit 2) at the token: its block, or -1 */
static int p_empty_jump(Parser *p, int at)
{
  int b = p_exit_block(p, at);
  return b >= 0 && p->f->block[b].exit == 2 ? b : -1;
}

/* a condition bb_ebcc emitted (the inverse of emit_cond), read by its targets: COND :=
   SIMPLE TAIL*; SIMPLE its hoisted items and a branch (exit 3), a true constant's jump
   (exit 2) or a false constant's nothing; a TAIL makes the condition so far the l of
   l ? r : t: l's branch targets r's first block V, the blocks before V are the branch
   W and the jump Z (both empty jumps), t lies between l and Z, r between V and Z's
   target, and t's and r's branches target W.  `end` (a token index, -1 open) bounds
   the condition; -1 if it does not read so (the position restored) */
static int p_first_token(Parser *p, int block)
{
  int at;
  for ( at = 0; at < p->ntokens; ++at )
    if ( p_block_at(p, at) == block )
      return at;
  return -1;
}

static int p_block_has_items(Parser *p, int block)
{
  int t = p_first_token(p, block);
  return t >= 0 && p->token[t] >= 0;
}

static int p_cond_span(Parser *p, int end)
{
  int start = p->pos, node = p_new(p, INV_ST_CONDITION), items = 0, b;
  const InvFlowItem *it;
  if ( p->error )
    return -1;
  while ( (end < 0 || p->pos < end) && (it = p_item(p, p->pos)) && it->kind == INV_IT_EXPR )
    ++items, ++p->pos;
  p->s->stmt[node].item_first = items ? p->token[start] : 0;
  p->s->stmt[node].items = items;
  b = (end < 0 || p->pos < end) ? p_exit_block(p, p->pos) : -1;
  if ( b >= 0 && p->f->block[b].exit == 3 )
    p->s->stmt[node].value = 0, p->s->stmt[node].ident[0] = p->f->block[b].tree, p->s->stmt[node].item2_first = b, ++p->pos,
    p->s->stmt[node].ident[1] = p->f->block[b].tree_lnot + 2;
  else if ( b >= 0 && p->f->block[b].exit == 2 && !p->f->block[b].jump_label && end >= 0 )
    p->s->stmt[node].value = 1, p->s->stmt[node].item2_first = b, ++p->pos;
  else if ( end >= 0 )
    p->s->stmt[node].value = 2, p->s->stmt[node].item2_first = -1;
  else
  {
    p->pos = start;
    return -1;
  }
  for ( ;; )
  {
    int lb = p->s->stmt[node].item2_first, v, w, z, zpos, u, upos, save = p->pos, t, r, tb, rb, c;
    if ( lb < 0 || (v = p->f->block[lb].target) < 0 )
      break;
    w = v - 1, z = v - 2;
    if ( z <= p_block_at(p, p->pos - 1) || p->f->block[w].exit != 2 || p->f->block[z].exit != 2 || p_block_has_items(p, w) || p_block_has_items(p, z) )
      break;
    zpos = p_first_token(p, z);
    if ( zpos < p->pos || (end >= 0 && zpos >= end) )
      break;
    t = p_cond_span(p, zpos);
    if ( t < 0 || p->pos != zpos )
    {
      p->pos = save;
      break;
    }
    p->pos = zpos + 2;                 /* Z's and W's exits */
    u = p->f->block[z].target;
    upos = u >= 0 ? p_first_token(p, u) : -1;
    if ( p_first_token(p, v) != p->pos || upos < p->pos || (end >= 0 && upos > end) )
    {
      p->pos = save;
      break;
    }
    r = p_cond_span(p, upos);
    tb = t >= 0 ? p->s->stmt[t].item2_first : -1;
    rb = r >= 0 ? p->s->stmt[r].item2_first : -1;
    if ( r < 0 || p->pos != upos || (tb >= 0 && p->f->block[tb].target != w) || (rb >= 0 && p->f->block[rb].target != w) )
    {
      p->pos = save;
      break;
    }
    c = p_new(p, INV_ST_CHOICE);
    p->s->stmt[c].ident[0] = node, p->s->stmt[c].ident[1] = r, p->s->stmt[c].ident[2] = t;
    p->s->stmt[c].item2_first = w;
    node = c;
  }
  if ( end >= 0 && p->pos != end )
  {
    p->pos = start;
    return -1;
  }
  return node;
}

/* whether a statement can begin at the token: a label, an action, a loop's entry jump */
static int p_statement_start(Parser *p, int at)
{
  const InvFlowItem *it = p_item(p, at);
  int b = p_exit_block(p, at);
  if ( it )
    return it->kind == INV_IT_LABEL || it->kind == INV_IT_ACTION;
  return b >= 0 && (p->f->block[b].exit == 7 || p->f->block[b].exit == 2 || p->f->block[b].exit == 1);
}

/* a condition followed by a statement (an if's, a loop test's followed by `follow_label`
   or anything when 0): the longest parse so followed */
/* the chosen condition's nodes moved down to `first` (the alternatives' nodes dropped) */
static int p_copy_cond(Parser *p, InvStmt *saved, int *nsaved, int node)
{
  int k = *nsaved;
  saved[(*nsaved)++] = p->s->stmt[node];
  if ( p->s->stmt[node].kind == INV_ST_CHOICE )
  {
    int q;
    for ( q = 0; q < 3; ++q )
      saved[k].ident[q] = p_copy_cond(p, saved, nsaved, p->s->stmt[node].ident[q]);
  }
  return k;
}

static int p_compact(Parser *p, int node, int first)
{
  static InvStmt saved[512];
  int nsaved = 0, root = p_copy_cond(p, saved, &nsaved, node), k;
  for ( k = 0; k < nsaved; ++k )
  {
    p->s->stmt[first + k] = saved[k];
    if ( saved[k].kind == INV_ST_CHOICE )
    {
      int q;
      for ( q = 0; q < 3; ++q )
        p->s->stmt[first + k].ident[q] += first;
    }
  }
  p->s->count = first + nsaved;
  return first + root;
}

/* a loop test's condition (do): an open condition, or a true constant's jump */
static int p_cond_open(Parser *p, int constant_ok)
{
  int first_node = p->s->count, node = p_cond_span(p, -1), b;
  if ( node < 0 && constant_ok && (b = p_exit_block(p, p->pos)) >= 0 && p->f->block[b].exit == 2 && !p->f->block[b].jump_label )
  {
    node = p_new(p, INV_ST_CONDITION);
    p->s->stmt[node].value = 1, p->s->stmt[node].item2_first = b;
    ++p->pos;
    return node;
  }
  if ( node < 0 )
  {
    p_fail(p, "condition expected");
    return p_new(p, INV_ST_CONDITION);
  }
  return p_compact(p, node, first_node);
}

/* ---------- folded conditions ---------- */

int fcond_debug;
int write(int fd, const void *buffer, unsigned int size);
static void fcond_say(const char *t)
{
  int n = 0;
  while ( t[n] )
    ++n;
  write(2, t, n);
}

typedef struct
{
  int item_first, items, block, tree, lnot, target;
} Leaf;

/* a folded condition's leaves from the position: branches (items, exit 3) until a token
   that is not one */
static int p_fleaves(Parser *p, Leaf *lv, int max)
{
  int n = 0;
  while ( n < max )
  {
    int at = p->pos, items = 0, b;
    const InvFlowItem *it;
    while ( (it = p_item(p, at)) && it->kind == INV_IT_EXPR )
      ++items, ++at;
    b = p_exit_block(p, at);
    if ( b < 0 || p->f->block[b].exit != 3 )
      break;
    lv[n].item_first = items ? p->token[p->pos] : 0, lv[n].items = items, lv[n].block = b;
    lv[n].tree = p->f->block[b].tree, lv[n].lnot = p->f->block[b].tree_lnot, lv[n].target = p->f->block[b].target;
    ++n;
    p->pos = at + 1;
  }
  return n;
}

/* the candidate condition trees over leaves a..b (CHOICE l ? r : t with r a constant,
   as || and && make them: parse_operator, make_conditional), made in `c` */
#define F_CANDS 512
static InvStmts f_cands;
static int f_tree_count;

static int f_leaf_node(InvStmts *c, int leaf)
{
  int i = c->count++;
  InvStmt *st = &c->stmt[i];
  int k;
  st->kind = INV_ST_CONDITION, st->child = st->child2 = st->next = -1, st->item_first = st->items = st->item2_first = st->items2 = 0;
  for ( k = 0; k < INV_STMT_IDENTS; ++k )
    st->ident[k] = 0;
  st->value = 0;
  st->ident[2] = leaf;               /* (which leaf) */
  return i;
}

static int f_const_node(InvStmts *c, int truth)
{
  int i = f_leaf_node(c, -1);
  c->stmt[i].value = truth ? 1 : 2;
  return i;
}

static int f_choice_node(InvStmts *c, int l, int r, int t)
{
  int i = f_leaf_node(c, -1);
  c->stmt[i].kind = INV_ST_CHOICE;
  c->stmt[i].ident[0] = l, c->stmt[i].ident[1] = r, c->stmt[i].ident[2] = t;
  return i;
}

/* all trees over leaves a..b into out[] (indexes in f_cands), the left-deep ones first:
   trees the fold makes one flow of are preimages alike (the fold forgets how || and &&
   nest), and C's grammar nests a flat chain a || b || c to the left */
static int f_trees(int a, int b, int *out, int max)
{
  int n = 0, k;
  if ( a == b )
  {
    if ( max > 0 && f_cands.count < INV_STMTS - 8 )
      out[n++] = f_leaf_node(&f_cands, a);
    return n;
  }
  for ( k = b - 1; k >= a && n < max; --k )
  {
    int ls[64], ts[64], nl = f_trees(a, k, ls, 64), nt = f_trees(k + 1, b, ts, 64), x, y, r;
    for ( x = 0; x < nl && n < max; ++x )
      for ( y = 0; y < nt && n < max; ++y )
        for ( r = 0; r < 2 && n < max && f_cands.count < INV_STMTS - 8; ++r )
          out[n++] = f_choice_node(&f_cands, ls[x], f_const_node(&f_cands, r), ts[y]);
  }
  return n;
}

int inv_fold_branches_model(const InvFlow *before, InvFlow *after, int a2, int a3, int *rules);

/* a candidate's folded leaves' roles: per leaf its target as 0 the false target (X),
   1 the fall-through after the condition (Y), 2 + j leaf j's block; and its flips.
   `jump`: the then part a jump (goto L), X its target and Y the statement after */
static int f_roles(int cand, int nleaves, const Leaf *lv, int *roles, int *flips, int jump)
{
  static InvStmts ast;
  static InvFlow src, front, folded;
  int k, fn, comp, s0, s1, s2, s3 = -1, lab = -1, cond, iff, root, d[4];
  /* the source flow: dummy expression items (the entry, the then part, after, the jump's
     target) and one per leaf with hoisted items */
  src.nblocks = 1, src.nitems = 0, src.ncases = 0;
  for ( k = 0; k < 4; ++k )
  {
    d[k] = src.nitems;
    src.item[src.nitems].kind = INV_IT_EXPR, src.item[src.nitems].value = 1, src.item[src.nitems].ident = 0x7f000001 + k, src.item[src.nitems].block = 0;
    ++src.nitems;
  }
  src.block[0].exit = 1, src.block[0].tree = 0, src.block[0].tree_lnot = -1;
  /* the statements: { e0; if (cand) e1; e2; } (jump: { e0; if (cand) goto L; e2; L: e3; })
     with the candidate's leaves copied */
  ast.count = 0;
  for ( k = 0; k < f_cands.count && k < INV_STMTS; ++k )
    ast.stmt[k] = f_cands.stmt[k];
  ast.count = f_cands.count;
  for ( k = 0; k < ast.count; ++k )
    if ( ast.stmt[k].kind == INV_ST_CONDITION && ast.stmt[k].ident[2] >= 0 && ast.stmt[k].value == 0 )
    {
      const Leaf *x = &lv[ast.stmt[k].ident[2]];
      ast.stmt[k].ident[0] = x->tree, ast.stmt[k].ident[1] = 0 + 2;    /* polarity 0 (an LNOT): the flips show */
      if ( x->items )
      {
        ast.stmt[k].item_first = src.nitems, ast.stmt[k].items = 1;
        src.item[src.nitems].kind = INV_IT_EXPR, src.item[src.nitems].value = 1, src.item[src.nitems].ident = 0x7e000001 + ast.stmt[k].ident[2];
        src.item[src.nitems].block = 0;
        ++src.nitems;
      }
    }
#define NEWST(kind_) (ast.stmt[ast.count].kind = (kind_), ast.stmt[ast.count].child = ast.stmt[ast.count].child2 = ast.stmt[ast.count].next = -1, \
                      ast.stmt[ast.count].item_first = ast.stmt[ast.count].items = 0, ast.stmt[ast.count].value = 0, ast.count++)
  fn = NEWST(INV_ST_FUNCTION);
  comp = NEWST(INV_ST_COMPOUND);
  s0 = NEWST(INV_ST_EXPR);
  iff = NEWST(INV_ST_IF);
  s1 = NEWST(jump ? INV_ST_GOTO : INV_ST_EXPR);
  s2 = NEWST(INV_ST_EXPR);
  if ( jump )
    lab = NEWST(INV_ST_LABEL), s3 = NEWST(INV_ST_EXPR);
#undef NEWST
  for ( k = 0; k < INV_STMT_IDENTS; ++k )
  {
    ast.stmt[fn].ident[k] = ast.stmt[comp].ident[k] = ast.stmt[s0].ident[k] = ast.stmt[iff].ident[k] = ast.stmt[s1].ident[k] = ast.stmt[s2].ident[k] = 0;
    if ( jump )
      ast.stmt[lab].ident[k] = ast.stmt[s3].ident[k] = 0;
  }
  ast.stmt[fn].child = comp;
  ast.stmt[comp].child = s0, ast.stmt[s0].next = iff, ast.stmt[iff].next = s2;
  ast.stmt[s0].item_first = d[0], ast.stmt[s0].items = 1;
  ast.stmt[s1].item_first = d[1], ast.stmt[s1].items = 1;
  ast.stmt[s2].item_first = d[2], ast.stmt[s2].items = 1;
  if ( jump )
  {
    ast.stmt[s1].item_first = ast.stmt[s1].items = 0;
    ast.stmt[s1].ident[0] = 0x7d000001, ast.stmt[s1].ident[1] = 0x7d000002, ast.stmt[s1].ident[2] = 0x7d000003;
    ast.stmt[lab].ident[0] = 0x7d000003, ast.stmt[lab].child = s3;
    ast.stmt[s2].next = lab;
    ast.stmt[s3].item_first = d[3], ast.stmt[s3].items = 1;
  }
  ast.stmt[iff].child = s1, ast.stmt[iff].child2 = -1;
  cond = cand;
  ast.stmt[iff].ident[1] = cond;
  root = fn;
  if ( !inv_statement_list_emit(&ast, root, &src, &front) )
  {
    if ( fcond_debug )
      fcond_say("FCOND emit failed\n");
    return 0;
  }
  for ( k = 0; k < front.nblocks; ++k )
    front.block[k].block_flags = 0, front.block[k].preds = 0, front.block[k].jump_labels = 0;
  /* the front end's flags and counts for the fold: has code, fall-in, predecessors */
  for ( k = 0; k < front.nblocks; ++k )
  {
    int q;
    for ( q = 0; q < front.nitems; ++q )
      if ( front.item[q].block == k && front.item[q].kind == INV_IT_EXPR )
        front.block[k].block_flags |= 0x18;
    if ( k > 0 && (front.block[k - 1].exit == 1 || front.block[k - 1].exit == 3) )
      front.block[k].block_flags |= 2;
    if ( front.block[k].exit == 2 || front.block[k].exit == 3 || front.block[k].exit == 7 )
      if ( front.block[k].target >= 0 )
        ++front.block[front.block[k].target].preds;
  }
  front.block[0].block_flags |= 0xa;        /* the first block: as dofunc's bb_beg leaves it */
  inv_fold_branches_model(&front, &folded, 0, 0, 0);
  {
    int yb = -1, xb = -1, q;
    for ( q = 0; q < folded.nitems; ++q )
    {
      if ( folded.item[q].kind == INV_IT_EXPR && folded.item[q].ident == 0x7f000002 + jump )
        yb = folded.item[q].block;
      if ( folded.item[q].kind == INV_IT_EXPR && folded.item[q].ident == 0x7f000003 + jump )
        xb = folded.item[q].block;
    }
    for ( k = 0; k < nleaves; ++k )
    {
      int b, found = -1;
      for ( b = 0; b < folded.nblocks; ++b )
        if ( folded.block[b].exit == 3 && folded.block[b].tree == lv[k].tree )
          found = b;
      if ( found < 0 )
      {
        if ( fcond_debug )
        {
          char text[400];
          int m = lib_sprintf(text, "FCOND leaf %d not found; folded:", k), q;
          for ( q = 0; q < folded.nblocks; ++q )
            m += lib_sprintf(text + m, " [B%d exit %d t%d tree %x]", q, folded.block[q].exit, folded.block[q].target, folded.block[q].tree & 0xfff);
          m += lib_sprintf(text + m, " front:");
          for ( q = 0; q < front.nblocks && m < 380; ++q )
            m += lib_sprintf(text + m, " [B%d exit %d t%d]", q, front.block[q].exit, front.block[q].target);
          lib_sprintf(text + m, "\n");
          fcond_say(text);
        }
        return 0;
      }
      flips[k] = folded.block[found].tree_lnot;
      {
        int t = folded.block[found].target, j;
        roles[k] = t == xb ? 0 : t == yb ? 1 : -1;
        if ( roles[k] < 0 )
          for ( j = 0; j < nleaves; ++j )
          {
            int bj;
            for ( bj = 0; bj < folded.nblocks; ++bj )
              if ( folded.block[bj].exit == 3 && folded.block[bj].tree == lv[j].tree && bj == t )
                roles[k] = 2 + j;
          }
        if ( roles[k] < 0 )
          return 0;
      }
    }
  }
  return 1;
}

/* a folded condition read by the forward models: its leaves' observed roles against each
   candidate tree's (folded by the statement and fold models) */
static int p_cond_folded(Parser *p, int then_block)
{
  Leaf lv[8];
  int start = p->pos, n = p_fleaves(p, lv, 8), k, roles[8], want[8], flips[8], cands[F_CANDS], nc, x, c;
  if ( n <= 0 )
    return -1;
  {
    int xb = lv[n - 1].target, yb = then_block >= 0 ? then_block : p_block_at(p, p->pos);
    for ( k = 0; k < n; ++k )
    {
      int j;
      want[k] = lv[k].target == xb ? 0 : lv[k].target == yb ? 1 : -1;
      for ( j = 0; want[k] < 0 && j < n; ++j )
        if ( lv[j].block == lv[k].target )
          want[k] = 2 + j;
      if ( want[k] < 0 )
      {
        p->pos = start;
        return -1;
      }
    }
  }
  f_cands.count = 0;
  nc = f_trees(0, n - 1, cands, F_CANDS);
  for ( x = 0; x < nc; ++x )
  {
    int ok = f_roles(cands[x], n, lv, roles, flips, p->cond_jump);
    if ( fcond_debug )
    {
      char text[300];
      int m = lib_sprintf(text, "FCOND cand %d/%d ok %d:", x, nc, ok), q;
      for ( q = 0; q < n; ++q )
        m += lib_sprintf(text + m, " want %d got %d flip %d;", want[q], ok ? roles[q] : -9, ok ? flips[q] : -9);
      lib_sprintf(text + m, "\n");
      fcond_say(text);
    }
    for ( k = 0; ok && k < n; ++k )
      ok = roles[k] == want[k];
    if ( !ok )
      continue;
    /* the chosen tree into the parser's statements, each leaf's polarity the observed one
       with the model's flips undone */
    {
      int map[INV_STMTS / 8], q, base = p->s->count;
      static int order[512];
      int no = 0;
      /* copy the candidate's reachable nodes */
      for ( q = 0; q < f_cands.count && q < INV_STMTS / 8; ++q )
        map[q] = -1;
      order[no++] = cands[x];
      for ( q = 0; q < no; ++q )
      {
        const InvStmt *st = &f_cands.stmt[order[q]];
        map[order[q]] = base + q;
        if ( st->kind == INV_ST_CHOICE )
        {
          int z;
          for ( z = 0; z < 3; ++z )
            order[no++] = st->ident[z];
        }
      }
      for ( q = 0; q < no; ++q )
      {
        InvStmt st = f_cands.stmt[order[q]];
        if ( st.kind == INV_ST_CHOICE )
        {
          int z;
          for ( z = 0; z < 3; ++z )
            st.ident[z] = map[st.ident[z]];
        }
        else if ( st.ident[2] >= 0 && st.value == 0 )
        {
          const Leaf *lf = &lv[st.ident[2]];
          st.ident[0] = lf->tree;
          st.ident[1] = (lf->lnot >= 0 ? lf->lnot ^ flips[st.ident[2]] : -1) + 2;
          st.item_first = lf->item_first, st.items = lf->items;
          st.item2_first = lf->block;
          st.ident[2] = 0;
        }
        else
          st.ident[2] = 0;
        p->s->stmt[base + q] = st;
      }
      p->s->count = base + no;
      c = base;
      p->cond_x = lv[n - 1].target;
      return c;
    }
  }
  p->pos = start;
  return -1;
}

static int p_cond(Parser *p, int follow_label)
{
  int first_node = p->s->count, node;
  p->cond_x = -1;
  if ( p->folded )
  {
    int c = p_cond_folded(p, -1);
    if ( c >= 0 )
      return c;
  }
  node = p_cond_span(p, -1);
  (void)follow_label;
  if ( node < 0 )
  {
    p_fail(p, "condition expected");
    return p_new(p, INV_ST_CONDITION);
  }
  return p_compact(p, node, first_node);
}

/* statements until the token `stop` says the list ends (a label class, or -1: a scope end
   action) */
static int p_list(Parser *p, int stop_action)
{
  int first = -1, last = -1, i;
  for ( ;; )
  {
    const InvFlowItem *it;
    p_skip_falls(p);
    it = p_item(p, p->pos);
    if ( p->error || p->pos >= p->ntokens )
      break;
    if ( (i = p_tail_statement(p)) < 0 )
    {
      if ( it && it->kind == INV_IT_ACTION && it->value == stop_action )
        break;
      i = p_statement(p);
    }
    if ( p->error )
      break;
    if ( last >= 0 )
      p->s->stmt[last].next = i;
    else
      first = i;
    last = i;
  }
  return first;
}

/* statements until the next token is a label of the class (a loop's continue block) */
static int p_list_until_label(Parser *p, int cls)
{
  int first = -1, last = -1, i;
  for ( ;; )
  {
    p_skip_falls(p);
    if ( p->error || p->pos >= p->ntokens || p_is_label(p, p->pos, cls) )
      break;
    i = p_statement(p);
    if ( p->error )
      break;
    if ( last >= 0 )
      p->s->stmt[last].next = i;
    else
      first = i;
    last = i;
  }
  return first;
}

/* statements until the next token is an unlabelled jump to `block` (a constant loop's
   jump back) */
static int p_list_until_jump(Parser *p, int block)
{
  int first = -1, last = -1, i, b;
  for ( ;; )
  {
    p_skip_falls(p);
    b = p_exit_block(p, p->pos);
    if ( p->error || p->pos >= p->ntokens
         || (b >= 0 && p->f->block[b].exit == 2 && !p->f->block[b].jump_label && p->f->block[b].target == block) )
      break;
    i = p_statement(p);
    if ( p->error )
      break;
    if ( last >= 0 )
      p->s->stmt[last].next = i;
    else
      first = i;
    last = i;
  }
  return first;
}

static int p_compound(Parser *p, int top)
{
  int i = p_new(p, INV_ST_COMPOUND);
  InvStmt *st = &p->s->stmt[i];
  const InvFlowItem *it;
  p_skip_falls(p);
  it = p_item(p, p->pos);
  if ( !it || it->kind != INV_IT_ACTION || it->value != 24 )
    return p_fail(p, "scope begin expected"), i;
  ++p->pos;
  p_skip_falls(p);
  {
    int v, g;
    if ( !p_is_label(p, p->pos, 18) && (v = p_tail_block(p)) >= 0 && (g = p_group_pop_class(p, v, 4, 18)) >= 0 )
      st->ident[0] = p->f->item[p->group_item[g][0]].ident;     /* a redirected tail's */
    else
      st->ident[0] = p_label(p, 18);
  }
  (void)top;
  p_skip_falls(p);
  /* the declarations: local declarations (18) and initializers (label 32, actions) */
  st->item_first = p->pos < p->ntokens && p->token[p->pos] >= 0 ? p->token[p->pos] : 0;
  st->items = 0;
  for ( ;; )
  {
    it = p_item(p, p->pos);
    if ( !it || !((it->kind == INV_IT_ACTION && it->value == 18) || (it->kind == INV_IT_LABEL && it->value == 32)
                  || (it->kind == INV_IT_EXPR && st->items)) )
      break;
    ++st->items, ++p->pos;
  }
  ++p->compound_level;
  st->child = p_list(p, 25);
  if ( p->folded && p->compound_level == p->switch_body_level && !p->switch_default_seen && p->switch_block >= 0 )
  {
    /* a switch body whose default (an empty jump block) fold_branches threaded away:
       its labels at the default target's head; it goes back last in the body */
    int t = p->f->block[p->switch_block].target, k, g = -1;
    for ( k = t >= 0 ? p->group_first[t] + p->group_count[t] - 1 : -1; t >= 0 && k >= p->group_first[t]; --k )
      if ( !p->group_used[k] && p->f->item[p->group_item[k][0]].value == 44 )
      {
        g = k;
        break;
      }
    if ( g >= 0 )
    {
      int d, last;
      p->group_used[g] = 1;
      d = p_group_statement(p, g, t);
      p->switch_default_seen = 1;
      st = &p->s->stmt[i];
      if ( st->child < 0 )
        st->child = d;
      else
      {
        for ( last = st->child; p->s->stmt[last].next >= 0; last = p->s->stmt[last].next )
          ;
        p->s->stmt[last].next = d;
      }
    }
  }
  --p->compound_level;
  st = &p->s->stmt[i];
  p_skip_falls(p);
  it = p_item(p, p->pos);
  if ( !it || it->kind != INV_IT_ACTION || it->value != 25 )
    return p_fail(p, "scope end expected"), i;
  ++p->pos;
  /* label 19: here, or (the empty-jump-block case) earlier in the compound's first block */
  p_skip_falls(p);
  st = &p->s->stmt[i];
  if ( p_is_label(p, p->pos, 19) )
    st->ident[1] = p_item(p, p->pos++)->ident;
  else if ( p->pending19 )
    st->ident[1] = p->pending19, st->value |= 1, p->pending19 = 0;
  else
  {
    /* (folded) the scope end in an empty jump block a chain went through: its 19 at the
       chain's end (the jump's target) */
    int b = p_block_at(p, p->pos), g = -1;
    if ( p->folded && b >= 0 && p->f->block[b].exit == 2 )
      g = p_group_pop(p, p->f->block[b].target, 3);
    if ( g >= 0 )
      st->ident[1] = p->f->item[p->group_item[g][0]].ident;
    else
      p_fail(p, "label 19 expected");
  }
  return i;
}

/* folded flows: the last unused group of a block's pool of the kind (a jump statement's
   labels, or a lone jump label 80) */
static int p_group_pop(Parser *p, int block, int kind)
{
  int k;
  if ( block < 0 )
    return -1;
  for ( k = p->group_first[block] + p->group_count[block] - 1; k >= p->group_first[block]; --k )
    if ( !p->group_used[k] && p->group_kind[k] == kind )
    {
      p->group_used[k] = 1;
      return k;
    }
  return -1;
}

/* the last unused group of a block holding a jump statement's labels (65, 70, 68 or 34),
   with its 80 or without (which 80 is whose the refold settles: p_fix_idents) */
static int p_group_pop_jump(Parser *p, int block)
{
  int k, q;
  if ( block < 0 )
    return -1;
  for ( k = p->group_first[block] + p->group_count[block] - 1; k >= p->group_first[block]; --k )
    if ( !p->group_used[k] && (p->group_kind[k] == 0 || p->group_kind[k] == 2) )
      for ( q = 0; q < p->group_items[k]; ++q )
      {
        int cls = p->f->item[p->group_item[k][q]].value;
        if ( cls == 65 || cls == 70 || cls == 68 || cls == 34 )
        {
          p->group_used[k] = 1;
          return k;
        }
      }
  return -1;
}

/* the statement a jump statement's group makes (a migrated goto, break, continue or
   { return; }, with its case/default labels; its target the block it sits at) */
static int p_group_statement(Parser *p, int g, int target)
{
  int n = p->group_items[g], q = 0, i, jump, wrap = -1, top = -1, *link = &top;
#define GCLS(at) p->f->item[p->group_item[g][at]].value
#define GID(at) p->f->item[p->group_item[g][at]].ident
  /* case/default labels: one statement per run (case labels share one) */
  while ( q < n && (GCLS(q) == 56 || GCLS(q) == 44) )
  {
    if ( GCLS(q) == 44 )
    {
      i = p_new(p, INV_ST_DEFAULT);
      p->s->stmt[i].ident[0] = GID(q);
      ++q;
    }
    else
    {
      i = p_new(p, INV_ST_CASE);
      p->s->stmt[i].item_first = p->switch_cases_next, p->s->stmt[i].items = 0;
      while ( q < n && GCLS(q) == 56 )
      {
        if ( p->s->stmt[i].items < INV_STMT_IDENTS )
          p->s->stmt[i].ident[p->s->stmt[i].items] = GID(q);
        ++p->s->stmt[i].items, ++q, ++p->switch_cases_next;
      }
    }
    *link = i;
    link = &p->s->stmt[i].child;
  }
  if ( q < n && GCLS(q) == 18 )
  {
    wrap = p_new(p, INV_ST_COMPOUND);
    p->s->stmt[wrap].ident[0] = GID(q);
    p->s->stmt[wrap].value |= 1;               /* label 19 in the compound's first block */
    ++q;
    *link = wrap;
    link = &p->s->stmt[wrap].child;
  }
  if ( q < n && GCLS(q) == 34 )
  {
    jump = p_new(p, INV_ST_RETURN);
    p->s->stmt[jump].ident[0] = GID(q);
    ++q;
  }
  else
  {
    int cls = q < n ? GCLS(q) : 65;
    jump = p_new(p, cls == 70 ? INV_ST_BREAK : cls == 68 ? INV_ST_CONTINUE : INV_ST_GOTO);
    p->s->stmt[jump].ident[0] = q < n ? GID(q) : 0;
    ++q;
    if ( cls == 65 )
    {
      int k;
      for ( k = 0; target >= 0 && k < p->f->nitems; ++k )
        if ( p->f->item[k].block == target && p->f->item[k].kind == INV_IT_LABEL && p->f->item[k].value == 20 )
        {
          p->s->stmt[jump].ident[2] = p->f->item[k].ident;
          break;
        }
    }
  }
  *link = jump;
  if ( q < n && GCLS(q) == 19 && wrap >= 0 )
    p->s->stmt[wrap].ident[1] = GID(q), ++q;
  if ( q < n && GCLS(q) == 80 )
    p->s->stmt[jump].ident[1] = GID(q), ++q;
  else if ( p->group_kind[g] == 2 && p->s->stmt[jump].kind != INV_ST_RETURN )
  {
    /* its 80 moved alone before its labels: a lone one at the same block */
    int l = p_group_pop(p, target, 1);
    if ( l >= 0 )
      p->s->stmt[jump].ident[1] = p->f->item[p->group_item[l][0]].ident;
  }
#undef GCLS
#undef GID
  return top;
}

/* opt_tail (cross jumping) undone: a block whose tail matched a later block's lost its
   code from the match on, its labels went to the head of the branch block it now jumps
   to (groups kind 4 there), its scope actions stayed.  At a position where the block
   has nothing left but scope actions and that jump: the branch block, else -1 */
static int p_tail_block(Parser *p)
{
  int at = p->pos, b = p_block_at(p, at);
  const InvFlowItem *it;
  if ( !p->folded || b < 0 || p->f->block[b].exit != 2 )
    return -1;
  for ( ; (it = p_item(p, at)) != 0; ++at )
    if ( it->kind != INV_IT_ACTION || (it->value != 24 && it->value != 25) || it->block != b )
      return -1;
  if ( p_exit_block(p, at) != b )
    return -1;
  return p->f->block[b].target;
}

/* the last unused group of the kind at the block whose label is of the class (any
   statement's: -1) */
static int p_group_pop_class(Parser *p, int block, int kind, int cls)
{
  int k;
  if ( block < 0 )
    return -1;
  for ( k = p->group_first[block] + p->group_count[block] - 1; k >= p->group_first[block]; --k )
    if ( !p->group_used[k] && p->group_kind[k] == kind )
    {
      int c = p->f->item[p->group_item[k][0]].value;
      if ( cls >= 0 ? c == cls : (c == 35 || c == 34 || c == 20 || c == 33) )
      {
        p->group_used[k] = 1;
        return k;
      }
    }
  return -1;
}

/* the next statement of a redirected tail: its label the branch block's (the last one
   first: the tails went to its head in block order), an expression's code the matching
   statement's of the tail the branch block holds (the j-th of its own expression
   statements), a return's tree the branch block's */
static int p_tail_statement(Parser *p)
{
  int v = p_tail_block(p), g, b = p_block_at(p, p->pos), i, cls;
  if ( v < 0 || (g = p_group_pop_class(p, v, 4, -1)) < 0 )
    return -1;
  if ( p->tail_from != b )
    p->tail_from = b, p->tail_uses = 0;
  cls = p->f->item[p->group_item[g][0]].value;
  i = p_new(p, cls == 35 ? INV_ST_EXPR : cls == 34 ? INV_ST_RETURN : cls == 20 ? INV_ST_LABEL : INV_ST_EMPTY);
  p->s->stmt[i].ident[0] = p->f->item[p->group_item[g][0]].ident;
  if ( cls == 35 )
  {
    int k, j = 0, first = -1, n = 0;
    for ( k = 0; k < p->f->nitems && p->f->item[k].block <= v; ++k )
      if ( p->f->item[k].block == v && p->f->item[k].kind == INV_IT_LABEL && p->f->item[k].value == 35 && j++ == p->tail_uses )
      {
        for ( first = k + 1; first + n < p->f->nitems && p->f->item[first + n].block == v && p->f->item[first + n].kind == INV_IT_EXPR; ++n )
          ;
        break;
      }
    if ( first < 0 || !n )
    {
      p_fail(p, "no tail statement to match");
      return i;
    }
    p->s->stmt[i].item_first = first, p->s->stmt[i].items = n;
    p->s->stmt[i].value |= INV_STMT_SHARED_ITEMS;   /* the matching statement's items */
    ++p->tail_uses;
  }
  else if ( cls == 34 )
  {
    p->s->stmt[i].ident[1] = p->f->block[v].exit == 4 ? p->f->block[v].tree : 0;
    if ( p_exit_block(p, p->pos) == b )
      ++p->pos;                                  /* the jump: the return's */
  }
  else if ( cls == 20 )
    p->s->stmt[i].child = p_statement(p);
  return i;
}

/* a parse point to come back to (a folded if read two ways) */
typedef struct
{
  int pos, count, pending19, switch_cases_next, switch_default_seen, error, groups, tail_from, tail_uses;
  int used[4096];
} PMark;

static PMark p_marks[64];   /* per nesting level of folded ifs */
static int p_mark_depth;

static void p_mark(Parser *p, PMark *m)
{
  int k;
  m->pos = p->pos, m->count = p->s->count, m->pending19 = p->pending19, m->switch_cases_next = p->switch_cases_next;
  m->switch_default_seen = p->switch_default_seen, m->error = p->error, m->groups = p->groups;
  m->tail_from = p->tail_from, m->tail_uses = p->tail_uses;
  for ( k = 0; k < p->groups; ++k )
    m->used[k] = p->group_used[k];
}

static void p_back(Parser *p, const PMark *m)
{
  int k;
  p->pos = m->pos, p->s->count = m->count, p->pending19 = m->pending19, p->switch_cases_next = m->switch_cases_next;
  p->switch_default_seen = m->switch_default_seen, p->error = m->error;
  p->tail_from = m->tail_from, p->tail_uses = m->tail_uses;
  for ( k = 0; k < m->groups; ++k )
    p->group_used[k] = m->used[k];
  if ( !p->error )
    p->why[0] = 0;
}

/* whether block x begins at the position (past fall-through exits, and a then part's
   jump to an else's join), or a jump to x is next (the join an empty jump block the
   condition's chain went through: 0x100, the jump statement's labels at x) */
static int p_reaches(Parser *p, int at, int x)
{
  int ft = p_first_token(p, x), b, k;
  for ( k = 0; k < 2; ++k )
  {
    while ( at != ft && (b = p_exit_block(p, at)) >= 0 && p->f->block[b].exit == 1 )
      ++at;
    if ( at == ft )
      return 1;
    if ( k || (b = p_exit_block(p, at)) < 0 || p->f->block[b].exit != 2 )
      return 0;
    if ( p->f->block[b].target == x )
      return 1;
    ++at;
  }
  return at == ft;
}

static int p_statement(Parser *p)
{
  const InvFlowItem *it;
  int i, b;
  p_skip_falls(p);
  it = p_item(p, p->pos);
  if ( p->folded && p->pos < p->ntokens && p->token[p->pos] >= 0 && (p->pos == 0 || p_block_at(p, p->pos - 1) != p_block_at(p, p->pos)) )
  {
    /* a while whose empty body made its test the next block: its entry jump (to the next
       block) a fall-through and gone; the block holds the body's labels, 38, 80 and the
       test branching back to itself */
    int bb = p_block_at(p, p->pos), k, has38 = 0;
    for ( k = 0; k < p->f->nitems; ++k )
      if ( p->f->item[k].block == bb && p->f->item[k].kind == INV_IT_LABEL && p->f->item[k].value == 38 && k + 1 < p->f->nitems
           && p->f->item[k + 1].block == bb && p->f->item[k + 1].kind == INV_IT_LABEL && p->f->item[k + 1].value == 80 )
        has38 = 1;
    if ( has38 && p->f->block[bb].exit == 3 && p->f->block[bb].target == bb && p->while_body_block != bb )
    {
      InvStmt *st;
      int c, tree = p->f->block[bb].tree, saved = p->while_body_block;
      i = p_new(p, INV_ST_WHILE);
      st = &p->s->stmt[i];
      /* prepare_node_record's kind: 7 with the condition's copy, 2 when it has side effects
         or a call (the copy is gone with the jump: any tree) */
      st->value = tree && (node_has_side_effects((void *)tree) || node_contains_call((void *)tree)) ? 4 : 0;
      st->ident[3] = st->value & 4 ? 0 : -1;
      p->while_body_block = bb;
      st->child = p_list_until_label(p, 38);
      p->while_body_block = saved;
      st = &p->s->stmt[i];
      st->ident[0] = p_label(p, 38);
      st->ident[1] = p_label(p, 80);
      c = p_cond(p, 66);
      p->s->stmt[i].ident[4] = c;
      p->s->stmt[i].ident[2] = p_label(p, 66);
      return i;
    }
  }
  if ( !it && p->folded )
  {
    /* a jump whose labels fold_branches moved to its target (an empty jump block, or
       one merged into the block before: its exit at a statement's position): a jump
       statement (its group there), unless it is a while loop's entry (its target the
       test block with 38) */
    int t, k, test = 0;
    b = p_exit_block(p, p->pos);
    if ( b >= 0 && p->f->block[b].exit == 2 && (t = p->f->block[b].target) >= 0 )
    {
      for ( k = 0; k < p->f->nitems; ++k )
        if ( p->f->item[k].block == t && p->f->item[k].kind == INV_IT_LABEL && p->f->item[k].value == 38 )
          test = 1;
      if ( !test )
      {
        int g = p_group_pop(p, t, 0);
        if ( g < 0 )
          g = p_group_pop(p, t, 2);
        if ( g >= 0 )
        {
          ++p->pos;
          return p_group_statement(p, g, t);
        }
      }
    }
  }
  if ( !it )
  {
    /* a statement beginning with an exit: a while loop's entry jump */
    b = p_exit_block(p, p->pos);
    if ( b >= 0 && (p->f->block[b].exit == 7 || p->f->block[b].exit == 2) )
    {
      InvStmt *st;
      i = p_new(p, INV_ST_WHILE);
      st = &p->s->stmt[i];
      st->value = p->f->block[b].exit == 2 ? 4 : 0;
      st->ident[3] = p->f->block[b].tree;
      ++p->pos;
      st->child = p_list_until_label(p, 38);
      st = &p->s->stmt[i];
      st->ident[0] = p_label(p, 38);
      st->ident[1] = p_label(p, 80);
      {
        int c = p_cond(p, 66);
        p->s->stmt[i].ident[4] = c;
      }
      st = &p->s->stmt[i];
      st->ident[2] = p_label(p, 66);
      return i;
    }
    p_fail(p, "statement expected");
    return p_new(p, INV_ST_EMPTY);
  }
  if ( it->kind == INV_IT_ACTION && it->value == 24 )
    return p_compound(p, 0);
  if ( it->kind == INV_IT_ACTION && it->value == 18 )
  {
    InvStmt *st;
    i = p_new(p, INV_ST_DECL);
    st = &p->s->stmt[i];
    st->item_first = p->token[p->pos], st->items = 0;
    while ( (it = p_item(p, p->pos)) && ((it->kind == INV_IT_ACTION && it->value == 18) || (it->kind == INV_IT_LABEL && it->value == 32)
                                         || (it->kind == INV_IT_EXPR && st->items)) )
      ++st->items, ++p->pos;
    return i;
  }
  if ( it->kind != INV_IT_LABEL )
  {
    p_fail(p, "label expected");
    return p_new(p, INV_ST_EMPTY);
  }
  switch ( it->value )
  {
    case 33:
      i = p_new(p, INV_ST_EMPTY);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      return i;
    case 35:
      i = p_new(p, INV_ST_EXPR);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      p_items(p, &p->s->stmt[i]);
      return i;
    case 34:
      i = p_new(p, INV_ST_RETURN);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      p_items(p, &p->s->stmt[i]);
      if ( p->folded )
      {
        /* remove_tail_recursion made a value-less return a jump (2) to the exit block,
           fold_branches a fall-through when that block is next (1, or merged) */
        b = p_exit_block(p, p->pos);
        if ( b < 0 && p_is_label(p, p->pos, 19) && p_exit_block(p, p->pos + 1) >= 0 )
        {
          p->pending19 = p_item(p, p->pos++)->ident;
          b = p_exit_block(p, p->pos);
        }
        if ( b >= 0 && p->f->block[b].exit == 4 )
          p->s->stmt[i].ident[1] = p->f->block[b].tree, ++p->pos;
        else if ( b >= 0 && (p->f->block[b].exit == 2 || p->f->block[b].exit == 1) )
          ++p->pos;
        return i;
      }
      b = p_exit(p, 4);
      if ( b >= 0 )
        p->s->stmt[i].ident[1] = p->f->block[b].tree;
      return i;
    case 70:
    case 68:
    case 65:
      i = p_new(p, it->value == 70 ? INV_ST_BREAK : it->value == 68 ? INV_ST_CONTINUE : INV_ST_GOTO);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      if ( p->folded )
      {
        /* the jump's label 80 at its target's head (bb_aire in fold_branches); a jump to
           the next block a fall-through */
        int t, g;
        b = p_exit_block(p, p->pos);
        if ( b >= 0 && (p->f->block[b].exit == 2 || p->f->block[b].exit == 1) )
          ++p->pos;
        t = b >= 0 && p->f->block[b].exit == 2 ? p->f->block[b].target : b >= 0 ? b + 1 : p_block_at(p, p->pos);
        g = p_group_pop(p, t, 1);
        if ( g >= 0 )
          p->s->stmt[i].ident[1] = p->f->item[p->group_item[g][0]].ident;
        if ( p->s->stmt[i].kind == INV_ST_GOTO )
        {
          int k;
          for ( k = 0; t >= 0 && k < p->f->nitems; ++k )
            if ( p->f->item[k].block == t && p->f->item[k].kind == INV_IT_LABEL && p->f->item[k].value == 20 )
            {
              p->s->stmt[i].ident[2] = p->f->item[k].ident;
              break;
            }
        }
        return i;
      }
      b = p_exit(p, 2);
      if ( b >= 0 )
      {
        p->s->stmt[i].ident[1] = p->f->block[b].jump_label;
        if ( p->s->stmt[i].kind == INV_ST_GOTO )
        {
          /* the label: its symbol is the target block's label 20 */
          int t = p->f->block[b].target, k;
          for ( k = 0; t >= 0 && k < p->f->nitems; ++k )
            if ( p->f->item[k].block == t && p->f->item[k].kind == INV_IT_LABEL && p->f->item[k].value == 20 )
            {
              p->s->stmt[i].ident[2] = p->f->item[k].ident;
              break;
            }
        }
      }
      return i;
    case 20:
      i = p_new(p, INV_ST_LABEL);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      p->s->stmt[i].child = p_statement(p);
      return i;
    case 46:
      i = p_new(p, INV_ST_ASM);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      p->s->stmt[i].item_first = p->token[p->pos];
      p->s->stmt[i].items = 1;
      ++p->pos;
      return i;
    case 36:
    {
      InvStmt *st;
      i = p_new(p, INV_ST_IF);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      if ( p->folded )
      {
        /* the then part S read on (its condition's false target the block after S), or
           (opt_fold's rule 4: S a jump in an empty block falling into that target, the
           condition negated to the jump's target and S's labels moved there) a jump
           statement from the target's groups */
        PMark *mark = &p_marks[p_mark_depth < 63 ? p_mark_depth : 63];
        int c, x, then, ok;
        ++p_mark_depth;
        p_mark(p, mark);
        c = p_cond(p, 0);
        x = p->cond_x;
        then = p_statement(p);
        ok = !p->error && (x < 0 || p_reaches(p, p->pos, x));
        if ( !ok )
        {
          int g = -1, j;
          p_back(p, mark);
          p->cond_jump = 1;
          c = p_cond(p, 0);
          p->cond_jump = 0;
          j = p->cond_x;
          if ( !p->error && j >= 0 )
            g = p_group_pop_jump(p, j);
          if ( g < 0 && !p->error && j >= 0 )
          {
            /* the then part a redirected tail ({ return v; } or return v; whose labels
               opt_tail moved to the branch block, the jump left then rule 4's) */
            int g18 = p_group_pop_class(p, j, 4, 18), g34 = p_group_pop_class(p, j, 4, 34);
            if ( g34 >= 0 )
            {
              int ret = p_new(p, INV_ST_RETURN), wrap = -1;
              const InvFlowItem *a;
              p->s->stmt[ret].ident[0] = p->f->item[p->group_item[g34][0]].ident;
              p->s->stmt[ret].ident[1] = p->f->block[j].exit == 4 ? p->f->block[j].tree : 0;
              then = ret;
              if ( g18 >= 0 )
              {
                wrap = p_new(p, INV_ST_COMPOUND);
                p->s->stmt[wrap].ident[0] = p->f->item[p->group_item[g18][0]].ident;
                p->s->stmt[wrap].child = ret;
                then = wrap;
                /* its scope begin left in the jump block (removed: to the next block's
                   head), its scope end and 19 the next block's */
                p_skip_falls(p);
                if ( (a = p_item(p, p->pos)) && a->kind == INV_IT_ACTION && a->value == 24 )
                  ++p->pos;
                p_skip_falls(p);
                if ( (a = p_item(p, p->pos)) && a->kind == INV_IT_ACTION && a->value == 25 )
                  ++p->pos;
                if ( p_is_label(p, p->pos, 19) )
                  p->s->stmt[wrap].ident[1] = p_item(p, p->pos++)->ident;
                else
                  p_fail(p, "label 19 expected");
              }
              p->s->stmt[i].ident[1] = c;
              p->s->stmt[i].child = then;
              --p_mark_depth;
              return i;
            }
            if ( g18 >= 0 )
              p->group_used[g18] = 0;
          }
          if ( g >= 0 )
          {
            int q, braces = 0;
            then = p_group_statement(p, g, j);
            for ( q = 0; q < p->group_items[g]; ++q )
              if ( p->f->item[p->group_item[g][q]].value == 18 )
                braces = 1;
            if ( braces )
            {
              /* S a compound: its scope begin stayed in the jump block (the block, an
                 empty fall, removed: its actions to the next block's head, 0x2000), its
                 scope end is the next block's */
              const InvFlowItem *a;
              p_skip_falls(p);
              if ( (a = p_item(p, p->pos)) && a->kind == INV_IT_ACTION && a->value == 24 )
                ++p->pos;
              p_skip_falls(p);
              if ( (a = p_item(p, p->pos)) && a->kind == INV_IT_ACTION && a->value == 25 )
                ++p->pos;
            }
            p->s->stmt[i].ident[1] = c;
            p->s->stmt[i].child = then;
            --p_mark_depth;
            return i;
          }
          p_back(p, mark);
          c = p_cond(p, 0);
          then = p_statement(p);
        }
        --p_mark_depth;
        p->s->stmt[i].ident[1] = c;
        p->s->stmt[i].child = then;
      }
      else
      {
        int c = p_cond(p, 0);
        p->s->stmt[i].ident[1] = c;
        p->s->stmt[i].child = p_statement(p);
      }
      /* else: the then part's jump to the join (when it falls through), label 37 */
      {
        int at = p->pos, jb;
        while ( (jb = p_exit_block(p, at)) >= 0 && p->f->block[jb].exit == 1 )
          ++at;
        if ( (jb = p_exit_block(p, at)) >= 0 && p->f->block[jb].exit == 2 && !p->f->block[jb].jump_label )
        {
          int after = at + 1;
          while ( p_exit_block(p, after) >= 0 && p->f->block[p_exit_block(p, after)].exit == 1 )
            ++after;
          if ( p_is_label(p, after, 37) )
            at = after;
        }
        if ( p_is_label(p, at, 37) )
        {
          p->pos = at;
          st = &p->s->stmt[i];
          st->ident[2] = p_item(p, p->pos++)->ident;
          st->child2 = p_statement(p);
        }
      }
      return i;
    }
    case 40:
    {
      InvStmt *st;
      i = p_new(p, INV_ST_FOR);
      st = &p->s->stmt[i];
      st->ident[0] = it->ident;
      ++p->pos;
      p_items(p, st);
      b = p_exit(p, 0);
      st = &p->s->stmt[i];
      if ( b >= 0 )
      {
        st->value |= p->f->block[b].exit == 2 ? 4 : 0;
        st->ident[6] = p->f->block[b].tree;
      }
      p_skip_falls(p);
      if ( p_is_label(p, p->pos, 33) && p_is_label(p, p->pos + 1, 69) )
        st->ident[7] = p_item(p, p->pos++)->ident;
      else
        st->child = p_list_until_label(p, 69);
      st = &p->s->stmt[i];
      st->ident[1] = p_label(p, 69);
      st->ident[2] = p_label(p, 71);
      st->ident[3] = p_label(p, 80);
      {
        InvStmt incr;
        p_items(p, &incr);
        st = &p->s->stmt[i];
        st->item2_first = incr.item_first, st->items2 = incr.items;
      }
      st->ident[4] = p_label(p, 41);
      st->ident[5] = p_label(p, 80);
      {
        int c = p_cond(p, 0);
        p->s->stmt[i].ident[8] = c;
      }
      return i;
    }
    case 38:
    {
      /* a while with a constant condition: 38 and 80 first */
      InvStmt *st;
      i = p_new(p, INV_ST_WHILE);
      st = &p->s->stmt[i];
      st->value = 1 | 2;
      st->ident[0] = it->ident;
      ++p->pos;
      st->ident[1] = p_label(p, 80);
      b = p_exit_block(p, p->pos);
      if ( b >= 0 && p->f->block[b].exit == 2 && !p->f->block[b].jump_label && p_first_token(p, b) <= p->pos )
        st->value = 1, ++p->pos;                    /* while (0): the jump to the break block */
      st->child = p_list_until_jump(p, p_block_at(p, p->pos - 1));
      st = &p->s->stmt[i];
      p_exit(p, 2);
      st->ident[2] = p_label(p, 66);
      return i;
    }
    case 39:
    {
      InvStmt *st;
      i = p_new(p, INV_ST_DO);
      st = &p->s->stmt[i];
      st->ident[0] = it->ident;
      ++p->pos;
      st->ident[1] = p_label(p, 80);
      st->child = p_statement(p);
      st = &p->s->stmt[i];
      st->ident[2] = p_label(p, 67);
      {
        int c = p_cond_open(p, 1);
        p->s->stmt[i].ident[4] = c;
      }
      return i;
    }
    case 42:
    {
      InvStmt *st;
      i = p_new(p, INV_ST_SWITCH);
      st = &p->s->stmt[i];
      st->ident[0] = it->ident;
      ++p->pos;
      p_items(p, st);
      b = p_exit(p, 5);
      st = &p->s->stmt[i];
      if ( b >= 0 )
        st->ident[1] = p->f->block[b].tree, p->switch_cases_first = p->f->block[b].case_first, p->switch_cases_next = p->f->block[b].case_first;
      {
        int saved_block = p->switch_block, saved_level = p->switch_body_level, saved_seen = p->switch_default_seen;
        p->switch_block = b, p->switch_body_level = p->compound_level + 1, p->switch_default_seen = 0;
        st->child = p_statement(p);
        p->switch_block = saved_block, p->switch_body_level = saved_level, p->switch_default_seen = saved_seen;
      }
      st = &p->s->stmt[i];
      st->ident[2] = p_label(p, 45);
      return i;
    }
    case 56:
    {
      /* case labels (one or more on a statement): the switch's next table entries */
      InvStmt *st;
      i = p_new(p, INV_ST_CASE);
      st = &p->s->stmt[i];
      st->item_first = p->switch_cases_next, st->items = 0;
      while ( p_skip_falls(p), p_is_label(p, p->pos, 56) )
      {
        if ( st->items < INV_STMT_IDENTS )
          st->ident[st->items] = p_item(p, p->pos)->ident;
        ++st->items, ++p->pos, ++p->switch_cases_next;
      }
      st->child = p_statement(p);
      return i;
    }
    case 44:
      p->switch_default_seen = 1;
      i = p_new(p, INV_ST_DEFAULT);
      p->s->stmt[i].ident[0] = it->ident;
      ++p->pos;
      p->s->stmt[i].child = p_statement(p);
      return i;
    default:
    {
      char what[40];
      lib_sprintf(what, "label class %d not inverted", it->value);
      p_fail(p, what);
      return p_new(p, INV_ST_EMPTY);
    }
  }
}

int inv_statement_list(const InvFlow *flow, InvStmts *out, char *why, int why_size)
{
  static Parser parser;
  Parser *p = &parser;
  int b, i = 0, root, k;
  InvStmt *fn;
  p->f = flow, p->s = out, p->why = why, p->why_size = why_size, p->error = 0, p->pos = 0, p->ntokens = 0, p->pending19 = 0;
  p->switch_cases_first = p->switch_cases_next = 0, p->folded = 0, p->groups = 0;
  p->compound_level = 0, p->switch_block = -1, p->switch_body_level = -1, p->switch_default_seen = 0, p->while_body_block = -1;
  p->cond_jump = 0, p->cond_x = -1, p->tail_from = -1, p->tail_uses = 0;
  why[0] = 0;
  out->count = 0;
  for ( b = 0; b < flow->nblocks; ++b )
  {
    for ( ; i < flow->nitems && flow->item[i].block == b; ++i )
      p->token[p->ntokens++] = i;
    p->token[p->ntokens++] = -1 - b;
  }
  root = p_new(p, INV_ST_FUNCTION);
  /* the first block: the entry action and the parameters' actions up to the body's
     scope begin */
  fn = &out->stmt[root];
  fn->item_first = 0, fn->items = 0;
  for ( k = 0; k < flow->nitems && flow->item[k].block == 0 && !(flow->item[k].kind == INV_IT_ACTION && flow->item[k].value == 24); ++k )
    ++fn->items, ++p->pos;
  out->stmt[root].child = p_compound(p, 1);
  out->stmt[root].ident[0] = p_label(p, 17);
  p_skip_falls(p);
  if ( !p->error && p->pos < p->ntokens )
    p_fail(p, "tokens after the function");
  return p->error ? -1 : root;
}

extern int __cdecl ccm_same_expression(int a, int b) __asm__("FUN_004848f7");

static int flow_equal(const InvFlow *a, const InvFlow *b, char *why, int same_expressions);

int inv_statement_flow_equal(const InvFlow *a, const InvFlow *b, char *why, int why_size)
{
  (void)why_size;
  return flow_equal(a, b, why, 0);
}

/* equal but for expression items and exit trees that are other nodes the compiler's
   same_expression finds equal (opt_tail's removed copies) */
int inv_statement_flow_equal_expressions(const InvFlow *a, const InvFlow *b, char *why, int why_size)
{
  (void)why_size;
  return flow_equal(a, b, why, 1);
}

static int flow_equal(const InvFlow *a, const InvFlow *b, char *why, int same_expressions)
{
  int k;
  why[0] = 0;
  if ( a->nblocks != b->nblocks )
  {
    lib_sprintf(why, "%d blocks, %d modelled", a->nblocks, b->nblocks);
    return 0;
  }
  if ( a->nitems != b->nitems )
  {
    lib_sprintf(why, "%d items, %d modelled", a->nitems, b->nitems);
    return 0;
  }
  for ( k = 0; k < a->nitems; ++k )
  {
    const InvFlowItem *x = &a->item[k], *y = &b->item[k];
    if ( x->kind != y->kind || x->value != y->value || x->block != y->block
         || (x->ident != y->ident && !(same_expressions && x->kind == INV_IT_EXPR && x->ident && y->ident && ccm_same_expression(x->ident, y->ident))) )
    {
      lib_sprintf(why, "item %d: kind %d value %d block %d, modelled kind %d value %d block %d", k, x->kind, x->value, x->block, y->kind, y->value, y->block);
      return 0;
    }
  }
  for ( k = 0; k < a->nblocks; ++k )
  {
    const InvFlowBlock *x = &a->block[k], *y = &b->block[k];
    int uses_target = x->exit == 2 || x->exit == 3 || x->exit == 5 || x->exit == 7, uses_tree = x->exit >= 3 && x->exit <= 7 && x->exit != 6;
    if ( y->tree == -1 )
      uses_tree = 0;           /* a tree the folded flow no longer has (a removed loop entry's copy) */
    if ( x->exit != y->exit || (uses_target && x->target != y->target)
         || (uses_tree && ((x->tree != y->tree && !(same_expressions && x->tree && y->tree && ccm_same_expression(x->tree, y->tree)))
                           || x->tree_lnot != y->tree_lnot))
         || x->jump_label != y->jump_label || x->cases != y->cases )
    {
      lib_sprintf(why, "block %d: exit %d target %d tree %d label %d, modelled exit %d target %d tree %d label %d", k, x->exit, x->target, x->tree != 0,
                  x->jump_label != 0, y->exit, y->target, y->tree != 0, y->jump_label != 0);
      return 0;
    }
  }
  return 1;
}

static InvFlow folded_work;
const InvFlow *inv_statement_list_folded_flow(void)
{
  return &folded_work;
}

/* the moved labels' identities: fold_branches moves labels as opaque items, so the
   statements refolded (remove_tail_recursion and the fold model) put a label where the
   real fold put one; a label of the same class at the same place with another identity
   gets the real one, in the statements (a permutation of the moved labels: which jump's
   80 is which, read off the forward model) */
static void p_fix_idents(InvStmts *s, int root, const InvFlow *real)
{
  static InvFlow model, refolded;
  static int from[INV_FLOW_ITEMS], to[INV_FLOW_ITEMS];
  int round;
  for ( round = 0; round < 4; ++round )
  {
    int n = 0, k, q, j, exit_block = -1;
    if ( !inv_statement_list_emit(s, root, &folded_work, &model) )
      return;
    for ( q = 0; q < model.nitems; ++q )
      if ( model.item[q].kind == INV_IT_LABEL && model.item[q].value == 17 )
        exit_block = model.item[q].block;
    inv_fold_branches_tail_model(&model, exit_block);
    inv_fold_branches_model(&model, &refolded, 0, 1, 0);
    if ( refolded.nitems != real->nitems )
      return;
    for ( k = 0; k < real->nitems; ++k )
    {
      const InvFlowItem *x = &real->item[k], *y = &refolded.item[k];
      if ( x->kind != y->kind || x->value != y->value || x->block != y->block )
        return;
      if ( x->kind == INV_IT_LABEL && x->ident != y->ident )
      {
        for ( j = 0; j < n && from[j] != y->ident; ++j )
          ;
        if ( j < n )
          return;                                /* one label two places: not a renaming */
        from[n] = y->ident, to[n++] = x->ident;
      }
    }
    if ( !n )
      return;
    for ( q = 0; q < s->count; ++q )
      for ( k = 0; k < INV_STMT_IDENTS; ++k )
        for ( j = 0; j < n; ++j )
          if ( s->stmt[q].ident[k] == from[j] && (unsigned int)from[j] > 0x10000 )
          {
            s->stmt[q].ident[k] = to[j];
            break;
          }
  }
}

int inv_statement_list_folded(const InvFlow *flow, InvStmts *out, char *why, int why_size)
{
#define work folded_work
  static Parser parser;
  Parser *p = &parser;
  int b, i = 0, root, k, exit_block = -1;
  InvStmt *fn;
  /* the exit block: the one with label 17 */
  for ( k = 0; k < flow->nitems; ++k )
    if ( flow->item[k].kind == INV_IT_LABEL && flow->item[k].value == 17 )
      exit_block = flow->item[k].block;
  /* the working flow: the moved labels detached into their block's groups */
  work = *flow;
  work.nitems = 0;
  p->groups = 0;
  for ( b = 0; b < flow->nblocks; ++b )
  {
    int first = -1;
    const InvFlowItem *kept = 0;     /* the block's last item left in place */
    p->group_first[b] = p->groups, p->group_count[b] = 0;
    for ( k = 0; k < flow->nitems; ++k )
      if ( flow->item[k].block == b )
      {
        first = k;
        break;
      }
    for ( k = first; first >= 0 && k < flow->nitems && flow->item[k].block == b; )
    {
      const InvFlowItem *x = &flow->item[k], *y = k + 1 < flow->nitems && flow->item[k + 1].block == b ? &flow->item[k + 1] : 0;
      const InvFlowItem *z = k + 2 < flow->nitems && flow->item[k + 2].block == b ? &flow->item[k + 2] : 0;
      const InvFlowItem *w = k > first ? &flow->item[k - 1] : 0;
      int n = 0, q = k, cls, kind = 0;
      /* an empty jump block's labels moved (move_labels: its labels in order, then its
         jump label): case/default labels, a compound's 18, the jump statement, 19, 80;
         or { return; } (its scope actions left behind) */
#define CLS(at) ((at) < flow->nitems && flow->item[at].block == b && flow->item[at].kind == INV_IT_LABEL ? flow->item[at].value : -1)
      while ( (cls = CLS(q)) == 56 || cls == 44 )
        ++q;
      if ( CLS(q) == 18 && !(w && w->kind == INV_IT_ACTION && w->value == 24 && q == k) )
        ++q;
      if ( (cls = CLS(q)) == 65 || cls == 70 || cls == 68 )
      {
        ++q;
        if ( CLS(q) == 19 )
          ++q;
        if ( CLS(q) == 80 )
          n = q + 1 - k;
        else if ( q < flow->nitems && flow->item[q].block == b )
          n = q - k, kind = 2;                   /* more of the block after it: moved there */
      }
      else if ( CLS(q) == 34 && q > k && CLS(q - 1) == 18 && CLS(q + 1) == 19 )
        n = q + 2 - k;
      if ( !n && x->kind == INV_IT_LABEL && x->value == 80
           && !(w && w->kind == INV_IT_LABEL && (w->value == 38 || w->value == 39 || w->value == 41 || w->value == 71)) )
        n = 1, kind = 1;                         /* a remaining jump's label */
      if ( !n && x->kind == INV_IT_LABEL && x->value == 19
           && !(kept && ((kept->kind == INV_IT_ACTION && kept->value == 25)
                         || (kept->kind == INV_IT_LABEL && (kept->value == 34 || kept->value == 65 || kept->value == 70 || kept->value == 68)))) )
        n = 1, kind = 3;                         /* a compound's end moved: 19 follows its
                                                    scope end, or a jump in the closed block */
      if ( !n && x->kind == INV_IT_LABEL )
      {
        /* opt_tail's redirected tails: their labels at the branch block's head, out of
           their places (an expression statement's 35 without its code, a return's 34
           before another statement's label, a compound's 18 not after its scope begin) */
        const InvFlowItem *nx = k + 1 < flow->nitems && flow->item[k + 1].block == b ? &flow->item[k + 1] : 0;
        if ( (x->value == 35 && !(nx && nx->kind == INV_IT_EXPR))
             || (x->value == 34 && nx && nx->kind == INV_IT_LABEL && nx->value != 19)
             || (x->value == 18 && !(kept && kept->kind == INV_IT_ACTION && kept->value == 24)) )
          n = 1, kind = 4;
      }
#undef CLS
      (void)y, (void)z;
      if ( n && n <= 8 && p->groups < 4096 )
      {
        for ( q = 0; q < n; ++q )
          p->group_item[p->groups][q] = k + q;
        p->group_items[p->groups] = n;
        p->group_used[p->groups] = 0;
        p->group_kind[p->groups] = kind;
        ++p->groups, ++p->group_count[b];
        k += n;
        continue;
      }
      work.item[work.nitems++] = *x;
      kept = x;
      ++k;
    }
  }
  /* parse the working flow (labels index the source flow's items through the groups) */
  p->f = &work, p->s = out, p->why = why, p->why_size = why_size, p->error = 0, p->pos = 0, p->ntokens = 0, p->pending19 = 0;
  p->switch_cases_first = p->switch_cases_next = 0, p->folded = 1, p->exit_block = exit_block;
  p->compound_level = 0, p->switch_block = -1, p->switch_body_level = -1, p->switch_default_seen = 0, p->while_body_block = -1;
  p->cond_jump = 0, p->cond_x = -1, p->tail_from = -1, p->tail_uses = 0;
  /* the groups' items are the source flow's: keep them in the working flow's tail */
  {
    int base = work.nitems, g, q;
    for ( g = 0; g < p->groups; ++g )
      for ( q = 0; q < p->group_items[g]; ++q )
      {
        work.item[work.nitems] = flow->item[p->group_item[g][q]];
        work.item[work.nitems].block = -2;
        p->group_item[g][q] = work.nitems++;
      }
    (void)base;
  }
  why[0] = 0;
  out->count = 0;
  for ( b = 0; b < work.nblocks; ++b )
  {
    for ( i = 0; i < work.nitems; ++i )
      ;
  }
  {
    /* tokens: each block's items (in order) then its exit */
    int at = 0;
    for ( b = 0; b < work.nblocks; ++b )
    {
      for ( ; at < work.nitems && work.item[at].block == b; ++at )
        p->token[p->ntokens++] = at;
      p->token[p->ntokens++] = -1 - b;
    }
  }
  root = p_new(p, INV_ST_FUNCTION);
  fn = &out->stmt[root];
  fn->item_first = 0, fn->items = 0;
  for ( k = 0; k < work.nitems && work.item[k].block == 0 && !(work.item[k].kind == INV_IT_ACTION && work.item[k].value == 24); ++k )
    ++fn->items, ++p->pos;
  out->stmt[root].child = p_compound(p, 1);
  out->stmt[root].ident[0] = p_label(p, 17);
  p_skip_falls(p);
  if ( !p->error && p->pos < p->ntokens )
    p_fail(p, "tokens after the function");
  if ( !p->error )
    p_fix_idents(out, root, flow);
  return p->error ? -1 : root;
}
#undef work

/* ---------- the statements as text (C-like, for reading a parse) ---------- */

typedef struct
{
  char *out;
  int size, n;
} Text;

static void t_put(Text *t, const char *s)
{
  while ( *s && t->n < t->size - 1 )
    t->out[t->n++] = *s++;
  t->out[t->n] = 0;
}

static void t_cond(Text *t, const InvStmts *s, int c)
{
  char x[48];
  const InvStmt *st;
  if ( c < 0 )
  {
    t_put(t, "?");
    return;
  }
  st = &s->stmt[c];
  if ( st->kind == INV_ST_CHOICE )
  {
    t_put(t, "(");
    t_cond(t, s, st->ident[0]);
    t_put(t, " ? ");
    t_cond(t, s, st->ident[1]);
    t_put(t, " : ");
    t_cond(t, s, st->ident[2]);
    t_put(t, ")");
    return;
  }
  if ( st->value == 1 || st->value == 2 )
  {
    t_put(t, st->value == 1 ? "1" : "0");
    return;
  }
  lib_sprintf(x, "%st%x.%d", st->items ? "e, " : "", st->ident[0] & 0xfff, st->ident[1] - 2);   /* its LNOT flag, -1 none */
  t_put(t, x);
}

static void t_list(Text *t, const InvStmts *s, int i, int depth);

static void t_statement(Text *t, const InvStmts *s, int i, int depth)
{
  const InvStmt *st = &s->stmt[i];
  char x[64];
  int k;
  for ( k = 0; k < depth; ++k )
    t_put(t, "  ");
  switch ( st->kind )
  {
    case INV_ST_FUNCTION:
      t_put(t, "function\n");
      t_list(t, s, st->child, depth);
      return;
    case INV_ST_COMPOUND:
      t_put(t, "{\n");
      t_list(t, s, st->child, depth + 1);
      for ( k = 0; k < depth; ++k )
        t_put(t, "  ");
      t_put(t, "}\n");
      return;
    case INV_ST_EMPTY:
      t_put(t, ";\n");
      return;
    case INV_ST_EXPR:
      lib_sprintf(x, "e%d@%d.%x;\n", st->items, st->item_first, st->ident[0] & 0xfff);
      t_put(t, x);
      return;
    case INV_ST_DECL:
      t_put(t, "decl;\n");
      return;
    case INV_ST_RETURN:
      t_put(t, st->items ? "return e;\n" : "return;\n");
      return;
    case INV_ST_BREAK:
      t_put(t, "break;\n");
      return;
    case INV_ST_CONTINUE:
      t_put(t, "continue;\n");
      return;
    case INV_ST_GOTO:
      lib_sprintf(x, "goto L%x;\n", st->ident[2] & 0xfff);
      t_put(t, x);
      return;
    case INV_ST_LABEL:
      lib_sprintf(x, "L%x:\n", st->ident[0] & 0xfff);
      t_put(t, x);
      t_list(t, s, st->child, depth);
      return;
    case INV_ST_ASM:
      t_put(t, "asm;\n");
      return;
    case INV_ST_IF:
      lib_sprintf(x, "if.%x (", st->ident[0] & 0xfff);
      t_put(t, x);
      t_cond(t, s, st->ident[1]);
      t_put(t, ")\n");
      t_list(t, s, st->child, depth + 1);
      if ( st->child2 >= 0 )
      {
        for ( k = 0; k < depth; ++k )
          t_put(t, "  ");
        t_put(t, "else\n");
        t_list(t, s, st->child2, depth + 1);
      }
      return;
    case INV_ST_WHILE:
      t_put(t, "while (");
      if ( st->value & 1 )
        t_put(t, st->value & 2 ? "1" : "0");
      else
        t_cond(t, s, st->ident[4]);
      t_put(t, ")\n");
      t_list(t, s, st->child, depth + 1);
      return;
    case INV_ST_DO:
      t_put(t, "do\n");
      t_list(t, s, st->child, depth + 1);
      for ( k = 0; k < depth; ++k )
        t_put(t, "  ");
      t_put(t, "while (");
      t_cond(t, s, st->ident[4]);
      t_put(t, ");\n");
      return;
    case INV_ST_FOR:
      t_put(t, "for (;");
      t_cond(t, s, st->ident[8]);
      t_put(t, ";)\n");
      if ( st->child >= 0 )
        t_list(t, s, st->child, depth + 1);
      return;
    case INV_ST_SWITCH:
      t_put(t, "switch\n");
      t_list(t, s, st->child, depth + 1);
      return;
    case INV_ST_CASE:
      lib_sprintf(x, "case x%d:\n", st->items);
      t_put(t, x);
      t_list(t, s, st->child, depth);
      return;
    case INV_ST_DEFAULT:
      t_put(t, "default:\n");
      t_list(t, s, st->child, depth);
      return;
    default:
      lib_sprintf(x, "?%d\n", st->kind);
      t_put(t, x);
  }
}

static void t_list(Text *t, const InvStmts *s, int i, int depth)
{
  for ( ; i >= 0; i = s->stmt[i].next )
    t_statement(t, s, i, depth);
}

int inv_statement_list_text(const InvStmts *s, int root, char *out, int size)
{
  Text t;
  t.out = out, t.size = size, t.n = 0;
  out[0] = 0;
  t_statement(&t, s, root, 0);
  return t.n;
}

/* ---------- the trace inverse (batch 217): statement at its own level 59 ----------

   statement (00411a57) from its code, the C dialect with code (no 0x200): the break poll
   (poll_break when the counter, raised, reaches 5: next_token's record carries the counter
   then); a pending identifier (the caller's) or the token (next_token) chooses: ';' label
   33, value the unreachable bit; '{' enter_block_scope 1, compound_statement, leave; break
   (inside a loop or switch: bit 2) and continue (bit 8): no scope bytes above
   (scope_bytes_above), label 70/68, a labelled jump (new_label_symbol 80,
   ccm1q_prepare_record on the break/continue jumps), ';', value 64 (break: 2 when
   reachable); case (inside a switch: bit 4): a constant integer (parse_expression 0,
   decay_operand: opcode 8, ccm_header_is_integer) converted to the case type
   (backend_convert_expression_type; a value that cannot fit the switch's width: the
   selector converted and the unreachable case warning), to it unsigned again, its block
   (bb_beg; a full chunk: allocate_block128), label 56, make_symbol_101 of the value,
   add_predecessors 1; further case keywords, then the labelled statement; default: its
   block (bb_beg), the switch's jump to it (set_jump_target), label 44, the statement;
   do: the jump lists saved (save_jump_list), the body block (bb_beg, label 39, a label
   action reserved), the body (0x204 kept, 0xA), while and its condition
   (parse_parenthesized_condition, ';'), constant_condition, the continue block (bb_beg,
   patch_jumps, label 67, new_label_symbol 80), the test (make_logical_not twice, bb_ebcc)
   back to the body, the break block, the lists restored; for: the lists saved, '(', the
   initializer (label 40, its effects added or the no-effect warning), ';', the condition
   (none: 1), constant_condition, new_label_symbol 41, ';', the increment (effects_of),
   labels 69 and 80, ')'; the entry (always true: the test and break labels here; else a
   jump: false, or a copy of the condition tested twice: set_node_record), the join block,
   an empty body (';': label 33, a constant false condition's warning) or the body (0x10A),
   the continue block (patch_jumps, the continue label, labels 71 and 80, the increment
   added), its diagnostics (push_diagnostic_position, check_const_assignments,
   pop_diagnostic_position), the test block (bb_beg, the jump to it, the test and break
   labels) unless always true, its jump (always true: back to the join; a condition:
   bb_ebcc), the break block, the lists restored; goto: an identifier (copy_token_name),
   ';', label 65, a labelled jump (close_with_labelled_jump), the label (find_label_record:
   defined, its block the target; else a pending goto: alloc_pool_2b30_12), bb_beg; if:
   label 36, the condition (constant: true no jump, false a jump; else bb_ebcc of its
   negation), bb_beg, the then part (0x100), else: a jump unless the then part ends,
   bb_beg, the branch's target, label 37, the else part; the join's block and target;
   return: ';' (no scope bytes above; a value function's message or the implicit int
   warning; label 34, bb_eret 0, bb_beg) or a value (parse_expression 0,
   check_const_assignments, ';', label 34, convert_for_assignment to the return type (a
   kind-8 type refused), 0 when none, its address for a result in memory, bb_eret, bb_beg);
   switch: label 42, the condition, its type (copy_words8; an integer; a bit field's kind
   and conversion), the break list saved, the table (alloc_pool_2b30_88, new_label_symbol
   43, reset_current_mode, take_pending_mode_flag), bb_esw, bb_beg, the case type
   (arithmetic_conversion_code, the sizes), the body (0x208 kept, 0x146), the break block,
   no default: the switch's jump to it; the selector's size, a narrower selector's table
   folded (fold_to_width), the list restored, label 45; while: the lists saved,
   new_label_symbol 38, the condition, constant_condition; an empty body (';', label 33,
   bb_beg, the test label; always true: a jump to itself; false: the warning; a condition:
   bb_ebcc to the body; bb_beg, a label reserved) or the entry (a constant: bb_beg, the test
   label, a reserved one, false: the break jump; a condition copied:
   ccm1q_prepare_node_record on the continue jumps), the body block, the body (0x10A), a
   constant's continue jump or the continue block with the test (bb_ebcc back), the break
   block; label 66, new_label_symbol 80, the lists restored; asm: bb_beg, label 46,
   parse_asm_statement, ';', bb_beg; an identifier then ':' a label (find_label_record not
   defined: bb_beg, its symbol (ccm_create_internal_symbol 20), add_label_action,
   define_label_here, bb_beg, the statement); else an expression statement (a name before
   '(' in the list: value 64; label 35, its effects added or the no-effect warning, ';').
   The value: the flags the code returns.  The mid-call state rides in the records: the
   break counter (next_token e), a label's state (find_label_record e, out), no effect
   reported (effects_of e), the switch table (ccm_header_is_integer e at a case,
   backend_type_size_bytes e at the switch's end), the default seen (patch_jumps e), the
   nesting depth (enter_block_scope e).  Refused: the dialect, the no-code mode (0x200),
   the listing, and the messages that end in traps (statement label used, break/continue/
   case outside, a case not constant or duplicated, missing while, goto without a label,
   returning a value from void, a kind-8 return, a nesting of 64, scope bytes released).
   inv_statement_member: 1 when the code run on the arguments gives the trace and the
   value, 0 when not, -1 refused. */
extern signed char dialect_stt __asm__("DAT_004be690");
extern char listing_open_stt __asm__("DAT_004a26b0");
extern char identifier_text_stt __asm__("DAT_004be4e0");
extern char break_jumps_stt __asm__("DAT_004b7130");
extern char continue_jumps_stt __asm__("DAT_004b7158");
extern char switch_case_type_stt __asm__("DAT_004b7140");
extern signed char warnings_stt __asm__("DAT_004be659");
extern char no_effect_warning_stt __asm__("DAT_004a2190");
extern char unreachable_case_warning_stt[] __asm__("DAT_004a2168");
extern char implicit_int_return_stt __asm__("DAT_004a2130");
extern int current_function_symbol_stt __asm__("DAT_004bd6a8");
extern char return_without_expression_stt[] __asm__("s_return_without_expression_004a2458");
extern char return_type_stt __asm__("DAT_004bd680");
extern char returns_void_stt __asm__("DAT_004bd690");
extern char returns_plain_int_stt __asm__("DAT_004bd691");
extern int return_in_memory_stt __asm__("DAT_004bd68c");

typedef struct { const InvDriverCall *calls; int count, k, depth, cur_known; unsigned int cur; } SttState;

static const InvDriverCall *stt_take(SttState *s, int kind)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind )
    return 0;
  if ( kind == INV_DRIVER_PARSE_EXPRESSION || kind == INV_DRIVER_PARSE_CONDITION || kind == INV_DRIVER_CHECK_CONST || kind == INV_DRIVER_EFFECTS_OF
       || kind == INV_DRIVER_ASSIGNMENT_CONVERSION )
    s->cur_known = 0;   /* (an expression's conditional parts build blocks: the current one known again at its next block record) */
  return &s->calls[s->k++];
}

static const InvDriverCall *stt_step_of(SttState *s, unsigned int address)
{
  return s->k < s->count && s->calls[s->k].kind == INV_DRIVER_FOLD_STEP && s->calls[s->k].a == address ? &s->calls[s->k++] : 0;
}

#define STT_TAKE(c, kind) do { if ( !((c) = stt_take(s, (kind))) ) return 0; } while ( 0 )
#define STT_STEP(c, address) do { if ( !((c) = stt_step_of(s, (address))) ) return 0; } while ( 0 )
#define STT_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define STT_RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )
#define STT_CUR(x) do { if ( s->cur_known ) STT_NEED((x) == s->cur); else s->cur = (x), s->cur_known = 1; } while ( 0 )

/* bb_beg: a block after the current one (its old one checked) */
static int stt_bb_beg(SttState *s, unsigned int *block)
{
  const InvDriverCall *c;
  STT_TAKE(c, INV_DRIVER_BB_BEG);
  STT_CUR(c->a);
  s->cur = c->value;
  if ( block )
    *block = c->value;
  return 1;
}

/* place_new_label(class): its record has the current block after */
static int stt_label(SttState *s, unsigned int symbol_class, unsigned int *symbol)
{
  const InvDriverCall *c;
  STT_STEP(c, 0x454de0);
  STT_NEED(c->b == symbol_class);
  STT_CUR(c->out);
  if ( symbol )
    *symbol = c->value;
  return 1;
}

static int stt_new_label(SttState *s, unsigned int symbol_class, unsigned int *symbol)
{
  const InvDriverCall *c;
  STT_STEP(c, 0x454d7b);
  STT_NEED(c->b == symbol_class);
  *symbol = c->value;
  return 1;
}

/* add_label_action(current block, payload) */
static int stt_label_action(SttState *s, unsigned int payload)
{
  const InvDriverCall *c;
  STT_STEP(c, 0x408411);
  STT_CUR(c->b);
  STT_NEED(c->c == payload);
  return 1;
}

static int stt_expect(SttState *s, unsigned int token)
{
  const InvDriverCall *c;
  STT_TAKE(c, INV_DRIVER_EXPECT_TOKEN);
  STT_NEED(c->a == token);
  return 1;
}

/* clear_flag_40_warned: the flags without 0x40 (its warning nested) */
static int stt_cleared(SttState *s, unsigned int flags, unsigned int *out)
{
  const InvDriverCall *c;
  STT_STEP(c, 0x414596);
  STT_NEED(c->b == flags && c->value == (flags & ~0x40u));
  *out = c->value;
  return 1;
}

/* make_logical_not twice */
static int stt_tested(SttState *s, unsigned int node, unsigned int *out)
{
  const InvDriverCall *c;
  STT_TAKE(c, INV_DRIVER_LOGICAL_NOT);
  STT_NEED(c->a == node);
  node = c->value;
  STT_TAKE(c, INV_DRIVER_LOGICAL_NOT);
  STT_NEED(c->a == node);
  *out = c->value;
  return 1;
}

static int stt_target(SttState *s, unsigned int block, unsigned int target)
{
  const InvDriverCall *c;
  STT_TAKE(c, INV_DRIVER_JUMP_TARGET);
  STT_NEED(c->a == block && c->b == target);
  return 1;
}

/* the jump lists saved or restored: the break list, and the continue list when both */
static int stt_lists(SttState *s, unsigned int address, int both)
{
  const InvDriverCall *c;
  STT_STEP(c, address);
  STT_NEED(c->b == (unsigned int)&break_jumps_stt);
  if ( both )
  {
    STT_STEP(c, address);
    STT_NEED(c->b == (unsigned int)&continue_jumps_stt);
  }
  return 1;
}

/* patch_jumps(list, block): the list's jumps to the block begun */
static int stt_patch(SttState *s, unsigned int block, unsigned int *default_seen)
{
  const InvDriverCall *c;
  STT_STEP(c, 0x4146d9);
  STT_NEED(c->c == block);
  if ( default_seen )
    *default_seen = c->e;
  return 1;
}

/* an expression's effects (parse_expression, check_const_assignments, effects_of): the
   effects and no effect reported */
static int stt_effects(SttState *s, unsigned int argument, int checked, unsigned int *effects, unsigned int *reported)
{
  const InvDriverCall *c;
  unsigned int tree;
  STT_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
  STT_NEED(c->a == argument);
  tree = c->value;
  if ( checked )
  {
    STT_TAKE(c, INV_DRIVER_CHECK_CONST);
    STT_NEED(c->a == tree);
    tree = c->value;
  }
  STT_TAKE(c, INV_DRIVER_EFFECTS_OF);
  STT_NEED(c->a == tree);
  *effects = c->value, *reported = c->e;
  return 1;
}

/* the effects added, or the no-effect warning when none was reported */
static int stt_added(SttState *s, unsigned int effects, unsigned int reported)
{
  const InvDriverCall *c;
  if ( effects )
  {
    STT_TAKE(c, INV_DRIVER_ADD_STMT);
    STT_NEED(c->a == effects);
    s->cur = c->out, s->cur_known = 1;   /* (the block after: a conditional's effects split blocks) */
  }
  else if ( !reported )
  {
    STT_TAKE(c, INV_DRIVER_PRAGMA_WARNING);
    STT_NEED(c->a == (unsigned int)&no_effect_warning_stt);
  }
  return 1;
}

/* a constant false condition's warning (warning_enabled, ccm_pragma_warning) */
static int stt_no_effect(SttState *s)
{
  const InvDriverCall *c;
  STT_TAKE(c, INV_DRIVER_WARNING_ENABLED);
  STT_NEED(c->a == (unsigned int)(int)warnings_stt && c->b == (unsigned int)&no_effect_warning_stt);
  if ( c->value )
  {
    STT_TAKE(c, INV_DRIVER_PRAGMA_WARNING);
    STT_NEED(c->a == (unsigned int)&no_effect_warning_stt);
  }
  return 1;
}

static int stt_statement(SttState *s, unsigned int flags, int pending, unsigned int *value);

/* LABEL_470: an expression statement */
static int stt_expression(SttState *s, unsigned int flags, int named, unsigned int result, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int cleared, effects, reported;
  int status;
  STT_TAKE(c, INV_DRIVER_UNGET_TOKEN);
  STT_RUN(stt_cleared(s, flags, &cleared));
  STT_RUN(stt_effects(s, (unsigned int)named, 1, &effects, &reported));
  STT_RUN(stt_label(s, 35, 0));
  STT_RUN(stt_added(s, effects, reported));
  STT_RUN(stt_expect(s, 32));
  *value = result;
  return 1;
}

/* LABEL_454: an identifier read (identifier_text) */
static int stt_identifier(SttState *s, unsigned int flags, int loop, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int record, block, symbol, cleared = flags & ~0x40u;
  int status;
  STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  if ( c->value != 43 )
  {
    unsigned int result = 0;
    if ( c->value == 13 )
    {
      STT_STEP(c, 0x454833);   /* (name_in_list) */
      STT_NEED(c->b == (unsigned int)&identifier_text_stt);
      result = c->value ? 64 : 0;
    }
    return stt_expression(s, flags, 1, result, value);
  }
  STT_STEP(c, 0x41481f);   /* (find_label_record: its kind byte in e) */
  STT_NEED(c->b == (unsigned int)&identifier_text_stt);
  record = c->value;
  if ( (c->e & 0xFF) == 1 )
    return -1;   /* (the label already used: the message) */
  STT_RUN(stt_bb_beg(s, &block));
  STT_TAKE(c, INV_DRIVER_CREATE_SYMBOL);
  STT_NEED(c->b == (unsigned int)&identifier_text_stt && c->c == 20 && c->d == 0);
  symbol = c->value;
  STT_RUN(stt_label_action(s, symbol));
  STT_STEP(c, 0x4148eb);   /* (define_label_here) */
  STT_NEED(c->b == record && c->c == cleared);
  STT_RUN(stt_bb_beg(s, 0));
  return stt_statement(s, cleared | (loop ? 0x100 : 0), 0, value);
}

static int stt_statement(SttState *s, unsigned int parse_flags, int pending, unsigned int *value)
{
  const InvDriverCall *c;
  unsigned int flags = parse_flags & ~0x100u, loop = parse_flags & 0x100, token, result = 0, body, cond, cc, truth, block, branch, join, symbol, cleared;
  int status, polled;
  if ( parse_flags & 0x200 )
    return -1;   /* (the no-code mode) */
  if ( ++s->depth > 256 )
    return -1;
  polled = (c = stt_step_of(s, 0x48e538)) != 0;   /* (poll_break) */
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  if ( polled ? s->calls[s->k].e != 0 : s->calls[s->k].e - 1 >= 4 )   /* (the counter raised: 5 polls and starts again) */
    return 0;
  if ( pending )
  {
    status = stt_identifier(s, flags, loop != 0, value);
    --s->depth;
    return status;
  }
  STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
  token = c->value;
  switch ( token )
  {
    case 32:   /* ';' */
      STT_RUN(stt_label(s, 33, 0));
      result = flags & 0x40;
      break;
    case 39:   /* '{' */
      STT_TAKE(c, INV_DRIVER_UNGET_TOKEN);
      STT_STEP(c, 0x40ab60);   /* (enter_block_scope: the depth before in e) */
      STT_NEED(c->b == 1);
      if ( c->e + 1 == 64 )
        return -1;   /* (blknest) */
      STT_TAKE(c, INV_DRIVER_COMPOUND_STATEMENT);
      STT_NEED(c->a == flags);
      result = c->value, s->cur_known = 0;
      STT_STEP(c, 0x40ac04);   /* (leave_block_scope) */
      STT_NEED(c->b == 1);
      break;
    case 67:   /* break */
    case 71:   /* continue */
      if ( token == 71 )
        STT_RUN(stt_cleared(s, flags, &cleared));
      else
        cleared = flags;
      result = 64 | (token == 67 && !(flags & 0x40) ? 2 : 0);
      if ( !(cleared & (token == 67 ? 2 : 8)) )
        return -1;   /* (outside all switches or loops: the message) */
      STT_STEP(c, 0x41497b);   /* (scope_bytes_above) */
      if ( c->value )
        return -1;   /* (scope bytes released: release_scope_bytes, the dialect's) */
      STT_RUN(stt_label(s, token == 67 ? 70 : 68, 0));
      STT_RUN(stt_new_label(s, 80, &symbol));
      STT_TAKE(c, INV_DRIVER_PREPARE_RECORD);
      STT_NEED(c->a == (unsigned int)(token == 67 ? &break_jumps_stt : &continue_jumps_stt) && c->b == symbol);
      STT_CUR(c->c);
      s->cur_known = 0;
      STT_RUN(stt_expect(s, 32));
      break;
    case 68:   /* case */
      for ( ;; )
      {
        unsigned int node, state, converted, number;
        flags &= ~0x40u;
        STT_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
        STT_NEED(c->a == 0);
        node = c->value;
        STT_TAKE(c, INV_DRIVER_DECAY);
        STT_NEED(c->a == node);
        node = c->value;
        if ( !(flags & 4) )
          return -1;   /* (outside all switches) */
        STT_RUN(stt_expect(s, 43));
        if ( (c->c >> 16 & 0xFF) != 8 )
          return -1;   /* (not a constant) */
        STT_TAKE(c, INV_DRIVER_IS_INTEGER);
        STT_NEED(c->a == node);
        if ( !c->value )
          return -1;
        state = c->e;   /* (the switch table: its widths, unsigned, a full chunk) */
        STT_TAKE(c, INV_DRIVER_CONVERT);
        STT_NEED(c->a == node && c->b == (unsigned int)&switch_case_type_stt);
        converted = c->value, number = c->out;
        if ( (signed char)(state >> 8) > (signed char)state )
        {
          STT_TAKE(c, state & 0x10000 ? INV_DRIVER_FITS_UNSIGNED : INV_DRIVER_FITS_SIGNED);
          STT_NEED(c->a == number && c->b == (unsigned int)(int)(signed char)state);
          if ( !c->value )
          {
            STT_TAKE(c, INV_DRIVER_CONVERT);   /* (the selector converted) */
            STT_NEED(c->b == (unsigned int)&switch_case_type_stt);
            STT_TAKE(c, INV_DRIVER_WARNING_ENABLED);
            STT_NEED(c->a == (unsigned int)(int)warnings_stt && c->b == (unsigned int)unreachable_case_warning_stt);
            if ( c->value )   /* (the unreachable case warning with the case value twice) */
            {
              STT_TAKE(c, INV_DRIVER_WARNING_VALUES);
              STT_NEED(c->a == (unsigned int)unreachable_case_warning_stt && c->b == number && c->c == number);
            }
          }
        }
        STT_TAKE(c, INV_DRIVER_COPY8);
        STT_NEED(c->b == (unsigned int)&switch_case_type_stt);
        block = c->a;
        STT_TAKE(c, INV_DRIVER_CONVERT);
        STT_NEED(c->a == converted && c->b == block);
        number = c->out;
        STT_RUN(stt_bb_beg(s, 0));
        if ( state & 0x1000000 )
        {
          STT_STEP(c, 0x4298f3);   /* (allocate_block128) */
        }
        STT_RUN(stt_label(s, 56, 0));
        STT_STEP(c, 0x454f77);   /* (make_symbol_101) */
        STT_NEED(c->b == number);
        STT_STEP(c, 0x407b19);   /* (add_predecessors) */
        STT_CUR(c->b);
        STT_NEED(c->c == 1);
        if ( loop )
          flags |= 0x100;
        STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( c->value != 68 )
          break;
      }
      STT_TAKE(c, INV_DRIVER_UNGET_TOKEN);
      STT_RUN(stt_statement(s, flags, 0, &result));
      break;
    case 72:   /* default */
      flags &= ~0x40u;
      STT_RUN(stt_expect(s, 43));
      if ( !(flags & 4) )
        return -1;
      STT_TAKE(c, INV_DRIVER_BB_BEG);   /* (bb_beg; the switch's jump to it) */
      STT_CUR(c->a);
      s->cur = c->value;
      STT_TAKE(c, INV_DRIVER_JUMP_TARGET);
      STT_NEED(c->b == s->cur);
      STT_RUN(stt_label(s, 44, 0));
      STT_RUN(stt_statement(s, flags, 0, &result));
      break;
    case 73:   /* do */
    {
      unsigned int reserved;
      flags &= ~0x40u;
      STT_RUN(stt_lists(s, 0x414690, 1));
      STT_RUN(stt_bb_beg(s, &branch));
      STT_RUN(stt_label(s, 39, 0));
      STT_STEP(c, 0x408411);   /* (a label action reserved) */
      STT_CUR(c->b);
      STT_NEED(c->c == 0);
      reserved = c->value;
      (void)reserved;
      STT_RUN(stt_statement(s, (flags & 0x204) | 0xA, 0, &body));
      STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value != 97 )
        return -1;   /* (missing while: the message) */
      STT_TAKE(c, INV_DRIVER_PARSE_CONDITION);
      STT_NEED(c->a == 0);
      cond = c->value;
      STT_RUN(stt_expect(s, 32));
      STT_TAKE(c, INV_DRIVER_CONSTANT_CONDITION);
      STT_NEED(c->a == cond);
      cc = c->value != 0, truth = (c->out & 0xFF) != 0;
      result = cc && truth && !(body & 2) ? 64 : 0;
      STT_RUN(stt_bb_beg(s, &block));
      STT_RUN(stt_patch(s, block, 0));
      STT_RUN(stt_label(s, 67, 0));
      STT_RUN(stt_new_label(s, 80, &symbol));
      STT_RUN(stt_tested(s, cond, &join));
      STT_TAKE(c, INV_DRIVER_BB_EBCC);
      STT_NEED(c->a == join);
      STT_RUN(stt_target(s, c->value, branch));
      STT_RUN(stt_bb_beg(s, &block));
      STT_RUN(stt_patch(s, block, 0));
      STT_RUN(stt_lists(s, 0x4146be, 1));
      break;
    }
    case 79:   /* for */
    {
      unsigned int increment = 0, reported, effects, test_label, continue_label, break_label, inner;
      STT_RUN(stt_lists(s, 0x414690, 1));
      STT_RUN(stt_expect(s, 13));
      STT_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value == 32 )
        STT_RUN(stt_label(s, 40, 0));
      else
      {
        STT_RUN(stt_cleared(s, flags, &flags));
        STT_RUN(stt_label(s, 40, 0));
        STT_RUN(stt_effects(s, 0, 1, &effects, &reported));
        STT_RUN(stt_added(s, effects, reported));
      }
      STT_RUN(stt_expect(s, 32));
      flags &= ~0x40u;
      STT_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value == 32 )
      {
        STT_TAKE(c, INV_DRIVER_INT_CONSTANT);
        STT_NEED(c->a == 1);
        cond = c->value;
      }
      else
      {
        STT_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
        STT_NEED(c->a == 0);
        cond = c->value;
        STT_TAKE(c, INV_DRIVER_CHECK_CONST);
        STT_NEED(c->a == cond);
        cond = c->value;
      }
      STT_TAKE(c, INV_DRIVER_CONSTANT_CONDITION);
      STT_NEED(c->a == cond);
      cc = c->value != 0, truth = (c->out & 0xFF) != 0;
      STT_RUN(stt_new_label(s, 41, &test_label));
      STT_RUN(stt_expect(s, 32));
      STT_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value != 14 )
      {
        STT_RUN(stt_effects(s, 0, 0, &increment, &reported));
        if ( !increment && !reported )
        {
          STT_TAKE(c, INV_DRIVER_PRAGMA_WARNING);
          STT_NEED(c->a == (unsigned int)&no_effect_warning_stt);
        }
      }
      STT_RUN(stt_new_label(s, 69, &continue_label));
      STT_RUN(stt_new_label(s, 80, &break_label));
      STT_RUN(stt_expect(s, 14));
      branch = 0;
      if ( cc && truth )
      {
        STT_RUN(stt_label_action(s, test_label));
        STT_RUN(stt_label_action(s, break_label));
      }
      else
      {
        if ( cc )
        {
          STT_TAKE(c, INV_DRIVER_RECORD_EXISTING);
          STT_CUR(c->a);
        }
        else
        {
          STT_TAKE(c, INV_DRIVER_COPY_TREE);
          STT_NEED(c->a == cond);
          STT_RUN(stt_tested(s, c->value, &inner));
          STT_STEP(c, 0x408cb8);   /* (ccm1q_set_node_record) */
          STT_CUR(c->b);
          STT_NEED(c->c == inner);
        }
        branch = s->cur;
      }
      STT_RUN(stt_bb_beg(s, &join));
      STT_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value == 32 )
      {
        STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        if ( cc )
        {
          if ( truth )
            result = 64;
          else
            STT_RUN(stt_no_effect(s));
        }
        STT_RUN(stt_label(s, 33, 0));
      }
      else
      {
        STT_RUN(stt_statement(s, (cc && !truth ? 64 : 0) | (flags & 0x204) | 0x10A, 0, &body));
        if ( cc && truth && !(body & 2) )
          result = 64;
      }
      STT_RUN(stt_bb_beg(s, &block));
      STT_RUN(stt_patch(s, block, 0));
      STT_RUN(stt_label_action(s, continue_label));
      STT_RUN(stt_label(s, 71, 0));
      STT_RUN(stt_label(s, 80, 0));
      if ( increment )
      {
        STT_TAKE(c, INV_DRIVER_ADD_STMT);
        STT_NEED(c->a == increment);
        s->cur = c->out, s->cur_known = 1;
      }
      STT_STEP(c, 0x41ba4c);   /* (push_diagnostic_position) */
      STT_TAKE(c, INV_DRIVER_CHECK_CONST);
      STT_NEED(c->a == increment);
      STT_STEP(c, 0x41baf2);   /* (pop_diagnostic_position) */
      if ( !cc || !truth )
      {
        STT_RUN(stt_bb_beg(s, &block));
        STT_RUN(stt_target(s, branch, block));
        STT_RUN(stt_label_action(s, test_label));
        STT_RUN(stt_label_action(s, break_label));
      }
      if ( cc )
      {
        if ( truth )
        {
          STT_TAKE(c, INV_DRIVER_RECORD_EXISTING);
          STT_CUR(c->a);
          STT_RUN(stt_target(s, s->cur, join));
        }
      }
      else
      {
        STT_RUN(stt_tested(s, cond, &inner));
        STT_TAKE(c, INV_DRIVER_BB_EBCC);
        STT_NEED(c->a == inner);
        STT_RUN(stt_target(s, c->value, join));
      }
      STT_RUN(stt_bb_beg(s, &block));
      STT_RUN(stt_patch(s, block, 0));
      STT_RUN(stt_lists(s, 0x4146be, 1));
      break;
    }
    case 80:   /* goto */
      STT_RUN(stt_cleared(s, flags, &cleared));
      result = 64;
      STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value != 57 )
        return -1;   /* (goto needs a label identifier: the message) */
      STT_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
      STT_RUN(stt_expect(s, 32));
      STT_RUN(stt_label(s, 65, 0));
      STT_RUN(stt_new_label(s, 80, &symbol));
      STT_TAKE(c, INV_DRIVER_CLOSE_LABELLED);
      STT_CUR(c->a);
      STT_NEED(c->b == symbol);
      STT_STEP(c, 0x41481f);   /* (find_label_record: its kind byte in e, its block in out) */
      STT_NEED(c->b == (unsigned int)&identifier_text_stt);
      if ( (c->e & 0xFF) == 1 )
        STT_RUN(stt_target(s, s->cur, c->out));
      else
        STT_STEP(c, 0x429a46);   /* (a pending goto: alloc_pool_2b30_12) */
      STT_RUN(stt_bb_beg(s, 0));
      break;
    case 81:   /* if */
      STT_RUN(stt_cleared(s, flags, &cleared));
      STT_RUN(stt_label(s, 36, 0));
      STT_TAKE(c, INV_DRIVER_PARSE_CONDITION);
      STT_NEED(c->a == 0);
      cond = c->value;
      STT_TAKE(c, INV_DRIVER_CONSTANT_CONDITION);
      STT_NEED(c->a == cond);
      cc = c->value != 0, truth = (c->out & 0xFF) != 0;
      if ( cc )
      {
        branch = 0;
        if ( !truth )
        {
          STT_TAKE(c, INV_DRIVER_RECORD_EXISTING);
          STT_CUR(c->a);
          branch = s->cur;
        }
      }
      else
      {
        STT_TAKE(c, INV_DRIVER_LOGICAL_NOT);
        STT_NEED(c->a == cond);
        join = c->value;
        STT_TAKE(c, INV_DRIVER_BB_EBCC);
        STT_NEED(c->a == join);
        branch = c->value;
      }
      STT_RUN(stt_bb_beg(s, 0));
      STT_RUN(stt_statement(s, (cc && !truth ? 64 : 0) | cleared | 0x100, 0, &body));
      if ( body & 0x80 )
        return -1;   /* (a declaration after if: the message) */
      result = body;
      STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value == 75 )
      {
        if ( result & 0x40 )
          join = 0;
        else
        {
          STT_TAKE(c, INV_DRIVER_RECORD_EXISTING);
          STT_CUR(c->a);
          join = s->cur;
        }
        STT_RUN(stt_bb_beg(s, &block));
        STT_RUN(stt_target(s, branch, block));
        branch = join;
        STT_RUN(stt_label(s, 37, 0));
        STT_RUN(stt_statement(s, (cc && truth ? 64 : 0) | cleared | 0x100, 0, &body));
        if ( body & 0x80 )
          return -1;
        result = (result & body & 0x40) | ((result | body) & ~0x40u);
      }
      else
      {
        STT_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        if ( !cc || !truth )
          result &= ~0x40u;
      }
      if ( branch )
      {
        STT_RUN(stt_bb_beg(s, &block));
        STT_RUN(stt_target(s, branch, block));
      }
      break;
    case 85:   /* return */
      STT_RUN(stt_cleared(s, flags, &cleared));
      result = 64;
      STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
      if ( c->value == 32 )
      {
        STT_STEP(c, 0x41497b);   /* (scope_bytes_above -1) */
        STT_NEED(c->b == 0xFFFFFFFFu);
        if ( c->value )
          return -1;
        if ( returns_void_stt || returns_plain_int_stt )
        {
          if ( returns_plain_int_stt )
          {
            STT_TAKE(c, INV_DRIVER_WARNING_ENABLED);
            STT_NEED(c->a == (unsigned int)(int)warnings_stt && c->b == (unsigned int)&implicit_int_return_stt);
            if ( c->value )   /* (the implicit int return warning with the function's name) */
            {
              STT_TAKE(c, INV_DRIVER_WARNING1);
              STT_NEED(c->a == (unsigned int)&implicit_int_return_stt && c->b == (unsigned int)current_function_symbol_stt + 48);
            }
          }
        }
        else
        {
          STT_TAKE(c, INV_DRIVER_MESSAGE12);
          STT_NEED(c->a == (unsigned int)return_without_expression_stt);
        }
        STT_RUN(stt_label(s, 34, 0));
        if ( !returns_void_stt && return_in_memory_stt )   /* (return_memory_without_value of the current block) */
        {
          STT_STEP(c, 0x409352);
          STT_NEED(c->value == c->b);
        }
        else
        {
          STT_STEP(c, 0x409125);   /* (bb_eret) */
          STT_NEED(c->b == 0);
        }
      }
      else
      {
        STT_TAKE(c, INV_DRIVER_UNGET_TOKEN);
        STT_TAKE(c, INV_DRIVER_PARSE_EXPRESSION);
        STT_NEED(c->a == 0);
        cond = c->value;
        STT_TAKE(c, INV_DRIVER_CHECK_CONST);
        STT_NEED(c->a == cond);
        cond = c->value;
        STT_RUN(stt_expect(s, 32));
        if ( returns_void_stt )
          return -1;   /* (a value from a void function: the message) */
        STT_RUN(stt_label(s, 34, 0));
        STT_TAKE(c, INV_DRIVER_KIND8);
        STT_NEED(c->a == (unsigned int)&return_type_stt);
        if ( c->value )
          return -1;   /* (a kind-8 return type: the dialect's) */
        STT_TAKE(c, INV_DRIVER_ASSIGNMENT_CONVERSION);
        STT_NEED(c->a == (unsigned int)&return_type_stt && c->b == cond && c->c == 0);
        cond = c->value;
        if ( cond )
        {
          if ( return_in_memory_stt )
          {
            STT_TAKE(c, INV_DRIVER_MAKE_ADDRESS);
            STT_NEED(c->a == cond);
            cond = c->value;
          }
        }
        else
        {
          STT_TAKE(c, INV_DRIVER_INT_CONSTANT);
          STT_NEED(c->a == 0);
          cond = c->value;
        }
        STT_STEP(c, 0x409125);
        STT_NEED(c->b == cond);
      }
      STT_RUN(stt_bb_beg(s, 0));
      break;
    case 91:   /* switch */
    {
      unsigned int target, kind, table, selector, seen, state, width, entries;
      STT_RUN(stt_cleared(s, flags, &cleared));
      STT_RUN(stt_label(s, 42, 0));
      STT_TAKE(c, INV_DRIVER_PARSE_CONDITION);
      STT_NEED(c->a == 0);
      cond = c->value;
      STT_TAKE(c, INV_DRIVER_COPY8);
      STT_NEED(c->b == cond);
      target = c->a, kind = c->c & 0xFF;
      STT_TAKE(c, INV_DRIVER_IS_INTEGER);
      STT_NEED(c->a == target);
      if ( !c->value )
        return -1;   /* (not an integer: the message) */
      if ( (kind & 0xF) == 0xB )
      {
        STT_TAKE(c, INV_DRIVER_BIT_FIELD_KIND);
        STT_NEED(c->a == target);
        STT_TAKE(c, INV_DRIVER_CONVERT);
        STT_NEED(c->a == cond && c->b == target);
        cond = c->value;
      }
      STT_RUN(stt_lists(s, 0x414690, 0));
      STT_STEP(c, 0x4298cb);   /* (alloc_pool_2b30_88: the table in out) */
      table = c->out;
      STT_RUN(stt_new_label(s, 43, &symbol));
      STT_STEP(c, 0x478451);   /* (reset_current_mode) */
      STT_STEP(c, 0x47847b);   /* (take_pending_mode_flag) */
      STT_STEP(c, 0x409379);   /* (bb_esw) */
      STT_NEED(c->b == table && c->c == cond);
      STT_TAKE(c, INV_DRIVER_BB_BEG);   /* (bb_beg: the switch's block the old one) */
      STT_CUR(c->a);
      selector = c->a, s->cur = c->value;
      STT_TAKE(c, INV_DRIVER_ARITH_CODE);
      STT_NEED(c->a == target && c->b == target);
      STT_TAKE(c, INV_DRIVER_TYPE_SIZE);
      STT_NEED(c->a == target);
      STT_TAKE(c, INV_DRIVER_TYPE_SIZE);
      STT_NEED(c->a == (unsigned int)&switch_case_type_stt);
      STT_RUN(stt_statement(s, (cleared & 0x208) | 0x146, 0, &body));
      STT_RUN(stt_bb_beg(s, &block));
      STT_RUN(stt_patch(s, block, &seen));
      if ( !seen )
      {
        STT_RUN(stt_target(s, selector, block));
        body |= 2;
      }
      STT_TAKE(c, INV_DRIVER_COPY8);
      target = c->a;
      STT_TAKE(c, INV_DRIVER_TYPE_SIZE);
      STT_NEED(c->a == target);
      width = 8 * c->value, state = c->e, entries = state >> 16;
      if ( (unsigned int)(int)(signed char)state == width && (int)(signed char)(state >> 8) > (int)width )
      {
        unsigned int k;
        for ( k = 0; k < entries + 3; ++k )   /* (the entries, then the bits, the minimum, the maximum) */
        {
          STT_TAKE(c, INV_DRIVER_FOLD_WIDTH);
          STT_NEED(c->b == width && c->c == 0);
        }
      }
      STT_RUN(stt_lists(s, 0x4146be, 0));
      result = (body & 0x40) && !(body & 2) ? 64 : 0;
      STT_RUN(stt_label(s, 45, 0));
      break;
    }
    case 97:   /* while */
    {
      unsigned int test_label;
      flags &= ~0x40u;
      STT_RUN(stt_lists(s, 0x414690, 1));
      STT_RUN(stt_new_label(s, 38, &test_label));
      STT_TAKE(c, INV_DRIVER_PARSE_CONDITION);
      STT_NEED(c->a == 0);
      cond = c->value;
      STT_TAKE(c, INV_DRIVER_CONSTANT_CONDITION);
      STT_NEED(c->a == cond);
      cc = c->value != 0, truth = (c->out & 0xFF) != 0;
      STT_TAKE(c, INV_DRIVER_PEEK_TOKEN);
      if ( c->value == 32 )
      {
        STT_TAKE(c, INV_DRIVER_NEXT_TOKEN);
        STT_RUN(stt_label(s, 33, 0));
        STT_RUN(stt_bb_beg(s, 0));
        STT_RUN(stt_label_action(s, test_label));
        if ( cc )
        {
          if ( truth )
          {
            result = 64;
            STT_TAKE(c, INV_DRIVER_RECORD_EXISTING);
            STT_CUR(c->a);
            STT_RUN(stt_target(s, s->cur, s->cur));
          }
          else
            STT_RUN(stt_no_effect(s));
        }
        else
        {
          block = s->cur;
          STT_RUN(stt_tested(s, cond, &join));
          STT_TAKE(c, INV_DRIVER_BB_EBCC);
          STT_NEED(c->a == join);
          STT_RUN(stt_target(s, c->value, block));
        }
        STT_RUN(stt_bb_beg(s, 0));
        STT_RUN(stt_label_action(s, 0));
      }
      else
      {
        if ( cc )
        {
          STT_RUN(stt_bb_beg(s, 0));
          STT_RUN(stt_label_action(s, test_label));
          STT_RUN(stt_label_action(s, 0));
          if ( !truth )
          {
            STT_TAKE(c, INV_DRIVER_PREPARE_RECORD);
            STT_NEED(c->a == (unsigned int)&break_jumps_stt && c->b == 0);
            STT_CUR(c->c);
            s->cur_known = 0;
          }
        }
        else
        {
          STT_TAKE(c, INV_DRIVER_COPY_TREE);
          STT_NEED(c->a == cond);
          STT_RUN(stt_tested(s, c->value, &join));
          STT_STEP(c, 0x4147b4);   /* (ccm1q_prepare_node_record) */
          STT_NEED(c->b == (unsigned int)&continue_jumps_stt && c->c == join);
          s->cur_known = 0;
        }
        STT_RUN(stt_bb_beg(s, &branch));
        STT_RUN(stt_statement(s, (cc && !truth ? 64 : 0) | (flags & 0x204) | 0x10A, 0, &body));
        if ( cc )
        {
          if ( truth && !(body & 2) )
            result = 64;
          STT_TAKE(c, INV_DRIVER_PREPARE_RECORD);
          STT_NEED(c->a == (unsigned int)&continue_jumps_stt && c->b == 0);
          STT_CUR(c->c);
          s->cur_known = 0;
        }
        else
        {
          STT_RUN(stt_bb_beg(s, &block));
          STT_RUN(stt_patch(s, block, 0));
          STT_RUN(stt_label_action(s, test_label));
          STT_RUN(stt_label_action(s, 0));
          STT_RUN(stt_tested(s, cond, &join));
          STT_TAKE(c, INV_DRIVER_BB_EBCC);
          STT_NEED(c->a == join);
          STT_RUN(stt_target(s, c->value, branch));
        }
        STT_RUN(stt_bb_beg(s, &block));
        STT_RUN(stt_patch(s, block, 0));
      }
      STT_RUN(stt_label(s, 66, 0));
      STT_RUN(stt_new_label(s, 80, &symbol));
      STT_RUN(stt_lists(s, 0x4146be, 1));
      break;
    }
    case 98:   /* asm */
      flags &= ~0x40u;
      STT_RUN(stt_bb_beg(s, 0));
      STT_RUN(stt_label(s, 46, 0));
      STT_TAKE(c, INV_DRIVER_PARSE_ASM);
      STT_NEED(c->a == 1 && c->b == 0);
      STT_RUN(stt_expect(s, 32));
      STT_RUN(stt_bb_beg(s, 0));
      break;
    case 57:   /* an identifier */
      STT_TAKE(c, INV_DRIVER_COPY_TOKEN_NAME);
      STT_RUN(stt_identifier(s, flags, loop != 0, &result));
      break;
    case 40:
      return -1;   /* (statement expected: the message) */
    default:
      STT_RUN(stt_expression(s, flags, 0, 0, &result));
      break;
  }
  --s->depth;
  *value = result;
  return 1;
}

int inv_statement_member(int parse_flags, int pending, unsigned int value, const InvDriverCall *calls, int count)
{
  SttState state = {calls, count, 0, 0, 0, 0};
  unsigned int got;
  int status;
  if ( dialect_stt || listing_open_stt )
    return -1;   /* (the dialect, the listing notes) */
  if ( (status = stt_statement(&state, (unsigned int)parse_flags, pending, &got)) != 1 )
    return status;
  return got == value && state.k == state.count;
}

/* (bsearch's order of the statements' labels) */
typedef struct { const char *label; int statement; } SttLoopLabel;
static int by_loop_label(const void *a, const void *b)
{
  return strcmp(((const SttLoopLabel *)a)->label, ((const SttLoopLabel *)b)->label);
}

/* The generating direction (the decompiler, Phase 12 task 12): statement's loops at the lines.  A while with a
   condition (statement: ccm1q_prepare_node_record 004147b4 closes the block before with a jump on continue_jumps,
   exit 7 carrying a copy of the condition, 2 when it tests or contains a call; bb_beg begins the body; after it
   continue_block, patch_jumps to it, the test label and bb_ebcc of the condition back to the body's first block) and
   a for (ccm1q_set_node_record 00408cb8 the same exit on the block before, set_jump_target to the test block; the
   body; continue_block with the increment; the test block's bb_ebcc back to join_block, the body's first) print one
   shape: statement s ending in BRA T, the body from statement s + 1 (B) on, the test T's statement t after it ending in
   a conditional branch back to B.  genblk prints exit 7 as exit 2's BRA (the original compiler trace statement's
   loop entry); a goto loop's entry (exit 2) differs where the passes read the exit: opt_tail 0047d3a0 merges a tail
   only into a predecessor ending in exit 1, 2, 4 or 6, so the entry's tail the body repeats before T stays two copies
   (example_symbol' struct copies, the trace: find_extent 0047ddb4 not called for the while's entry, called and
   merging for the goto's).  A loop is taken when its B and T labels are no other line's operand (the body's first
   statement only the back branch's target, T only the entry's) and it nests in the loops around it.  loop_test[s] = t
   for an entry, -1 else (a || / && test from it to inv_statement_while_test_last's end); the loops' count, -1 without
   memory.  O(lines x line + statements log statements + the tests' chains) time, O(statements) memory */
static void stt_referrers(const InvOwnerInput *in, const SttLoopLabel *sorted, int m, int *lo, int *lo2, int *hi, int *refs);
/* a while's test from statement t: its last statement, t itself when t branches back to body, else the end of a || / &&
   chain from t (bb_ebcc 00408da0 of the condition: tests each falling into the next, inv_bb_ebcc_chain reducing them to
   one piece branching back to body, the last falling into the loop's exit: `while (a && b)` the first test's branch to
   the exit; traced: the original compiler trace analysis/phase12/traces/while-chain-v1.txt; the recorded example,
   the recorded example; switch statement_while_chain); -1 none.  O(the chain's tests) */
int inv_statement_while_test_last(const InvOwnerInput *in, int body, int t)
{
  int k, cc, last;
  char token[64];
  for ( k = t; k < in->statements; ++k )
  {
    /* (the run of tests from t: each ending in its own conditional branch, falling into the next) */
    for ( last = in->first[k + 1] - 1; last >= in->first[k] && in->line[last][0] == '.'; --last )
      ;
    if ( last < in->first[k] || !inv_lines_branch(in->line[last], &cc, token) || cc == 11
         || (in->successors[2 * k] != k + 1 && !(k + 1 == in->statements && in->successors[2 * k] < 0)) )
      break;
  }
  if ( k == t )
    return -1;
  if ( inv_rules_off("statement_while_chain") )
    return in->successors[2 * t + 1] == body ? t : -1;
  return inv_bb_ebcc_chain_end(in->successors, t, k - 1, body);
}
/* a do's test ending at s, its branch back to h: the first test of a || / && chain (bb_ebcc 00408da0 of the condition:
   tests each falling into the next, inv_bb_ebcc_chain reducing them to one piece branching back to h, `do ... while (a &&
   b)` the first's branch past s; the head itself the first in a busy wait, `while (a && b && c);`), s itself when none;
   test_only[k]: k's lines a condition alone.  Traced:
   the original compiler trace analysis/phase12/traces/do-chain-v1.txt (`BEQ _10` past the loop, `BNE _3` back);
   the recorded example's retry loop; switch statement_do_chain.  O(the chain's tests) */
int inv_statement_do_test_first(const InvOwnerInput *in, int h, int s, const char *test_only)
{
  int k = s, to = -1, j;
  if ( inv_rules_off("statement_do_chain") || !test_only )
    return s;
  while ( k - 1 >= h && test_only[k - 1] && in->successors[2 * (k - 1)] == k && !(in->source_line && in->source_line[k] >= 0) )
    --k;   /* (the run of tests before s, each falling into the next, the later ones no source line of their own: one
              condition's (a test with its line a statement of its own, `if (F) break;` before `while (Timeout--)`:
              the recorded example)) */
  j = k < s ? inv_bb_ebcc_chain(in->successors, k, s, &to) : s;
  if ( j == k && k - 1 > h && in->successors[2 * (k - 1)] == k
       && (in->successors[2 * (k - 1) + 1] == h || in->successors[2 * (k - 1) + 1] == in->successors[2 * s]) )
    return s;   /* (a test before the run to the chain's targets with lines besides its condition (a register loaded for
                   the chain: the recorded example's `kbd_index`): where the condition starts unknown, none) */
  return j >= k && j < s && to == h ? j : s;
}

/* (the loops above.  O(lines x line + statements log statements + the tests' chains) time, O(statements) memory) */
int inv_statement_while_generate(const InvOwnerInput *in, const char (*labels)[64], int *loop_test)
{
  SttLoopLabel *sorted = calloc((unsigned int)in->statements + 1, sizeof(SttLoopLabel)), key, *hit;
  int *refs = calloc((unsigned int)in->statements + 1, sizeof(int)), *open = calloc((unsigned int)in->statements + 1, sizeof(int));
  int *lo = calloc((unsigned int)in->statements + 1, sizeof(int)), *lo2 = calloc((unsigned int)in->statements + 1, sizeof(int));
  int *hi = calloc((unsigned int)in->statements + 1, sizeof(int));
  int s, q, n = 0, depth = 0, count = 0, cc;
  char token[64];
  if ( !sorted || !refs || !open || !lo || !lo2 || !hi )
    return free(sorted), free(refs), free(open), free(lo), free(lo2), free(hi), -1;
  for ( s = 0; s < in->statements; ++s )
    if ( labels[s][0] )
      sorted[n].label = labels[s], sorted[n++].statement = s;
  qsort(sorted, (unsigned int)n, sizeof(SttLoopLabel), by_loop_label);
  for ( s = 0; s < in->statements; ++s )
    lo[s] = lo2[s] = 1 << 30, hi[s] = -1;
  stt_referrers(in, sorted, n, lo, lo2, hi, 0);
  for ( q = 0; q < in->lines; ++q )
  {
    /* (a label among a line's operands: a whole word of them) */
    static const char word[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_";
    const char *p = in->line[q][0] == '\t' ? strchr(in->line[q] + 1, '\t') : 0;
    for ( ; p && *(p += strcspn(p, word)); p += strspn(p, word) )
    {
      snprintf(token, sizeof(token), "%.*s", (int)strspn(p, word), p), key.label = token;
      if ( (hit = bsearch(&key, sorted, (unsigned int)n, sizeof(SttLoopLabel), by_loop_label)) )
        ++refs[hit->statement];
    }
  }
  for ( s = 0; s < in->statements; ++s )
  {
    int t = in->successors[2 * s + 1], body = s + 1, last, tk = -1, back = 0;
    loop_test[s] = -1;
    while ( depth > 0 && open[depth - 1] < s )
      --depth;   /* (the loops whose test is before s: closed) */
    /* (the body's first statement named by the test alone, or by its own branch back too: a busy wait first in the body,
       `while (c) { while (!ready); ... }`, the inner loop's head the body's first block (the recorded example); or by a do's
       test inside the body, its lowest referrer, the others the tests: `while (c) { do ... while (d); ... }`, the do's
       head the body's first block (traced: the original compiler trace analysis/phase12/traces/
       while-do-head-v1.txt; the recorded example's wait for RR0's 0x40, its do's body several statements; switch
       statement_while_do_head)) */
    /* (T named by the entry, or by others: T's label printed before the body's close where it is named, a jump to it from
       after the entry a continue, of this loop (a then part ending the body threaded to the test, opt_fold 00441ae0's
       mask 0x200; the recorded example) or of a for (;;) around it whose jumps back are threaded to the test
       (the recorded example); from before the entry an if's branch threaded through the entry's jump (mask 0x100;
       the recorded example's `if (SendUserSize) {...} while (Count--) ...`)) */
    if ( in->successors[2 * s] < 0 && t > body && (tk = inv_statement_while_test_last(in, body, t)) >= t )
      for ( q = t; q <= tk; ++q )
        back += in->successors[2 * q + 1] == body;   /* (the tests branching back: each names the body's label) */
    if ( in->successors[2 * s] >= 0 || t <= body || tk < t
         || (refs[t] != 1 && ((lo[t] < s && inv_rules_off("statement_while_after_if")) || (hi[t] > s && inv_rules_off("statement_while_continue"))))
         || refs[body] != back + ((in->successors[2 * body + 1] == body && body < t && !inv_rules_off("statement_while_shared_head"))
                                  || (lo[body] > body && lo[body] < t && lo2[body] >= t && in->successors[2 * lo[body]] >= 0
                                      && !inv_rules_off("statement_while_do_head"))) )
      continue;
    for ( last = in->first[tk + 1] - 1; last >= in->first[tk] && in->line[last][0] == '.'; --last )
      ;
    if ( last < in->first[tk] || !inv_lines_branch(in->line[last], &cc, token) || cc == 11 || (depth > 0 && tk >= open[depth - 1]) )
      continue;   /* (T's own branch conditional; a loop crossing the one around it is none) */
    loop_test[s] = t, open[depth++] = tk, ++count;
  }
  free(sorted), free(refs), free(open), free(lo), free(lo2), free(hi);
  return count;
}

/* The generating direction (the decompiler, names / structure 2026-11-10): statement's ifs and do loops at the lines.
   statement 00411a57's `if (c) S` (its 'I'): bb_ebcc 0040b42d of make_logical_not(c) ends the block before with the
   conditional branch, bb_beg 0040b50f begins S, after S bb_beg and set_jump_target give the branch the block after it
   (the join); with `else S2`: after S ccm1q_record_existing keeps its block's jump (set to the join after S2), bb_beg,
   the condition's branch set to the else's first block (place_new_label 37).  `do S while (c);` (its 'D'): S from its
   first block, bb_ebcc of c back to it.  Traced on known C (the original compiler trace
   analysis/phase12/traces/if-else-v1.txt): an if's branch forward over its body, a nested if's join the outer's (one
   label, two branches), an else's body after its then's jump, a do's head the label its test branches back to.  At the
   lines:
   - an if: statement s ending in a conditional branch forward to t > s + 1, falling into s + 1; its then part
     s + 1 .. t - 1 closed: no line outside it names a label inside it, no line inside it branches back before it (the
     constructs nest: a loop closing inside is no if's);
   - its else: t - 1 ending in a jump (no fall into t) forward to j > t, j a statement and not the epilogue (a jump to
     the exit is a return's), the else part t .. j - 1 closed, t's label named by s and the else part alone;
   - a do: statement s ending in a conditional branch back to h <= s, falling into s + 1; h .. s closed but for s's own
     branch, h's label named inside h .. s alone or else by one later do's test back to it (an enclosing do of the same
     head: example_symbol's `do { while (!NIBBLE_IN); ... } while (cnt < 9600)`), no while's (loop_test[h - 1] != s).
   if_join[s] = t, else_join[s] = j or -1, do_head[s] = h; -1 none.  The count.  Closure by range queries: each label's
   referring statements' lowest, second lowest and highest, each statement's branch target, in sparse tables (a range's
   min or max in O(1)).  O(lines x line + statements log statements) time, O(statements log statements) memory */
typedef struct { int levels, n, *v; } SttSparse;
/* a sparse table over n values (level k: the min, or max, of 2^k from each index).  O(n log n) */
static int stt_sparse(SttSparse *t, const int *values, int n, int want_max)
{
  int k, i;
  for ( t->levels = 1; (1 << t->levels) <= n; ++t->levels )
    ;
  t->n = n, t->v = calloc((unsigned int)(t->levels * (n + 1)), sizeof(int));
  if ( !t->v )
    return 0;
  memcpy(t->v, values, sizeof(int) * (unsigned int)n);
  for ( k = 1; k < t->levels; ++k )
    for ( i = 0; i + (1 << k) <= n; ++i )
    {
      int a = t->v[(k - 1) * (n + 1) + i], b = t->v[(k - 1) * (n + 1) + i + (1 << (k - 1))];
      t->v[k * (n + 1) + i] = want_max ? (a > b ? a : b) : (a < b ? a : b);
    }
  return 1;
}
/* the min (or max) over a .. b, a <= b.  O(1) */
static int stt_range(const SttSparse *t, int a, int b, int want_max)
{
  int k = 0, x, y;
  while ( (2 << k) <= b - a + 1 )
    ++k;
  x = t->v[k * (t->n + 1) + a], y = t->v[k * (t->n + 1) + b - (1 << k) + 1];
  return want_max ? (x > y ? x : y) : (x < y ? x : y);
}

/* each statement's place: an empty statement (no code: opt_tail 0047d3a0's split tail once taken back into each
   predecessor, the core's tail_unmerge) falling into the next, named or not, has the next's.  O(lines) */
void inv_statement_places(const InvOwnerInput *in, int *place)
{
  int n = in->statements, s, q;
  for ( place[n] = n, s = n - 1; s >= 0; --s )
  {
    for ( q = in->first[s]; q < in->first[s + 1] && in->line[q][0] == '.'; ++q )
      ;
    place[s] = q == in->first[s + 1] && in->successors[2 * s + 1] < 0 && (in->successors[2 * s] == s + 1 || (s + 1 == n && in->successors[2 * s] < 0))
               ? place[s + 1] : s;
  }
}

/* a statement's first line the epilogue's (endfrm 0041f9d5: the saves restored, the frame unlinked, the return): a
   jump there is a return's, no else's join.  O(1) */
static int stt_epilogue(const char *line)
{
  return !strncmp(line, "\tRTS", 4) || !strncmp(line, "\tRTD", 4) || !strncmp(line, "\tUNLK", 5) || !strncmp(line, "\tMOVEM.L\t(A7)+", 15);
}

/* (statement s naming statement k's label: k's referrers above.  O(1)) */
static void stt_referrer(int s, int k, int *lo, int *lo2, int *hi, int *refs)
{
  if ( refs && hi[k] != s )
    ++refs[k];   /* (a statement naming the label: counted once) */
  if ( s < lo[k] )
    lo2[k] = lo[k], lo[k] = s;
  else if ( s < lo2[k] && s != lo[k] )
    lo2[k] = s;
  hi[k] = s > hi[k] ? s : hi[k];
}
/* each labelled statement's referrers: the lowest, the second lowest and the highest statement whose lines name its label
   (`sorted`: the labels by text, bsearch's; lo / lo2 NONE, hi -1 for none), and their number (refs, when given: 0
   first).  A statement's closing branch names the statement its flow goes to (successors[2 s + 1], -1 none): where
   opt_tail's inverse took a tail back the flow, not the line's text, is the source's (a conditional branch read as its
   copy's then part, the core's cond_tails; a jump past an emptied tail, inv_opt_tail_thread_flow: the recorded example's
   second switch, its case 1's `List_page = 0` the first switch's branch named; switch statement_referrers_flow).
   O(lines x line + labels log labels) */
static void stt_referrers(const InvOwnerInput *in, const SttLoopLabel *sorted, int m, int *lo, int *lo2, int *hi, int *refs)
{
  static const char word[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_";
  SttLoopLabel key;
  const SttLoopLabel *hit;
  char token[64];
  int s, q, k, cc, closing, flow = !inv_rules_off("statement_referrers_flow");
  for ( s = 0; s < in->statements; ++s )
    for ( closing = -1, q = in->first[s]; q < in->first[s + 1]; ++q )
    {
      /* (a label among a line's operands: a whole word of them, as inv_statement_while_generate reads them) */
      const char *p = in->line[q][0] == '\t' ? strchr(in->line[q] + 1, '\t') : 0;
      if ( flow && closing < 0 )
      {
        for ( closing = in->first[s + 1] - 1; closing > in->first[s] && in->line[closing][0] == '.'; --closing )
          ;
        closing = closing >= in->first[s] && inv_lines_branch(in->line[closing], &cc, token) ? closing : in->first[s + 1];
      }
      if ( flow && q == closing )
        p = 0;   /* (the closing branch: its flow below) */
      for ( ; p && *(p += strcspn(p, word)); p += strspn(p, word) )
      {
        snprintf(token, sizeof(token), "%.*s", (int)strspn(p, word), p), key.label = token;
        if ( !(hit = bsearch(&key, sorted, (unsigned int)m, sizeof(SttLoopLabel), by_loop_label)) )
          continue;
        k = hit->statement;
        stt_referrer(s, k, lo, lo2, hi, refs);
      }
      if ( flow && q == closing && (k = in->successors[2 * s + 1]) >= 0 )
        stt_referrer(s, k, lo, lo2, hi, refs);
    }
}

/* (a statement ending in an unconditional branch, and its target.  opt_fold 00441ae0's masks 0x100 / 0x200 (a
   condition's or a jump's target an empty jump block: the chain's end) retarget the branches to such a jump, so an inner
   if's branch to its join, the enclosing then part's closing jump, reaches that jump's target, the jump left at the end
   of the inner then part's last statement (traced: analysis/phase12/traces/or-and-v1.txt, n1: BNE _73 past _870 BRA _73;
   the recorded example `Dir |= 2` and its BRA one statement).  Sorted by target, then statement.) */
typedef struct { int target, statement; } SttJump;
static const SttJump *stt_jumps;   /* (the sorted jumps: by_jump_after looks at the element before its match) */
static int by_jump(const void *a, const void *b)
{
  const SttJump *x = a, *y = b;
  return x->target != y->target ? (x->target > y->target) - (x->target < y->target) : (x->statement > y->statement) - (x->statement < y->statement);
}
/* (bsearch's order for the first jump to the key's target after the key's statement: equal there alone.  O(1)) */
static int by_jump_after(const void *key, const void *element)
{
  const SttJump *k = key, *e = element;
  if ( k->target != e->target )
    return (k->target > e->target) - (k->target < e->target);
  if ( e->statement <= k->statement )
    return 1;
  return e > stt_jumps && e[-1].target == k->target && e[-1].statement > k->statement ? -1 : 0;
}
/* the nearest statement after `after` ending in a jump to `target`, -1 none.  O(log jumps) */
static int stt_threaded(const SttJump *jumps, int count, int target, int after)
{
  SttJump key;
  const SttJump *hit;
  key.target = target, key.statement = after, stt_jumps = jumps;
  hit = count > 0 ? bsearch(&key, jumps, (unsigned int)count, sizeof(SttJump), by_jump_after) : 0;
  return hit ? hit->statement : -1;
}

static const char *stt_refused_heads;   /* (for (;;) heads refused by inv_statement_if_generate's measure, while it measures) */
static const char *stt_named_ifs;   /* (ifs whose then part holds a label named from before it, taken: inv_statement_if_choose) */
static char *stt_named_candidates;   /* (out: the ifs refused for such a label alone, the choices' candidates) */
static int stt_deciding;
/* (the ifs and do loops above: the labels' referrers by bsearch, the closures by the sparse tables.  O(lines x line +
   statements log statements) time, O(statements log statements) memory) */
static int stt_if_generate(const InvOwnerInput *in, const char (*labels)[64], const int *loop_test, const char *test_only, int *if_join,
                           int *else_join, int *do_head, int *if_last, int *ever_head)
{
  enum { NONE = 1 << 30 };
  int n = in->statements, s, m = 0, count = 0, cc;
  SttLoopLabel *sorted = calloc((unsigned int)n + 1, sizeof(SttLoopLabel));
  int *lo = calloc((unsigned int)n + 1, sizeof(int)), *lo2 = calloc((unsigned int)n + 1, sizeof(int));
  int *hi = calloc((unsigned int)n + 1, sizeof(int)), *target = calloc((unsigned int)n + 1, sizeof(int));
  SttSparse tlo = {0, 0, 0}, thi = {0, 0, 0}, tback = {0, 0, 0}, tend = {0, 0, 0};
  SttJump *jumps = calloc((unsigned int)n + 1, sizeof(SttJump));
  int *ever = calloc((unsigned int)n + 1, sizeof(int)), *ends = calloc((unsigned int)n + 1, sizeof(int));
  char *cont = calloc((unsigned int)n + 1, 1);   /* (a for (;;)'s continue target: its head, or the while's test it starts with) */
  char *else_at = calloc((unsigned int)n + 1, 1);   /* (an else part's first statement: the jump before it the else's) */
  int *refs = calloc((unsigned int)n + 1, sizeof(int)), nj = 0;
  /* (the parts around the statement: each if / else's then and else parts, their ends and the targets their code leaves
     them for, a stack; a statement's place past empty statements, a part's last statement with code) */
  int *part_end = calloc(2 * (unsigned int)n + 2, sizeof(int)), *part_exit = calloc(2 * (unsigned int)n + 2, sizeof(int)), depth = 0;
  int *place = calloc((unsigned int)n + 1, sizeof(int)), *last_code = calloc((unsigned int)n + 1, sizeof(int));
  char *held = calloc((unsigned int)n + 1, 1);   /* (a test a construct holds: a chain's, a while's) */
  int *bad_back = calloc((unsigned int)n + 1, sizeof(int));
  SttSparse tbad = {0, 0, 0};
  int *lo_c = calloc((unsigned int)n + 1, sizeof(int)), *hi_c = calloc((unsigned int)n + 1, sizeof(int)), q2;
  int *thread_to = calloc((unsigned int)n + 1, sizeof(int));   /* (an inner if's join threaded: statement_else_after_return) */
  SttSparse tever = {0, 0, 0}, twhile = {0, 0, 0}, tcback = {0, 0, 0};
  char token[64];
  if ( !sorted || !lo || !lo2 || !hi || !target || !jumps || !else_at || !refs || !ever || !ends || !cont || !part_end || !part_exit || !place
       || !last_code || !held || !bad_back || !lo_c || !hi_c || !thread_to )
    return free(sorted), free(lo), free(lo2), free(hi), free(target), free(jumps), free(else_at), free(refs), free(ever), free(ends), free(cont),
           free(part_end), free(part_exit), free(place), free(last_code), free(held), free(bad_back), free(lo_c), free(hi_c), free(thread_to), -1;
  for ( s = 0; s < n; ++s )
  {
    lo[s] = lo2[s] = NONE, hi[s] = -1, if_join[s] = else_join[s] = do_head[s] = -1, ever[s] = -1, ends[s] = NONE;
    if ( if_last )
      if_last[s] = -1;
    if ( ever_head )
      ever_head[s] = -1;
    target[s] = in->successors[2 * s + 1] >= 0 ? in->successors[2 * s + 1] : NONE;
    if ( labels[s][0] )
      sorted[m].label = labels[s], sorted[m++].statement = s;
  }
  qsort(sorted, (unsigned int)m, sizeof(SttLoopLabel), by_loop_label);
  stt_referrers(in, sorted, m, lo, lo2, hi, refs);
  for ( s = 0; s < n; ++s )
  {
    int q, at = -1;
    for ( q = in->first[s]; q < in->first[s + 1]; ++q )
      if ( in->line[q][0] != '.' )
        at = q;
    if ( at >= 0 && inv_lines_branch(in->line[at], &cc, token) && cc == 11 && in->successors[2 * s] < 0 && in->successors[2 * s + 1] >= 0 )
      jumps[nj].target = in->successors[2 * s + 1], jumps[nj++].statement = s;
    /* (an empty statement: no code, no referrer; opt_tail 0047d3a0's split tail (split_tail 0047d9bd's block) once the
       tail went back into each predecessor, the core's tail_unmerge) */
    last_code[s] = at >= 0 || refs[s] ? s : s > 0 ? last_code[s - 1] : -1;
  }
  inv_statement_places(in, place);
  for ( s = 0; s < n; ++s )
    if ( loop_test && loop_test[s] >= 0 && loop_test[s] < n )
    {
      int q, e = inv_statement_while_test_last(in, s + 1, loop_test[s]);
      for ( q = loop_test[s]; q <= e || q == loop_test[s]; ++q )
        held[q] = 1;   /* (a while's test, each of its chain's) */
    }
  /* (a branch back out before a loop's head that cannot close a loop crossing it: no while's test, its target no
     unconditional jump's from after it (no for (;;)'s head; a do's back branch crossing the loop its own check refuses)) */
  for ( s = 0; s < n; ++s )
    bad_back[s] = target[s] != NONE && target[s] < s && (held[s] || stt_threaded(jumps, nj, target[s], target[s]) >= 0) ? target[s] : NONE;
  qsort(jumps, (unsigned int)nj, sizeof(SttJump), by_jump);
  if ( n < 1 || !stt_sparse(&tlo, lo, n, 0) || !stt_sparse(&thi, hi, n, 1) || !stt_sparse(&tback, target, n, 0) || !stt_sparse(&tbad, bad_back, n, 0) )
    return free(sorted), free(lo), free(lo2), free(hi), free(target), free(jumps), free(else_at), free(refs), free(ever), free(ends), free(cont), free(tlo.v),
           free(thi.v), free(tback.v), free(part_end), free(part_exit), free(place), free(last_code), free(held), free(bad_back), free(tbad.v), n < 1 ? 0 : -1;
  /* (for (;;): statement 00411a57's loop with no condition (traced: the original compiler trace
     analysis/phase12/traces/forever-v1.txt, i5): the body from its head h, its end e's own unconditional jump back to h,
     a continue a branch back to h, a break a branch past e.  The last statement ending in a jump back to h, h's label
     named inside h .. e alone, the labels inside named from inside, no branch inside back before h.  The branches to a
     loop's head then no back branch for the constructs inside it (a continue): the targets taken again without them) */
  /* (a for (;;) whose body starts with a while: the loop's head the while's entry, its jump to the test, so the jumps back
     threaded through it to the while's test (opt_fold's mask 0x200; the recorded example): the head the entry, the test a
     continue's target too; switch statement_for_ever_while) */
  for ( s = nj - 1; s >= 0 && ever_head && !inv_rules_off("statement_for_ever"); --s )
  {
    int h = jumps[s].target, e = jumps[s].statement, q = h;
    if ( h <= e && lo[h] < h && loop_test && loop_test[lo[h]] == h && !inv_rules_off("statement_for_ever_while") )
      q = lo[h];   /* (the while's entry: the loop's head) */
    /* (a label inside named from before the loop: a goto into its body (a tail opt_tail made common to a code before the
       loop, the recorded example's exit), legal C, the loop's braces around it; switch statement_for_ever_entry.  Named from after
       it (the recorded example's entry again): a goto back into the body, the head no while's entry (a loop accepted
       before, its head after h, has no branch inside back before its head, so ends inside this one; through a while's
       entry it could start before q); switch statement_for_ever_reentry) */
    /* (the head named from before the loop: control arriving at its first statement from before begins the loop (the
       exit of the construct before it, a busy-wait's or an if / else's join there: the recorded example's `while
       (kbd_index != 37 && kbd_index != 38);` before the test loop, the recorded example's advance before its search);
       traced: the original compiler trace analysis/phase12/traces/ever-head-entered-v1.txt; switch
       statement_for_ever_head_entered) */
    /* (a branch inside back out before q, a goto (the recorded example's `case 38:` back to the screen's redraw): the loop
       kept where no such branch can close a loop crossing it (bad_back above); switch statement_for_ever_goto_back) */
    if ( h > e || ever[h] >= 0 || (s + 1 < nj && jumps[s + 1].target == h) || (lo[h] < q && inv_rules_off("statement_for_ever_head_entered"))
         || hi[h] > e
         || (stt_range(&tback, q, e, 0) < q && (inv_rules_off("statement_for_ever_goto_back") || stt_range(&tbad, q, e, 0) < q))
         || (q < e && ((stt_range(&tlo, q + 1, e, 0) < q && inv_rules_off("statement_for_ever_entry"))
                       || (stt_range(&thi, q + 1, e, 1) > e && (q != h || inv_rules_off("statement_for_ever_reentry")))))
         || (loop_test && q > 0 && loop_test[q - 1] >= 0) )
      continue;   /* (one loop a head: its last jump back the end; a while's body no for's) */
    if ( stt_refused_heads && stt_refused_heads[q] )
      continue;   /* (refused by the whole function's measure: inv_statement_if_generate) */
    for ( q2 = q + 1; q2 <= e && (ever[q2] < 0 || ever[q2] <= e); ++q2 )
      ;   /* (a loop found before (an inner one, a later head) crossing this one's end: started inside, ending after e) */
    if ( q2 <= e )
      continue;
    ever[q] = ever[h] = e, ever_head[e] = q, ends[e] = q, cont[h] = cont[q] = 1;
  }
  for ( s = 0; s < n; ++s )
    if ( target[s] != NONE && cont[target[s]] && target[s] <= s && (ever[target[s]] < 0 || s <= ever[target[s]]) )
      target[s] = NONE;   /* (a continue: no back branch out of the constructs inside the loop; a jump back from after the
                             loop a goto into it) */
  free(tback.v);
  if ( !stt_sparse(&tback, target, n, 0) || !stt_sparse(&tend, ends, n, 0) )
    return free(sorted), free(lo), free(lo2), free(hi), free(target), free(jumps), free(else_at), free(refs), free(ever), free(ends), free(cont), free(tlo.v),
           free(thi.v), free(tback.v), free(tend.v), free(part_end), free(part_exit), free(place), free(last_code), free(held), free(bad_back), free(tbad.v), -1;
  /* (a then part entered from outside, statement_if_entered: per head its for (;;)'s end (ever), per while's entry its
     test (loop_test)) */
  for ( s = 0; s < n; ++s )
    hi_c[s] = loop_test && loop_test[s] >= 0 ? loop_test[s] : -1,
    lo_c[s] = target[s] != NONE && target[s] < s && in->successors[2 * s] >= 0 ? target[s] : NONE;   /* (a conditional branch back) */
  if ( !stt_sparse(&tever, ever, n, 1) || !stt_sparse(&twhile, hi_c, n, 1) || !stt_sparse(&tcback, lo_c, n, 0) )
    return free(sorted), free(lo), free(lo2), free(hi), free(target), free(jumps), free(else_at), free(refs), free(ever), free(ends), free(cont), free(tlo.v),
           free(thi.v), free(tback.v), free(tend.v), free(part_end), free(part_exit), free(place), free(last_code), free(held), free(bad_back), free(tbad.v),
           free(lo_c), free(hi_c), free(thread_to), free(tever.v), free(twhile.v), free(tcback.v), -1;
  /* (a .. b closed: every label inside named from inside alone, no branch inside back before a) */
#define STT_CLOSED(a, b) ((a) > (b) || (stt_range(&tlo, a, b, 0) >= (a) && stt_range(&thi, a, b, 1) <= (b) \
                                        && stt_range(&tback, a, b, 0) >= (a) && stt_range(&tend, a, b, 0) >= (a)))
  /* (a .. b closed but for labels a source's goto names from after it (legal C into a block; statement_if_entered): none
     named from before a (an enclosing construct's branch), no branch inside back before a, no loop ending inside started
     before it, no for (;;) or while started inside ending after b (a branch back into it from after b a goto then: a do
     around it would cross the if) */
  /* (a .. b closed but for a source's goto inside back out before a (a jump, not a do's test, statement_if_goto_back):
     every label inside named from inside alone, no conditional branch inside back before a, no loop ending inside started
     before it) */
#define STT_GOTO_BACK(a, b) ((a) > (b) || (stt_range(&tlo, a, b, 0) >= (a) && stt_range(&thi, a, b, 1) <= (b) \
                                           && stt_range(&tcback, a, b, 0) >= (a) && stt_range(&tend, a, b, 0) >= (a)))
  /* (STT_ENTERED but for a label inside named from before a too: a goto into the then part from before the if, legal C
     (the recorded example's check loop's `goto L8B54` into the error part): a choice the caller decides by the printing
     (inv_statement_if_choices, inv_statement_if_choose); switch statement_if_named_before) */
#define STT_NAMED(a, b) ((a) > (b) || (stt_range(&tback, a, b, 0) >= (a) && stt_range(&tend, a, b, 0) >= (a) \
                                       && stt_range(&tever, a, b, 1) <= (b) && stt_range(&twhile, a, b, 1) <= (b)))
#define STT_ENTERED(a, b) ((a) > (b) || (stt_range(&tlo, a, b, 0) >= (a) && stt_range(&tback, a, b, 0) >= (a) \
                                         && stt_range(&tend, a, b, 0) >= (a) && stt_range(&tever, a, b, 1) <= (b) \
                                         && stt_range(&twhile, a, b, 1) <= (b)))
  for ( s = 0; s < n; ++s )
  {
    int t = in->successors[2 * s + 1], last, u, threaded = 0, e, p;
    while ( depth > 0 && part_end[depth - 1] <= s )
      --depth;   /* (the parts ended before s) */
    for ( last = in->first[s + 1] - 1; last >= in->first[s] && in->line[last][0] == '.'; --last )
      ;
    /* (a conditional branch falling into s + 1, or into the exit after the last statement) */
    if ( last < in->first[s] || !inv_lines_branch(in->line[last], &cc, token) || cc == 11
         || !(in->successors[2 * s] == s + 1 || (s + 1 == n && in->successors[2 * s] < 0)) )
      continue;
    /* (a then part closed up to the nearest statement ending in a jump to t alone, that jump an enclosing if's over its
       else part (the jump no line of its own): its join the else part's first statement, the branch threaded past the
       jump) */
    if ( t > s + 1 && t < n && !inv_rules_off("statement_if") && !STT_CLOSED(s + 1, t - 1) && !inv_rules_off("statement_if_threaded")
         && (u = stt_threaded(jumps, nj, t, s)) > s && u + 1 < t && else_at[u + 1] && STT_CLOSED(s + 1, u) )
      t = u + 1, threaded = 1;
    /* (a then part closed up to the statement ending in a while's entry, its jump to t the while's test: its join the
       while's body, where the while prints (the branch threaded through the entry's jump)) */
    else if ( t > s + 1 && t < n && !inv_rules_off("statement_if") && !STT_CLOSED(s + 1, t - 1) && !inv_rules_off("statement_while_after_if")
              && loop_test && (u = stt_threaded(jumps, nj, t, s)) > s && u + 1 < t && loop_test[u] == t && STT_CLOSED(s + 1, u) )
      t = u + 1, threaded = 1;
    if ( thread_to[s] > s + 1 )
      t = thread_to[s], threaded = 1;   /* (an inner if's branch threaded to the join of the if / else around it past its
                                           else part: its own join the then part's end, statement_else_after_return) */
    if ( t > s + 1 && t < n && !inv_rules_off("statement_if") && stt_named_candidates && !inv_rules_off("statement_if_named_before")
         && !STT_CLOSED(s + 1, t - 1) && (inv_rules_off("statement_if_entered") || !STT_ENTERED(s + 1, t - 1))
         && (inv_rules_off("statement_if_goto_back") || !STT_GOTO_BACK(s + 1, t - 1)) && STT_NAMED(s + 1, t - 1) )
      stt_named_candidates[s] = 1;   /* (refused for a label named from before alone: a choice) */
    if ( t > s + 1 && t < n && !inv_rules_off("statement_if")
         && (STT_CLOSED(s + 1, t - 1) || (!inv_rules_off("statement_if_entered") && STT_ENTERED(s + 1, t - 1))
             || (!inv_rules_off("statement_if_goto_back") && STT_GOTO_BACK(s + 1, t - 1))
             || (stt_named_ifs && stt_named_ifs[s] && !inv_rules_off("statement_if_named_before") && STT_NAMED(s + 1, t - 1))) )
    {
      int j = in->successors[2 * (t - 1) + 1];
      if_join[s] = t, ++count;
      /* (the else part t .. j - 1: its labels named from inside it, t's from s too) */
      if ( !threaded && t - 1 > s && in->successors[2 * (t - 1)] < 0 && j > t && j < n && !stt_epilogue(in->line[in->first[j]]) && lo[t] == s
           && (lo2[t] == NONE || lo2[t] >= t) && hi[t] <= j - 1 && stt_range(&tback, t, j - 1, 0) >= t && stt_range(&tend, t, j - 1, 0) >= t
           && (t + 1 > j - 1 || (stt_range(&tlo, t + 1, j - 1, 0) >= t && stt_range(&thi, t + 1, j - 1, 1) <= j - 1)) )
        else_join[s] = j, else_at[t] = 1, part_end[depth] = j, part_exit[depth++] = j, part_end[depth] = t, part_exit[depth++] = j;
      /* (a then part ending in a jump to the test of the while after the if / else: the else part t .. u, u its statement
         ending in the while's entry (loop_test[u] == j), the join u + 1 the while's body, where the while prints.  The then
         part's jump to the join, there the entry's empty jump block, threaded to the test by opt_fold 00441ae0 (opt_fold.c
         242-256, mask 0x200), as statement_while_after_if's branch.  Traced: the original compiler trace
         analysis/phase12/traces/else-while-v1.txt (the then part's BRA _16 the while's test, the else part's BRA _16 the
         entry); the recorded example's `pot_data = (pot_data & 3) + 8 / + 4`; switch statement_else_while) */
      else if ( !threaded && t - 1 > s && in->successors[2 * (t - 1)] < 0 && j > t && j < n && loop_test && (u = stt_threaded(jumps, nj, j, t - 1)) >= t
                && u + 1 < j && loop_test[u] == j && lo[t] == s && (lo2[t] == NONE || lo2[t] >= t) && hi[t] <= u && stt_range(&tback, t, u, 0) >= t
                && stt_range(&tend, t, u, 0) >= t && (t + 1 > u || (stt_range(&tlo, t + 1, u, 0) >= t && stt_range(&thi, t + 1, u, 1) <= u))
                && !inv_rules_off("statement_else_while") )
        else_join[s] = u + 1, else_at[t] = 1, part_end[depth] = u + 1, part_exit[depth++] = j, part_end[depth] = t, part_exit[depth++] = j;
      /* (a then part ending in a jump to the head of the for (;;) around it: the if / else's join the loop's end, threaded
         to its head (i6: if ... else if ... in for (;;)); the else part t .. e, its join e + 1, n after the last statement) */
      else if ( !threaded && t - 1 > s && in->successors[2 * (t - 1)] < 0 && j >= 0 && j <= s && ever[j] >= t
                && !inv_rules_off("statement_for_ever_else") && lo[t] == s && (lo2[t] == NONE || lo2[t] >= t) && hi[t] <= ever[j]
                && stt_range(&tback, t, ever[j], 0) >= t && (t == ever[j] || stt_range(&tend, t, ever[j] - 1, 0) >= t)
                && (t + 1 > ever[j] || (stt_range(&tlo, t + 1, ever[j], 0) >= t && stt_range(&thi, t + 1, ever[j], 1) <= ever[j])) )
        else_join[s] = ever[j] + 1, else_at[t] = 1, part_end[depth] = ever[j] + 1, part_exit[depth++] = j, part_end[depth] = t, part_exit[depth++] = j;
      /* (an else part up to the end of the then or else part around the if: the then part's jump to the block after the
         if, there an empty jump block (the jump closing the part around it), threaded on to that jump's target by opt_fold
         00441ae0 (opt_fold.c 242-256, mask 0x200: a block ending in a jump to an empty jump chain takes the chain's
         target).  Traced: the original compiler trace analysis/phase12/traces/else-threaded-v1.txt (e1, e3;
         the recorded example's if ... else if ... chains in both parts of an if / else).  The targets compared by their
         places past empty statements, the then part's jump its last statement's with code (e2's tail, opt_tail's, taken
         back); the else part closed as above, its join the part's end; switch statement_if_else_threaded) */
      else if ( !threaded && depth > 0 && (e = part_end[depth - 1]) > t && e <= n && (p = last_code[t - 1]) > s && in->successors[2 * p] < 0
                && in->successors[2 * p + 1] >= 0 && part_exit[depth - 1] >= 0 && place[in->successors[2 * p + 1]] == place[part_exit[depth - 1]]
                && lo[t] == s && (lo2[t] == NONE || lo2[t] >= t) && hi[t] <= e - 1 && stt_range(&tback, t, e - 1, 0) >= t
                && stt_range(&tend, t, e - 1, 0) >= t && (t + 1 > e - 1 || (stt_range(&tlo, t + 1, e - 1, 0) >= t && stt_range(&thi, t + 1, e - 1, 1) <= e - 1))
                && !inv_rules_off("statement_if_else_threaded") )
      {
        int x = part_exit[depth - 1];
        else_join[s] = e, else_at[t] = 1, part_end[depth] = e, part_exit[depth++] = x, part_end[depth] = t, part_exit[depth++] = in->successors[2 * p + 1];
      }
      /* (an else part after a then part ending in a return (its last statement's jump the exit's, or a return statement's
         that goes there: opt_tail's merged return copies): the then part's closing jump over the else dead after it and
         removed, an inner if's branch past its then part threaded
         to the join through that jump (opt_fold 00441ae0, mask 0x200) before: that branch's target j the join, t .. j - 1
         the else part, the inner if's join the then part's end.  Traced: the original compiler trace
         analysis/phase12/traces/else-return-v1.txt (`BEQ _5` past the else `_4 MOVE.L D0,_mul`, the then part's `BRA _7`
         the return); the recorded example's `if (dir) { if (example_symbol ()) return 1; } else mul = 1;`; switch
         statement_else_after_return) */
      else if ( !threaded && t - 1 > s && in->successors[2 * (t - 1)] < 0
                && ((q2 = in->successors[2 * (t - 1) + 1]) < 0 || (in->successors[2 * q2] < 0 && in->successors[2 * q2 + 1] < 0))
                && !inv_rules_off("statement_else_after_return") )
      {
        int u, j = -1, inner = -1, branches = 0;
        for ( u = s + 1; u < t - 1; ++u )
          if ( in->successors[2 * u] == u + 1 && (q2 = in->successors[2 * u + 1]) > t && q2 < n && (j < 0 || q2 < j) )
            j = q2, inner = u;   /* (the nearest join a branch inside passes the else part to) */
        for ( u = s + 1; inner >= 0 && u < t - 1; ++u )
          branches += in->successors[2 * u] == u + 1 && in->successors[2 * u + 1] == j;   /* (one inner if's: a || / && chain's
                                                                                             tests to the join not taken) */
        if ( inner >= 0 && branches == 1 && !stt_epilogue(in->line[in->first[j]]) && lo[t] == s && (lo2[t] == NONE || lo2[t] >= t) && hi[t] <= j - 1
             && stt_range(&tback, t, j - 1, 0) >= t && stt_range(&tend, t, j - 1, 0) >= t
             && (t + 1 > j - 1 || (stt_range(&tlo, t + 1, j - 1, 0) >= t && stt_range(&thi, t + 1, j - 1, 1) <= j - 1)) )
        {
          for ( u = s + 1; u < t - 1; ++u )
            if ( in->successors[2 * u] == u + 1 && in->successors[2 * u + 1] == j )
              thread_to[u] = t;   /* (each inner branch to the join: its if's join the then part's end) */
          else_join[s] = j, else_at[t] = 1, part_end[depth] = j, part_exit[depth++] = j, part_end[depth] = t, part_exit[depth++] = j;
        }
      }
    }
    else if ( t >= 0 && t <= s && !inv_rules_off("statement_do")
              && (lo[t] >= t || (lo2[t] >= t && if_join[lo[t]] == t && !inv_rules_off("statement_do_after_if")))
              && (hi[t] <= s || (lo2[t] == hi[t] && in->successors[2 * hi[t] + 1] == t
                                 && (in->successors[2 * hi[t]] == hi[t] + 1 || (hi[t] + 1 == n && in->successors[2 * hi[t]] < 0)))
                  /* (the do the first statement of a while's body, the while's test a || / && chain: its tests' branches
                     to the body the do's head's other referrers (statement's while: the entry's jump to the tests after
                     the body, each test branching back to its first block; traced: the original compiler trace
                     analysis/phase12/traces/while-do-head-v1.txt, `BEQ _3` / `BGT _3`; the recorded example's busy wait for
                     RR0's 0x40; switch statement_do_while_head) */
                  || (t > 0 && loop_test && loop_test[t - 1] > s && lo2[t] >= loop_test[t - 1]
                      && hi[t] <= inv_statement_while_test_last(in, t, loop_test[t - 1]) && !inv_rules_off("statement_do_while_head")))
              && (t == s || (stt_range(&tlo, t + 1, s, 0) >= t && stt_range(&thi, t + 1, s, 1) <= s && stt_range(&tback, t, s - 1, 0) >= t))
              && !(t > 0 && loop_test && loop_test[t - 1] == s) )
      do_head[s] = t, ++count;
  }
  /* (|| and && conditions, inv_bb_ebcc_chain: tests from .. b, each but the first its statement's condition alone (test_only), each
     falling into the next, reducing to one piece whose branch passes the then part b + 1 .. j - 1; no label after `from`
     named from outside the tests; the then part closed but for b + 1's label, named from the tests; an else as above,
     j's label named from the construct alone.  The tests' own ifs give way to it.  Traced: the original compiler trace
     analysis/phase12/traces/or-and-v1.txt) */
  for ( s = n - 1; test_only && if_last && s > 0 && !inv_rules_off("statement_if_chain"); --s )
  {
    int t = s + 1, j, a = s, from, to, q, j2, u = -1, threaded, named;
    if ( !test_only[s] || in->successors[2 * s] != t || (j = in->successors[2 * s + 1]) <= t || j >= n )
      continue;
    while ( a > 0 && test_only[a] && in->successors[2 * (a - 1)] == a && in->successors[2 * (a - 1) + 1] > a )
      --a;   /* (the first test's statement may hold more before its condition: the statements before the if) */
    if ( a == s || (from = inv_bb_ebcc_chain(in->successors, a, s, &to)) < 0 || from == s || to != j
         || stt_range(&tlo, from + 1, s, 0) < from || stt_range(&thi, from + 1, s, 1) > s || (lo[t] != NONE && (lo[t] < from || hi[t] > s)) )
      continue;
#define STT_THEN(j) (stt_range(&tback, t, (j) - 1, 0) >= t && stt_range(&tend, t, (j) - 1, 0) >= t \
                     && (t + 1 > (j) - 1 || (stt_range(&tlo, t + 1, (j) - 1, 0) >= t && stt_range(&thi, t + 1, (j) - 1, 1) <= (j) - 1)))
    if ( !STT_THEN(j) && (inv_rules_off("statement_if_threaded") || (u = stt_threaded(jumps, nj, j, s)) < t || u + 1 >= j || !else_at[u + 1]
                          || !STT_THEN(u + 1)) )
      continue;
    threaded = !STT_THEN(j);
#undef STT_THEN
    j = threaded ? u + 1 : j;
    for ( q = from; q <= s; ++q )
      if_join[q] = else_join[q] = -1, held[q] = 1;
    if_join[from] = j, if_last[from] = s;
    j2 = in->successors[2 * (j - 1) + 1];
    for ( named = 0, q = from; q <= s; ++q )
      named += in->successors[2 * q + 1] == j;   /* (j's label named by the tests alone: no then part's branch to it) */
    if ( !threaded && j - 1 > s && in->successors[2 * (j - 1)] < 0 && j2 > j && j2 < n && !stt_epilogue(in->line[in->first[j2]]) && lo[j] >= from
         && refs[j] == named && stt_range(&tback, j, j2 - 1, 0) >= j && stt_range(&tend, j, j2 - 1, 0) >= j
         && (j + 1 > j2 - 1 || (stt_range(&tlo, j + 1, j2 - 1, 0) >= j && stt_range(&thi, j + 1, j2 - 1, 1) <= j2 - 1)) )
      else_join[from] = j2;
    s = from;
  }
  /* (a chain whose then part is a jump, `if (a || b) goto L;` (a break, a continue, a return): statement's then part a
     goto block, threaded away by opt_fold 00441ae0 (opt_fold.c 242-256, mask 0x100: a test to an empty jump chain; 0x1000:
     the last test's branch over the jump inverted to its target), each test branching to L or past the next as above,
     the last falling into the statement after.  Separate `if (a) goto L;` statements give the same lines (traced:
     the original compiler trace analysis/phase12/traces/goto-chain-v1.txt, g1 and g3): the chain printed as one.
     The tests no construct's (an if's, a do's back branch, a while's test, a chain's), no label after `from` named from
     outside them.  if_join[from] -2, if_last[from] the last test; switch statement_if_goto_chain) */
#define STT_FREE(q) (if_join[q] == -1 && do_head[q] < 0 && !held[q])
  for ( s = n - 1; test_only && if_last && s > 0 && !inv_rules_off("statement_if_goto_chain"); --s )
  {
    int a = s, from, to, j;
    if ( !test_only[s] || !STT_FREE(s) || in->successors[2 * s] != s + 1 || (j = in->successors[2 * s + 1]) < 0 || j == s + 1 )
      continue;
    while ( a > 0 && test_only[a] && STT_FREE(a - 1) && in->successors[2 * (a - 1)] == a && in->successors[2 * (a - 1) + 1] >= 0
            && in->successors[2 * (a - 1) + 1] != a )
      --a;   /* (the first test's statement may hold more before its condition, as above) */
    if ( a == s || (from = inv_bb_ebcc_chain(in->successors, a, s, &to)) < 0 || from == s || to != j
         || stt_range(&tlo, from + 1, s, 0) < from || stt_range(&thi, from + 1, s, 1) > s )
      continue;
    if_join[from] = -2, if_last[from] = s;
    s = from;
  }
#undef STT_FREE
  for ( count = 0, s = 0; s < n; ++s )
    count += (if_join[s] >= 0) + (do_head[s] >= 0);
#undef STT_CLOSED
#undef STT_ENTERED
#undef STT_GOTO_BACK
#undef STT_NAMED
  free(sorted), free(lo), free(lo2), free(hi), free(target), free(jumps), free(else_at), free(refs), free(ever), free(ends), free(cont), free(tlo.v),
       free(thi.v), free(tback.v), free(tend.v), free(part_end), free(part_exit), free(place), free(last_code), free(held), free(bad_back), free(tbad.v),
       free(lo_c), free(hi_c), free(thread_to), free(tever.v), free(twhile.v), free(tcback.v);
  return count;
}

/* (statement e a lone jump with a mark of its own: its only code line the jump, a line record at it.  O(its lines)) */
static int stt_lone_marked(const InvOwnerInput *in, int e)
{
  int g, code = 0;
  for ( g = in->first[e]; g < in->first[e + 1]; ++g )
    code += in->line[g][0] == '\t';
  return code == 1 && in->source_line && in->source_line[e] > 0;
}
static unsigned int stt_input_key(const InvOwnerInput *in);
static unsigned int stt_decided_key;   /* (the last decided input's key, its statements and decisions: the measures' cache) */
static int stt_decided_n = -1;
static char *stt_decided_refused;
static const char *stt_forced_refused, *stt_forced_named;   /* (inv_statement_if_choose's readings, 0 none) */
static int *stt_choice_statement, stt_choice_count;   /* (the last structuring call's choices: inv_statement_if_choices) */
static char *stt_choice_kind, *stt_choice_taken;
/* the ifs and do loops (stt_if_generate) and two lossy points:
   - a for (;;) whose end is a lone jump with a mark of its own is the closing brace's or a goto statement's (both put a
     line record at the jump: traced, the original compiler trace analysis/phase12/traces/ever-mark-v1.txt, `.S
     _84,0x13,0xD` and `.S _813,0x100041,0x17`): read as no loop where the function has fewer jumps and branches no
     construct makes so (inv_statement_gotos, the breaks and continues the innermost scope's: stt_scope_joins), the
     decisions cached by the input (the recorded example's key-33 jump back to L27EA0 at 1250); switch
     statement_for_ever_marked;
   - an if whose then part holds a label named from before it (STT_NAMED) is not read.
   In the structuring's call (test_only given) both kinds are the caller's choices (inv_statement_if_choices: its
   printing counts the gotos of each, the measure here blind to the || / && chains an if inside breaks), which it hands
   back (inv_statement_if_choose) for the calls after.  O((k + 1) x stt_if_generate's) for k loops of the kind,
   O(stt_if_generate's) for an input decided before */
int inv_statement_if_generate(const InvOwnerInput *in, const char (*labels)[64], const int *loop_test, const char *test_only, int *if_join,
                              int *else_join, int *do_head, int *if_last, int *ever_head)
{
  int n = in->statements, count, e, base = -1, without, changed = 0;
  unsigned int key;
  const unsigned char *lp;
  char *refused, *candidates = 0;
  if ( stt_deciding || !ever_head )
    return stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
  if ( stt_forced_refused || stt_forced_named )
  {
    stt_deciding = 1, stt_refused_heads = stt_forced_refused, stt_named_ifs = stt_forced_named;
    count = stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
    stt_deciding = 0, stt_refused_heads = 0, stt_named_ifs = 0;
    return count;
  }
  if ( (!in->source_line || inv_rules_off("statement_for_ever_marked")) && !test_only )
    return stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
  for ( key = stt_input_key(in), e = 0; e < n; ++e )
  {
    for ( lp = (const unsigned char *)labels[e]; *lp; ++lp )
      key = (key ^ *lp) * 16777619u;
    key = (key ^ (unsigned int)(in->source_line ? in->source_line[e] : -1)) * 16777619u;
  }
  if ( test_only && (free(stt_choice_statement), free(stt_choice_kind), free(stt_choice_taken), stt_choice_count = 0,
                     stt_choice_statement = malloc(sizeof(int) * ((unsigned int)n + 1)), stt_choice_kind = malloc((unsigned int)n + 1),
                     stt_choice_taken = malloc((unsigned int)n + 1), !(candidates = calloc((unsigned int)n + 1, 1))) )
    return stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
  if ( key == stt_decided_key && n == stt_decided_n && stt_decided_refused && !candidates )
  {
    stt_deciding = 1, stt_refused_heads = stt_decided_refused;
    count = stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
    stt_deciding = 0, stt_refused_heads = 0;
    return count;
  }
  stt_named_candidates = candidates;
  count = stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
  stt_named_candidates = 0;
  if ( count < 0 || !(refused = calloc((unsigned int)n + 1, 1)) )
    return free(candidates), count;
  stt_deciding = 1, stt_refused_heads = refused;
  for ( e = 0; e < n && in->source_line && !inv_rules_off("statement_for_ever_marked"); ++e )
    if ( ever_head[e] >= 0 && stt_lone_marked(in, e) && (base >= 0 || (base = inv_statement_gotos(in, labels)) >= 0) )
    {
      refused[ever_head[e]] = 1;
      if ( (without = inv_statement_gotos(in, labels)) >= 0 && without < base )
        base = without, changed = 1;
      else
        refused[ever_head[e]] = 0;
      if ( candidates && stt_choice_statement && stt_choice_kind && stt_choice_taken )
        stt_choice_statement[stt_choice_count] = ever_head[e], stt_choice_kind[stt_choice_count] = 1,
        stt_choice_taken[stt_choice_count++] = !refused[ever_head[e]];   /* (a loop of the kind: the caller's choice too) */
    }
  for ( e = 0; candidates && stt_choice_statement && stt_choice_kind && stt_choice_taken && e < n; ++e )
    if ( candidates[e] )
      stt_choice_statement[stt_choice_count] = e, stt_choice_kind[stt_choice_count] = 2, stt_choice_taken[stt_choice_count++] = 0;
  if ( changed )
    count = stt_if_generate(in, labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
  stt_deciding = 0, stt_refused_heads = 0;
  free(stt_decided_refused), free(candidates);
  stt_decided_key = key, stt_decided_n = n, stt_decided_refused = refused;
  return count;
}

/* the lossy readings of the last structuring call (inv_statement_if_generate with test_only): kind 1 a for (;;) whose end
   is a lone jump with a mark of its own (statement: its head; taken: read as the loop), kind 2 an if whose then part
   holds a label named from before it (statement: its test; taken 0, not read); up to max.  The count.  O(choices) */
int inv_statement_if_choices(int *kind, int *statement, char *taken, int max)
{
  int k;
  for ( k = 0; k < stt_choice_count && k < max; ++k )
    kind[k] = stt_choice_kind[k], statement[k] = stt_choice_statement[k], taken[k] = stt_choice_taken[k];
  return k;
}
/* the readings the calls after take instead of deciding (the caller's, by its printing): refused[h] 1 a for (;;) head of
   kind 1 read as no loop, named[s] 1 an if of kind 2 read; 0, 0: deciding again.  The arrays the caller's, kept until
   then.  O(1) */
void inv_statement_if_choose(const char *refused, const char *named)
{
  stt_forced_refused = refused, stt_forced_named = named;
}

/* the cases of a switch jumping out of its body first .. e - 1 (case_place -2) placed: each before the block of the next
   case in the dispatch's order (the source's: emit_switch's compares) that has a block in the body, no case before it in
   that order going there and the statement before the block ending in a jump (else that statement would fall into the
   goto); with none after it, at the body's end (case_place e), a `break;` before it where the last statement falls
   (end_break).  at_block: the first case at each statement, scratch (left -1).  0 when one cannot be placed.  O(cases) */
static int stt_case_places(const InvOwnerInput *in, InvStatementSwitch *sw, int first, int e, int *at_block)
{
  int q, next = -1, ok = 1, c;
  for ( q = 0; q < sw->cases; ++q )
    if ( sw->case_place[q] == -1 )
      at_block[sw->case_statement[q]] = -1;
  for ( q = 0; q < sw->cases; ++q )
    if ( sw->case_place[q] == -1 && at_block[c = sw->case_statement[q]] < 0 )
      at_block[c] = q + 1;   /* (1 + the first case going there; 0 none: calloc's) */
  for ( q = sw->cases - 1; q >= 0; --q )
  {
    if ( sw->case_place[q] == -1 )
    {
      next = q;
      continue;
    }
    if ( next < 0 )
      sw->case_place[q] = e, sw->end_break |= in->successors[2 * (e - 1)] >= 0;
    else if ( at_block[c = sw->case_statement[next]] == next + 1 && (c == first || in->successors[2 * (c - 1)] < 0) )
      sw->case_place[q] = c;
    else
      ok = 0;
  }
  for ( q = 0; q < sw->cases; ++q )
    if ( sw->case_statement[q] >= 0 )
      at_block[sw->case_statement[q]] = 0;
  return ok;
}

/* (a switch's body first .. e - 1 closed: a label inside named from the dispatch or the body, no branch inside back
   before it, or a branch back out of it before the dispatch: a continue of a loop around the switch, a goto; none into
   the dispatch, its labels named from the dispatch alone (switch statement_switch_back_out); attempt 1 its cases'
   places (stt_case_places).  O(log statements + the cases)) */
static int stt_switch_closed(const InvOwnerInput *in, InvStatementSwitch *sw, int first, int e, int attempt, int *at_block, const SttSparse *tlo,
                             const SttSparse *thi, const SttSparse *tback)
{
  return !(stt_range(tlo, first, e - 1, 0) < sw->s || stt_range(thi, first, e - 1, 1) > e - 1
           || (stt_range(tback, first, e - 1, 0) < first
               && (inv_rules_off("statement_switch_back_out") || (sw->s + 1 <= first - 1 && stt_range(thi, sw->s + 1, first - 1, 1) > first - 1)))
           || (attempt == 1 && !stt_case_places(in, sw, first, e, at_block)));
}

/* The generating direction (the structured form): statement's switches (its 'S') at the lines.  statement 00411a57
   parses a switch's body after the dispatch emit_switch 004784a2 prints (compares or a table, then the default's jump:
   to the default case's block, or past the body when there is none); a case label (its 'C', default 'D') begins a block;
   break ('B') jumps to break_block, the block after the body.  Traced (the original compiler trace switch_forms.c,
   analysis/phase12/traces/switch-v1.txt): the bodies in the source's order, each break a BRA to the end, the default's
   jump the end's without a default case, the default's body's (before the end) with one.  For each switch: the dispatch
   statements s .. s + k - 1 and the default's lone jump after them (switch_linear's BRA), the body after them; its end
   the breaks' target (the jump closing the statement before a
   case's block, past every case), else the default's (after every case); the body closed (no label inside named from
   outside the dispatch and the body, no branch inside back before it), the end a statement, the default inside or the
   end.  sw[i].end set, -1 none; the count.  O(lines x line + statements log statements + the cases) time,
   O(statements log statements) memory */
int inv_statement_switch_generate(const InvOwnerInput *in, const char (*labels)[64], InvStatementSwitch *sw, int switches)
{
  enum { NONE = 1 << 30 };
  int n = in->statements, s, m = 0, count = 0, i, q, x, attempt;
  SttLoopLabel *sorted = calloc((unsigned int)n + 1, sizeof(SttLoopLabel));
  int *lo = calloc((unsigned int)n + 1, sizeof(int)), *lo2 = calloc((unsigned int)n + 1, sizeof(int));
  int *hi = calloc((unsigned int)n + 1, sizeof(int)), *target = calloc((unsigned int)n + 1, sizeof(int));
  int *place = calloc((unsigned int)n + 1, sizeof(int)), *at_block = calloc((unsigned int)n + 1, sizeof(int));
  SttSparse tlo = {0, 0, 0}, thi = {0, 0, 0}, tback = {0, 0, 0};
  for ( i = 0; i < switches; ++i )
    sw[i].end = sw[i].default_jump = -1;
  if ( !sorted || !lo || !lo2 || !hi || !target || !place || !at_block || n < 1 || inv_rules_off("statement_switch") )
    return free(sorted), free(lo), free(lo2), free(hi), free(target), free(place), free(at_block), 0;
  inv_statement_places(in, place);
  for ( s = 0; s < n; ++s )
  {
    lo[s] = lo2[s] = NONE, hi[s] = -1, target[s] = in->successors[2 * s + 1] >= 0 ? in->successors[2 * s + 1] : NONE;
    if ( labels[s][0] )
      sorted[m].label = labels[s], sorted[m++].statement = s;
  }
  qsort(sorted, (unsigned int)m, sizeof(SttLoopLabel), by_loop_label);
  stt_referrers(in, sorted, m, lo, lo2, hi, 0);
  if ( !stt_sparse(&tlo, lo, n, 0) || !stt_sparse(&thi, hi, n, 1) || !stt_sparse(&tback, target, n, 0) )
    return free(sorted), free(lo), free(lo2), free(hi), free(target), free(tlo.v), free(thi.v), free(tback.v), free(place), free(at_block), 0;
  for ( i = 0; i < switches; ++i )
  {
    int first = sw[i].s + sw[i].k, last = -1, e = -1, d = sw[i].default_statement, cc, exit_end, returns, c, ends, loop_b = -1;
    char token[64];
    /* (the dispatch's default jump to a label no statement begins: the exit.  A switch ending the function: no default
       case, its end the exit after the last statement, its breaks the jumps there (switch statement_switch_exit;
       the recorded example); else the switch stays in its goto form) */
    if ( d == -2 && inv_rules_off("statement_switch_exit") )
      continue;
    exit_end = d == -2, d = d == -2 ? n : d;
    /* (the default's jump: a lone BRA after the compares (switch_linear's), else the dispatch's closing jump; none: it
       falls into the body) */
    sw[i].jump = -1;
    if ( first < n && in->first[first + 1] - in->first[first] == 1 && inv_lines_branch(in->line[in->first[first]], &cc, token) && cc == 11 )
      sw[i].jump = first, d = d < 0 ? in->successors[2 * first + 1] : d, ++first;
    else if ( d < 0 && first - 1 >= 0 && in->successors[2 * (first - 1)] < 0 )
      d = in->successors[2 * (first - 1) + 1];
    else if ( d < 0 && first - 1 >= 0 && in->successors[2 * (first - 1)] == first )
      d = first;   /* (the dispatch falling into the body: its first block the default's) */
    /* (the default's lone jump to a label no statement begins, the dispatch naming none (switch_linear's BRA after
       range compares): the exit's, as above; switch statement_switch_exit_jump) */
    if ( d < 0 && sw[i].jump >= 0 && in->successors[2 * sw[i].jump] < 0 && !inv_rules_off("statement_switch_exit")
         && !inv_rules_off("statement_switch_exit_jump") )
      exit_end = 1, d = n;
    /* (a default's jump out of the function, to the exit (statement's return: no block of the body, no end): no case of
       this body's; the switch stays in its goto form) */
    if ( d < 0 )
      continue;
    sw[i].body = first, sw[i].default_statement = d, sw[i].end_break = 0;
    for ( q = 0; q < sw[i].cases; ++q )
      sw[i].case_place[q] = -1;
    /* (a default jumping back before the dispatch, a for (;;)'s head: the last statement jumping there, the loop's own back
       jump, the bound of a switch closing the loop's body: each break the loop's back jump, threaded to the head (opt_fold's
       mask 0x200), the last case's block ending in that jump, the switch's end past it (traced: the original compiler trace
       switch_loop_end.c, analysis/phase12/traces/switch-loop-end-v1.txt; the recorded example); switch statement_switch_loop_end) */
    for ( q = first; d >= 0 && d < first && q < n && !inv_rules_off("statement_switch_loop_end"); ++q )
      if ( in->successors[2 * q] < 0 && in->successors[2 * q + 1] == d )
        loop_b = q;
    /* (attempt 1, switch statement_switch_case_jump: cases whose statement is a goto out of the body leave no block in it,
       emit_switch's compare branching straight to the goto's target (opt_fold's mask 0x400, the lone jump block then
       unreachable and removed; traced: the original compiler trace analysis/phase12/traces/switch-case-jump-v1.txt,
       the recorded example's `case 38:` back before the loop, `case 37:` past it).  The body's cases those from its first
       statement up to the default's target, the end their nearest break past them, else that target (the target past an
       empty statement the end: places); the cases before the body or from its end on jump out (stt_case_places) */
    for ( attempt = 0; attempt < 2 && sw[i].end < 0; ++attempt )
    {
      int dd = d, out = 0;
      last = e = -1;
      if ( attempt == 1 && (inv_rules_off("statement_switch_case_jump") || exit_end || (dd < first && loop_b < 0)) )
        break;
      if ( attempt == 1 )
      {
        int bound = dd < first ? loop_b : dd;   /* (the body's cases up to the default's target, or the loop's back jump) */
        for ( q = 0; q < sw[i].cases; ++q )
          if ( (c = sw[i].case_statement[q]) >= first && c <= bound && c > last )
            last = c;
        for ( q = 0; q < sw[i].cases; ++q )
          if ( (c = sw[i].case_statement[q]) > first && c <= bound && in->successors[2 * (c - 1)] < 0 && (x = in->successors[2 * (c - 1) + 1]) > last )
            e = e < 0 || x < e ? x : e;
        if ( e < 0 )
          e = dd < first ? loop_b + 1 : dd > last ? dd : -1;
        /* (no case in the body, the default's block its first statement: each case `case v: break;`, its block the break's
           lone jump to the end threaded away (opt_fold's mask 0x400, as above), every compare going to the end, the exit
           after the last statement or the statement the default's block falls into; the cases before the default's
           block.  Traced: the original compiler trace analysis/phase12/traces/switch-break-cases-v1.txt
           (cases 0 to 1, 4 to 5 BLS / BRA _13, the default _5); the recorded example's pHSurvey->Flags; switch
           statement_switch_break_cases) */
        if ( last < 0 && dd == first && sw[i].cases > 0 && !inv_rules_off("statement_switch_break_cases") )
        {
          x = sw[i].case_statement[0];
          for ( q = 1; q < sw[i].cases && sw[i].case_statement[q] == x; ++q )
            ;
          e = x < 0 ? n : x;
          if ( q == sw[i].cases && e > first && stt_switch_closed(in, &sw[i], first, e, 0, at_block, &tlo, &thi, &tback) )
          {
            for ( q = 0; q < sw[i].cases; ++q )
              sw[i].case_place[q] = first;
            sw[i].end = e, sw[i].default_statement = first, ++count;
          }
          break;
        }
        for ( q = 0; q < sw[i].cases && e > first; ++q )
          if ( ((c = sw[i].case_statement[q]) >= 0 && (c < first || c >= e)) || (c < 0 && !inv_rules_off("statement_switch_case_return")) )
            sw[i].case_place[q] = -2, ++out;   /* (a case to a label no statement begins, the exit: its jump a return,
                                                  `case v: return;` placed as a goto out is; switch
                                                  statement_switch_case_return, the recorded example's `case 0`) */
        if ( !out )
          break;
        last = e = -1;
      }
      for ( q = 0; q < sw[i].cases; ++q )
        if ( sw[i].case_place[q] == -1 && sw[i].case_statement[q] > last )
          last = sw[i].case_statement[q];
      for ( q = 0; q < sw[i].cases && (sw[i].case_place[q] != -1 || sw[i].case_statement[q] >= 0); ++q )
        ;
      if ( q < sw[i].cases )
        continue;   /* (a case jumping to a label no statement begins, the exit: no block of the body; the goto form) */
      for ( returns = q = 0; q < sw[i].cases; ++q )
      {
        c = sw[i].case_statement[q];
        if ( sw[i].case_place[q] != -1 )
          continue;
        /* (the jump closing the statement before a case's block: a break when it goes past every case; to the exit a
           break of a switch ending the function) */
        if ( c > first && in->successors[2 * (c - 1)] < 0 && (x = in->successors[2 * (c - 1) + 1]) > last )
          e = e < 0 || (inv_rules_off("statement_switch_nearest_end") ? x > e : x < e) ? x : e;   /* (the nearest: statement's
                                      break_block the block right after the body; a jump farther a continue's or a goto's) */
        returns += c > first && in->successors[2 * (c - 1)] < 0 && in->successors[2 * (c - 1) + 1] < 0;
      }
      /* (the default a return, the switch's end before the exit: `default: return;` first in the body, the dispatch's jump
         to the exit the lone jump block's it reached through (opt_fold's mask 0x400, as statement_switch_default_jump's;
         the recorded example); switch statement_switch_default_return) */
      if ( exit_end && !returns && inv_rules_off("statement_switch_default_return") )
        continue;
      ends = exit_end && returns;
      /* (a switch ending the function with a default case in the body: no break past the cases, the jumps closing the
         cases' blocks the exit's (each break a jump to the function's end, a return's), the body up to the last statement,
         its end the exit (traced: the original compiler trace analysis/phase12/traces/switch-return-end-v1.txt;
         the recorded example); switch statement_switch_return_end) */
      if ( !ends && e < 0 && returns && dd >= first && dd <= last && !inv_rules_off("statement_switch_return_end") )
        ends = 2;
      if ( !ends && e < 0 && dd < first && loop_b >= last && last >= first )
        e = loop_b + 1;   /* (a switch closing a for (;;)'s body: above) */
      if ( e > last && !ends && !inv_rules_off("statement_switch_tail_end") )
      {
        /* (the nearest break a tail: opt_tail merged the cases' last statements into the last case's own, before the
           break block, the cases jumping into it; it falls through no branch into a farther break, statement's
           break_block (the block after the body), the end (traced: the original compiler trace
           analysis/phase12/traces/switch-tail-v1.txt: case 5's `strl = strlen (Tstr); example_symbol (...)` a BRA into
           case 12's; the recorded example); no case starts in the tail; switch statement_switch_tail_end) */
        int far = 0, s2;
        while ( far >= 0 )
        {
          /* (the next break past e: a case's closing jump, or the default's target, `default: break;`; a chain of tails, each
             falling into the next, to the end) */
          for ( far = dd > e && dd <= n ? dd : -1, q = 0; q < sw[i].cases; ++q )
            if ( sw[i].case_place[q] == -1 && (c = sw[i].case_statement[q]) > first && in->successors[2 * (c - 1)] < 0
                 && (x = in->successors[2 * (c - 1) + 1]) > e )
              far = far < 0 || x < far ? x : far;
          for ( s2 = e; far > e && s2 < far && in->successors[2 * s2] == s2 + 1 && in->successors[2 * s2 + 1] < 0; ++s2 )
            for ( q = 0; q < sw[i].cases; ++q )
              if ( sw[i].case_statement[q] == s2 )
                far = -1;   /* (a case's block: no tail) */
          for ( q = 0; far > e && q < n; ++q )
            if ( in->successors[2 * q] >= 0 && in->successors[2 * q + 1] >= e && in->successors[2 * q + 1] < far )
              far = -1;   /* (a conditional branch into it: fold_branches' `if (c) goto` the tail, which opt_tail's inverse
                             takes no copy back into; the nearer end kept) */
          if ( far <= e || s2 != far )
            break;
          e = far;
        }
        if ( dd > e && dd <= n && place[dd] == place[e] )
          dd = e;   /* (the default's jump to the same place, past an empty statement: the end's) */
      }
      if ( e < 0 || ends )
        e = dd > last ? dd : ends ? n : -1;   /* (no break: the default's jump, after every case, the end's; the exit's for a switch ending
                                      the function, its jumps to a tail the cases share (opt_tail's) gotos inside it) */
      if ( attempt == 1 && e >= 0 && e <= n && dd <= n && place[dd] == place[e] )
        dd = e;
      /* (a default jumping out of the body elsewhere than its end (back to a loop's head, past the end): its case the body's
         first, `default: goto` there, a block of one jump the dispatch's own reaches through (opt_fold's mask 0x400: a
         switch's target an empty jump block, the chain's end), as the goto form's switch line has it; switch
         statement_switch_default_jump) */
      sw[i].default_jump = -1;
      if ( e > last && e <= n && (dd < first || dd > e) && dd != e && !inv_rules_off("statement_switch_default_jump") )
        sw[i].default_jump = dd, dd = e;   /* (no default case in the body: its line the jump) */
      if ( first >= n || last < first || e <= last || e > n || (e == n && !ends) || dd < first || dd > e )
        continue;
      if ( !stt_switch_closed(in, &sw[i], first, e, attempt, at_block, &tlo, &thi, &tback) )
      {
        /* (a switch the dispatch's default and its cases' breaks leave by the function's end, the body not closed up to
           it: the breaks and the default's jump threaded through an enclosing join to the exit (opt_fold's jump to a
           jump, as statement_switch_default_jump's), the switch inside that construct; its body up to the statement
           after its last case's block, which falls into none, `default: return;` and each break its return (traced:
           the original compiler trace analysis/phase12/traces/switch-exit-cases-v1.txt;
           the recorded example; switch statement_switch_exit_cases)) */
        int s3 = last;
        if ( attempt || !exit_end || !ends || e != n || inv_rules_off("statement_switch_exit_cases") )
          continue;
        while ( s3 + 1 < n && in->successors[2 * s3] == s3 + 1 )
          ++s3;
        e = s3 + 1, sw[i].default_jump = n, dd = e;
        if ( e <= last || e >= n || !stt_switch_closed(in, &sw[i], first, e, attempt, at_block, &tlo, &thi, &tback) )
          continue;
      }
      sw[i].end = e, sw[i].default_statement = dd, ++count;
    }
  }
  free(sorted), free(lo), free(lo2), free(hi), free(target), free(tlo.v), free(thi.v), free(tback.v), free(place), free(at_block);
  return count;
}

/* statement's constructs at the lines and their joins, where a jump out of a construct goes with no goto: an if's (its
   join, or its else's), a do's, a while's or a for (;;)'s break and continue, a switch's end and its dispatch's cases.
   Each join by its place (inv_statement_places: an empty statement's the next's) with the statements lo .. hi of the construct
   whose jumps reach it so, sorted by place then lo (*out, malloc'ed, the caller frees it).  The constructs as
   inv_statement_while_generate, _if_generate (no chains) and, at the dispatches inv_emit_switch_generate reads,
   _switch_generate find them.  The count, -1 no memory. */
/* (the joins by place, then lo.  O(1)) */
static int by_join(const void *a, const void *b)
{
  const InvStatementJoin *x = a, *y = b;
  return x->place != y->place ? (x->place > y->place) - (x->place < y->place) : (x->lo > y->lo) - (x->lo < y->lo);
}
/* (a loop or a switch for its breaks and continues: its statements lo .. hi, where a break goes (brk), a continue (cont,
   -1 a switch's: none)) */
typedef struct { int lo, hi, brk, cont; } SttScope;
/* (qsort's order of the scopes: by first statement, the wider first (the outer one).  O(1)) */
static int by_scope(const void *a, const void *b)
{
  const SttScope *x = a, *y = b;
  return x->lo != y->lo ? (x->lo > y->lo) - (x->lo < y->lo) : (x->hi < y->hi) - (x->hi > y->hi);
}
/* (the scopes' joins as the printing reads them (p12_core's print_jump): a jump to a scope's break place a break only
   from a statement whose innermost loop or switch it is, to a loop's continue place a continue only from one whose
   innermost loop it is (a switch's body passes continues on); a jump from inside an inner loop to the outer loop's head
   or end a goto (the recorded example's dispatch arms inside the loop at L27EA0 jumping to the key loop's head L27E80).
   Each run of statements with the same innermost scope a join; switch statement_joins_innermost (off: each scope
   all its statements).  O(statements + scopes log scopes) time, O(statements + scopes) memory) */
static int stt_scope_joins(const int *place, int n, SttScope *scope, int m, InvStatementJoin *join)
{
  int s, k = 0, i = 0, top = 0, ltop = 0, b, c, run_b = 0, run_c = 0, prev_b = -1, prev_c = -1;
  int *stack = malloc(sizeof(int) * ((unsigned int)m + 1)), *loops = malloc(sizeof(int) * ((unsigned int)m + 1));
#define SJOIN(at, a, z) (join[k].place = place[at], join[k].lo = (a), join[k++].hi = (z))
  if ( !stack || !loops || inv_rules_off("statement_joins_innermost") )
  {
    for ( i = 0; i < m; ++i )
    {
      SJOIN(scope[i].brk, scope[i].lo, scope[i].hi);
      if ( scope[i].cont >= 0 )
        SJOIN(scope[i].cont, scope[i].lo, scope[i].hi);
    }
    return free(stack), free(loops), k;
  }
  qsort(scope, (unsigned int)m, sizeof(SttScope), by_scope);
  for ( s = 0; s <= n; ++s )
  {
    while ( top > 0 && scope[stack[top - 1]].hi < s )
      ltop -= ltop > 0 && loops[ltop - 1] == stack[top - 1], --top;
    for ( ; s < n && i < m && scope[i].lo == s; ++i )
      if ( scope[i].hi >= s && (stack[top++] = i, scope[i].cont >= 0) )
        loops[ltop++] = i;   /* (the outer first: the inner on top) */
    b = s < n && top > 0 ? stack[top - 1] : -1, c = s < n && ltop > 0 ? loops[ltop - 1] : -1;
    if ( b != prev_b )
    {
      if ( prev_b >= 0 )
        SJOIN(scope[prev_b].brk, run_b, s - 1);
      prev_b = b, run_b = s;
    }
    if ( c != prev_c )
    {
      if ( prev_c >= 0 )
        SJOIN(scope[prev_c].cont, run_c, s - 1);
      prev_c = c, run_c = s;
    }
  }
#undef SJOIN
  free(stack), free(loops);
  return k;
}
/* (the joins above.  O(statements log statements + lines + cases) time, O(statements + cases) memory) */
static unsigned int stt_input_key(const InvOwnerInput *in);
static unsigned int stt_switch_key;
static int stt_switch_n = -1, stt_switch_count, stt_switch_found;
static InvStatementSwitch *stt_switch_cache;   /* (the last input's switches, inv_statement_joins': its key, count, found) */
int inv_statement_joins(const InvOwnerInput *in, const char (*labels)[64], InvStatementJoin **out)
{
  enum { SWITCHES = 16 };
  int n = in->statements, s, q, c = -1, m = 0, w = 0, k = 0, cached = 0;
  unsigned int input_key;
  const unsigned char *lp;
  int *loop_test = calloc((unsigned int)n + 1, sizeof(int)), *if_join = calloc((unsigned int)n + 1, sizeof(int));
  int *else_join = calloc((unsigned int)n + 1, sizeof(int)), *do_head = calloc((unsigned int)n + 1, sizeof(int));
  int *ever_head = calloc((unsigned int)n + 1, sizeof(int)), *place = calloc((unsigned int)n + 1, sizeof(int));
  InvStatementJoin *join = malloc(sizeof(InvStatementJoin) * (6u * (unsigned int)n + 2u * SWITCHES * INV_SWITCH_CASES + 2u * SWITCHES + 8u));
  SttScope *scope = malloc(sizeof(SttScope) * (3u * (unsigned int)n + SWITCHES + 1u));
  int scopes = 0;
  InvSwitchGen *gen = malloc(sizeof(InvSwitchGen));
  InvStatementSwitch *sw = malloc(sizeof(InvStatementSwitch) * SWITCHES);
  SttLoopLabel *sorted = calloc((unsigned int)n + 1, sizeof(SttLoopLabel)), key, *hit;
  *out = 0;
  if ( !loop_test || !if_join || !else_join || !do_head || !ever_head || !place || !join || !gen || !sw || !sorted || !scope )
    return free(loop_test), free(if_join), free(else_join), free(do_head), free(ever_head), free(place), free(join), free(gen), free(sw),
           free(sorted), free(scope), -1;
  inv_statement_places(in, place);
  for ( s = 0; s < n; ++s )
    if ( labels[s][0] )
      sorted[m].label = labels[s], sorted[m++].statement = s;
  qsort(sorted, (unsigned int)m, sizeof(SttLoopLabel), by_loop_label);
  inv_statement_while_generate(in, labels, loop_test);
  inv_statement_if_generate(in, labels, loop_test, 0, if_join, else_join, do_head, 0, ever_head);
#define JOIN(at, a, b) (join[k].place = place[at], join[k].lo = (a), join[k++].hi = (b))
  for ( s = 0; s < n; ++s )
  {
    if ( if_join[s] >= 0 )
      JOIN(else_join[s] >= 0 ? else_join[s] : if_join[s], s, (else_join[s] >= 0 ? else_join[s] : if_join[s]) - 1);
    if ( do_head[s] >= 0 )
      scope[scopes].lo = do_head[s], scope[scopes].hi = s, scope[scopes].brk = s + 1, scope[scopes++].cont = s;
    if ( ever_head[s] >= 0 )
      scope[scopes].lo = ever_head[s], scope[scopes].hi = s, scope[scopes].brk = s + 1,
      scope[scopes++].cont = loop_test[ever_head[s]] >= 0 ? loop_test[ever_head[s]] : ever_head[s];
    if ( loop_test[s] >= 0 && loop_test[s] < n )
    {
      int tk = inv_statement_while_test_last(in, s + 1, loop_test[s]);
      tk = tk < loop_test[s] ? loop_test[s] : tk;   /* (a chain's last test: the exit after it) */
      scope[scopes].lo = s, scope[scopes].hi = tk, scope[scopes].brk = tk + 1, scope[scopes++].cont = loop_test[s];
    }
  }
  for ( input_key = stt_input_key(in), s = 0; s < n; ++s )
    for ( lp = (const unsigned char *)labels[s]; *lp; ++lp )
      input_key = (input_key ^ *lp) * 16777619u;   /* (the labels too: the dispatches' case labels name statements) */
  if ( input_key == stt_switch_key && n == stt_switch_n && stt_switch_cache )
    w = stt_switch_count, c = stt_switch_found, cached = 1, memcpy(sw, stt_switch_cache, sizeof(InvStatementSwitch) * (unsigned int)w);
  for ( q = 0; q < n && w < SWITCHES && !cached; ++q )
    if ( inv_emit_switch_generate(in, labels, q, gen) > 0 && gen->cases <= INV_SWITCH_CASES )
    {
      sw[w].s = q, sw[w].k = gen->statements, sw[w].cases = gen->cases;
      for ( c = 0; c < gen->cases; ++c )
        key.label = gen->case_[c].label, hit = key.label[0] ? bsearch(&key, sorted, (unsigned int)m, sizeof(SttLoopLabel), by_loop_label) : 0,
        sw[w].case_statement[c] = key.label[0] ? (hit ? hit->statement : -1) : q + gen->statements;
      key.label = gen->default_label, hit = key.label[0] ? bsearch(&key, sorted, (unsigned int)m, sizeof(SttLoopLabel), by_loop_label) : 0;
      sw[w].default_statement = hit ? hit->statement : key.label[0] ? -2 : -1;
      q += gen->statements - 1, ++w;
    }
  if ( !cached && (c = w ? inv_statement_switch_generate(in, labels, sw, w) : 0) >= 0
       && (stt_switch_cache || (stt_switch_cache = malloc(sizeof(InvStatementSwitch) * SWITCHES))) )
    stt_switch_key = input_key, stt_switch_n = n, stt_switch_count = w, stt_switch_found = c,
    memcpy(stt_switch_cache, sw, sizeof(InvStatementSwitch) * (unsigned int)w);   /* (the switches of this input: the
                                                       dispatches and their bodies depend on its lines alone) */
  for ( q = 0; c > 0 && q < w; ++q )
    if ( sw[q].end >= 0 )
    {
      scope[scopes].lo = sw[q].s, scope[scopes].hi = sw[q].end - 1, scope[scopes].brk = sw[q].end, scope[scopes++].cont = -1;
      for ( s = 0; s < sw[q].cases; ++s )
        if ( sw[q].case_statement[s] >= 0 )
          JOIN(sw[q].case_statement[s], sw[q].s, sw[q].body - 1);
    }
#undef JOIN
  k += stt_scope_joins(place, n, scope, scopes, join + k);
  qsort(join, (unsigned int)k, sizeof(InvStatementJoin), by_join);
  free(loop_test), free(if_join), free(else_join), free(do_head), free(ever_head), free(place), free(gen), free(sw), free(sorted), free(scope);
  *out = join;
  return k;
}

/* (bsearch's order of the joins by place alone.  O(1)) */
static int by_join_place(const void *a, const void *b)
{
  int x = ((const InvStatementJoin *)a)->place, y = ((const InvStatementJoin *)b)->place;
  return (x > y) - (x < y);
}

/* the jumps and conditional branches of in no construct makes: each statement's branch to a statement outside the joins
   (inv_statement_joins) its construct reaches, the exit none (a return); jumps: the jumps alone (a statement not falling
   on).  -1 no memory.  O(statements log statements + lines + cases) */
static int stt_gotos(const InvOwnerInput *in, const char (*labels)[64], int jumps)
{
  InvStatementJoin *join = 0, key, *hit;
  int s, to, count = 0, joins = inv_statement_joins(in, labels, &join), *place = malloc(sizeof(int) * ((unsigned int)in->statements + 1));
  if ( joins < 0 || !place )
    return free(join), free(place), -1;
  inv_statement_places(in, place);
  for ( s = 0; s < in->statements; ++s )
  {
    if ( (to = in->successors[2 * s + 1]) < 0 || (jumps && in->successors[2 * s] >= 0) )
      continue;
    key.place = place[to], key.lo = -1;
    for ( hit = joins > 0 ? bsearch(&key, join, (unsigned int)joins, sizeof(InvStatementJoin), by_join_place) : 0; hit && hit > join && hit[-1].place == key.place; --hit )
      ;
    for ( ; hit && hit < join + joins && hit->place == key.place && !(hit->lo <= s && s <= hit->hi); ++hit )
      ;
    count += !(hit && hit < join + joins && hit->place == key.place);
  }
  free(join), free(place);
  return count;
}
/* (inv_statement_gotos below: the jumps and conditional branches.  O(as stt_gotos)) */
int inv_statement_gotos(const InvOwnerInput *in, const char (*labels)[64])
{
  return stt_gotos(in, labels, 0);
}
/* the jumps alone of inv_statement_gotos: an if / else's branch into its else part is no join's (inv_statement_joins
   records the join after the else), so a reading turning an if / else into an if hides it, and opt_tail's copies of a
   chain move jumps alone (0047d3a0_opt_tail.inv.c's tail_chain_copies; synthetic-chain-tail.i's inner `temp` chain:
   its arms' copies of the join's example_symbol (29, 221, ...) turned its nine if / elses into ifs, nine branches fewer, no
   jump fewer).  -1 no memory.  O(as stt_gotos) */
int inv_statement_jump_gotos(const InvOwnerInput *in, const char (*labels)[64])
{
  return stt_gotos(in, labels, 1);
}

/* (an input's key for the choices' cache: FNV-1a over its statements' lines and flow.  O(lines + statements)) */
static unsigned int stt_input_key(const InvOwnerInput *in)
{
  unsigned int h = 2166136261u;
  int k;
  const unsigned char *p;
  for ( k = 0; k < 2 * in->statements; ++k )
    h = (h ^ (unsigned int)in->successors[k]) * 16777619u;
  for ( k = 0; k <= in->statements; ++k )
    h = (h ^ (unsigned int)in->first[k]) * 16777619u;
  for ( k = 0; k < in->lines; ++k )
    for ( p = (const unsigned char *)in->line[k]; *p; ++p )
      h = (h ^ *p) * 16777619u;
  return h;
}

/* the variable an assignment's left side names (its leaf below indirections and conversions: a variable's, a register's, a
   symbol's)
   read by a tree.  O(nodes) */
static int stt_leaf(const InvTree *t, int k)
{
  while ( k >= 0 && (t->node[k].opcode == OP_INDIRECT || t->node[k].opcode == OP_CONVERT) )
    k = t->node[k].left;
  return k >= 0 && (t->node[k].opcode == OP_VARIABLE || t->node[k].opcode == OP_REG || t->node[k].opcode == OP_SYMBOL) ? k : -1;
}
/* (a tree naming that leaf.  O(nodes)) */
static int stt_reads(const InvTree *t, const InvTree *a, int leaf)
{
  int k;
  for ( k = 0; k < t->count; ++k )
    if ( t->node[k].opcode == a->node[leaf].opcode && t->node[k].value == a->node[leaf].value && t->node[k].value2 == a->node[leaf].value2 )
      return 1;
  return 0;
}

/* The generating direction: statement 00411a57's for at the lines.  statement parses `for (init; cond; step) body`: init
   an expression statement at the for's label (SDS debug records's `.mark` of the for's line), the block before the body jumping to
   the test (the condition's copy, ccm1q_set_node_record), the body, the continue block (continue_block, its label
   place_new_label(71), the step add_statement_expression(increment)), then the test branching back (statement.c 700-880,
   traced: the original compiler trace analysis/phase12/traces/for-loops-v1.txt: the code a while's with the
   step last in its body).  The step's and the test's `.S` records carry the for's line, which SDS debug records already has at
   the init: the linker keeps each line's first address, so a for's test has no mark while a while's has its own (the
   while's line first at the test, its entry jump recorded at none).  A while (inv_statement_while_generate: its entry
   u, its test t) whose test has no mark and whose entry has one is a for: its init u's statements, its step the body's
   last statement p whole when p is the continue block (a branch's target past the body's first statement, no mark),
   else p's last expression where it assigns a variable the condition reads, p with no mark (the body on the for's line:
   its statements and the step one block) or with more expressions than it (last[p], condition[t]: the trees,
   expressions[p] their count: the step's mark the for's line, gone; p's one expression with p's mark its own line's, a
   body statement).  for_init[t] = u, for_step[t] = p or -1, step_whole[t] p's statements all (1) or its last
   expression (0); a do's shape (below) the same at its test; the count (switch statement_for).  O(statements x nodes) */
int inv_statement_for_generate(const InvOwnerInput *in, const char (*labels)[64], const int *loop_test, const int *do_head, const InvTree *const *last,
                               const InvTree *const *condition, const int *expressions, int *for_init, int *for_step, char *step_whole)
{
  int n = in->statements, u, t, p, count = 0, leaf, s, h;
  for ( t = 0; t < n; ++t )
    for_init[t] = for_step[t] = -1, step_whole[t] = 0;
  for ( u = 0; in->source_line && loop_test && u < n && !inv_rules_off("statement_for"); ++u )
  {
    if ( (t = loop_test[u]) < 0 || t >= n || in->source_line[t] >= 0 || in->source_line[u] < 0 )
      continue;   /* (a while: its test's own mark) */
    for_init[t] = u, ++count;
    if ( (p = t - 1) <= u )
      continue;
    if ( labels && labels[p][0] && p > u + 1 && in->source_line[p] < 0 )
      for_step[t] = p, step_whole[t] = 1;   /* (the continue block: a branch's target, the step whole) */
    else if ( last && condition && expressions && (in->source_line[p] < 0 || expressions[p] >= 2) && last[p] && condition[t] && last[p]->root >= 0 && last[p]->node[last[p]->root].opcode >= OP_ASSIGN
              && last[p]->node[last[p]->root].opcode <= OP_OR_ASSIGN && last[p]->node[last[p]->root].opcode != OP_CALL_VALUE
              && last[p]->node[last[p]->root].opcode != OP_TEST_VALUE && last[p]->node[last[p]->root].opcode != OP_BIT_TEST
              && (leaf = stt_leaf(last[p], last[p]->node[last[p]->root].left)) >= 0 && stt_reads(condition[t], last[p], leaf) )
      for_step[t] = p, step_whole[t] = 0;
  }
  /* (a for whose first test the init folds, a constant bound: no entry jump, a do's shape (traced: f2 / w2) -- the test and
     the step have the for's line, gone, so the condition shares the body's last statement with the step before it, while
     a do's `while (c);` line starts its own; a do (inv_statement_if_generate's do_head: its head h, its test s) whose
     statement s holds an expression before its condition assigning a variable the condition reads, h - 1's last
     expression a constant assigned to it: for_init[s] = h - 1 (its last expression), for_step[s] = s (its last
     expression); switch statement_for_do.  A do written with its step and its `while (c);` on its body's last line has
     the same statements (SDS debug records keeps each line's first address): the code is one, the for read) */
  for ( s = 0; do_head && last && condition && expressions && s < n && !inv_rules_off("statement_for") && !inv_rules_off("statement_for_do"); ++s )
  {
    const InvTree *init;
    int il;
    if ( (h = do_head[s]) < 1 || !last[s] || !condition[s] || expressions[s] < 1 || last[s]->root < 0
         || last[s]->node[last[s]->root].opcode < OP_ADD_ASSIGN || last[s]->node[last[s]->root].opcode > OP_SUB_ASSIGN
         || (leaf = stt_leaf(last[s], last[s]->node[last[s]->root].left)) < 0 || !stt_reads(condition[s], last[s], leaf)
         || !(init = last[h - 1]) || init->root < 0 || init->node[init->root].opcode != OP_ASSIGN || init->node[init->root].right < 0
         || init->node[init->node[init->root].right].opcode != OP_CONST || (il = stt_leaf(init, init->node[init->root].left)) < 0
         || init->node[il].opcode != last[s]->node[leaf].opcode || init->node[il].value != last[s]->node[leaf].value
         || init->node[il].value2 != last[s]->node[leaf].value2 )
      continue;
    for_init[s] = h - 1, for_step[s] = s, step_whole[s] = 0, ++count;
  }
  return count;
}

