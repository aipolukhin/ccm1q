/* fold_branches (00441788) and its rule passes opt_fold (00441ae0) as a model on a
   function's flow (the inverse is built on it), from their code:

   fold_branches(first, a2, a3): until opt_tail changes nothing: number_blocks (each
   block's index, flags 0x40200 cleared, mark_reachable from the first block and from
   each block flagged 0x20: 0x200 reachable); opt_fold with the masks 0x2001 (unless a2,
   opt_2d set), 0x1000, 0x632; unless a2, for each block ending in a jump: its jump
   labels (+0x2c) to the head of its target (bb_aire) and its user labels (class 20)
   with no code after them moved to the target's head; opt_fold 0x1f9ce; opt_tail when
   a3.  At the end rebuild_items (a removed action 29 a nop 20).

   opt_fold(first, mask): passes over the blocks until no rule applies.  A block with an
   exit, a next block and (mask 0x4001) no way in (not reachable, or reachable without
   fall-in 2 or 0x20 flags and without predecessors but its own jump) is unreachable:
   an empty jump block's labels go to its target (move_labels), an empty fall block's
   user labels are dropped (0040a964, mask 1), its jump labels to its target (mask 1),
   the predecessor counts it gave are taken back, a switch's table label added, its code
   removed and its exit 0 (0040a83e).  Any other block, by the mask's bits:
     2 a fall-through into a next block with no predecessors and no 0x20: the two merged;
     4 a condition whose next block is an empty jump (no predecessors) falling into the
       condition's target: the condition negated (make_logical_not), its target the
       jump's, the jump's labels to that target, the jump block a fall-through;
     8/0x10 a condition's/jump's target an empty fall block: the target the end of the
       empty chain (00442d64: the chain's labels moved to the end, its jumps retargeted);
     0x20 a switch's default and cases likewise;  0x40 a jump to the next block a
       fall-through;  0x80 a condition whose target is the next block: its effects as an
       expression, a fall-through;  0x100/0x200 a condition's/jump's target an empty jump
       block: the chain's end;  0x400 a switch likewise;  0x800 a jump over an empty jump
       to the same target: a fall-through;  0x1000 a condition over an empty jump to its
       target: its effects, a fall-through;  0x8000 a constant condition: a jump or a
       fall-through;  0x10000 a loop entry (7) with a constant condition;  0x2000 an empty
       fall block with no predecessors (not the first): removed, its actions to the next
       block's head.
   move_labels(dest, src) (0040a65b): src's jump labels to dest's head one by one
   (bb_aire), then src's label actions, in order, to dest's head. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl constant_condition(int tree, char *truth) __asm__("FUN_00421e60");
extern int __cdecl contains_conditional(int tree) __asm__("FUN_00420dfa");
int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");

#define FB_BLOCKS INV_FLOW_BLOCKS
#define FB_ITEMS (INV_FLOW_ITEMS + 2048)

typedef struct
{
  int kind, value, ident, next, prev;
} FItem;

typedef struct
{
  int next, flags, preds, head, tail, exit, target, tree, negated, lnot;
  int jl[INV_JUMP_LABELS], njl;
  int case_first, cases, removed;
  int number;                /* opt_tail's block number (+0x38), 0 a block it made */
} FBlock;

typedef struct
{
  int first, nblocks, nitems;
  FBlock b[FB_BLOCKS];
  FItem it[FB_ITEMS];
  int case_value[INV_FLOW_CASES], case_block[INV_FLOW_CASES], ncases;
  int rules[32];
} Fold;

static Fold fold;

static int fb_has_code(Fold *f, int b)
{
  int i;
  for ( i = f->b[b].head; i >= 0; i = f->it[i].next )
  {
    int k = f->it[i].kind == INV_IT_EXPR ? 1 : f->it[i].kind == INV_IT_ACTION ? f->it[i].value : 5;
    if ( (k >= 1 && k <= 4) || k == 0x15 )
      return 1;
  }
  return 0;
}

static void fb_recount_code(Fold *f, int b)
{
  if ( fb_has_code(f, b) )
    f->b[b].flags |= 0x10;
  else
    f->b[b].flags &= ~0x10;
}

static int ends_in_jump(Fold *f, int b)
{
  return f->b[b].exit == 2 || f->b[b].exit == 7;
}

static int is_empty(Fold *f, int b)
{
  return !(f->b[b].flags & 0x10);
}

static int empty_jump(Fold *f, int b)
{
  return b >= 0 && is_empty(f, b) && ends_in_jump(f, b);
}

static int empty_fall(Fold *f, int b)
{
  return b >= 0 && is_empty(f, b) && (f->b[b].exit == 1 || f->b[b].exit == 0);
}

static void add_preds(Fold *f, int b, int n)
{
  if ( b >= 0 )
    f->b[b].preds += n;
}

static void set_target(Fold *f, int b, int t)
{
  if ( b >= 0 )
  {
    f->b[b].target = t;
    add_preds(f, t, 1);
  }
}

/* an item at a block's head / tail */
static void item_unlink(Fold *f, int b, int i)
{
  FItem *x = &f->it[i];
  if ( x->prev >= 0 )
    f->it[x->prev].next = x->next;
  else
    f->b[b].head = x->next;
  if ( x->next >= 0 )
    f->it[x->next].prev = x->prev;
  else
    f->b[b].tail = x->prev;
  x->next = x->prev = -1;
}

static void item_push_head(Fold *f, int b, int i)
{
  FItem *x = &f->it[i];
  x->prev = -1;
  x->next = f->b[b].head;
  if ( f->b[b].head >= 0 )
    f->it[f->b[b].head].prev = i;
  else
    f->b[b].tail = i;
  f->b[b].head = i;
}

static int item_new(Fold *f, int kind, int value, int ident)
{
  if ( f->nitems >= FB_ITEMS )
    return -1;
  f->it[f->nitems].kind = kind, f->it[f->nitems].value = value, f->it[f->nitems].ident = ident;
  f->it[f->nitems].next = f->it[f->nitems].prev = -1;
  return f->nitems++;
}

static void item_append(Fold *f, int b, int i)
{
  FItem *x = &f->it[i];
  x->next = -1;
  x->prev = f->b[b].tail;
  if ( f->b[b].tail >= 0 )
    f->it[f->b[b].tail].next = i;
  else
    f->b[b].head = i;
  f->b[b].tail = i;
}

/* bb_aire: a jump's labels to the head of `dest` one by one */
static void bb_aire(Fold *f, int dest, int src)
{
  int k;
  if ( !ends_in_jump(f, src) || !f->b[src].njl || dest < 0 )
    return;
  for ( k = 0; k < f->b[src].njl; ++k )
  {
    int i = item_new(f, INV_IT_LABEL, 80, f->b[src].jl[k]);
    if ( i >= 0 )
      item_push_head(f, dest, i);
  }
  f->b[src].njl = 0;
}

/* 0040a65b: src's jump labels and label actions to dest's head (user labels dropped
   with `drop_user`) */
static void move_labels(Fold *f, int dest, int src, int drop_user)
{
  int group[4096], n = 0, i, next, k;
  if ( dest < 0 || dest == src )
    return;
  bb_aire(f, dest, src);
  for ( i = f->b[src].head; i >= 0; i = next )
  {
    next = f->it[i].next;
    if ( f->it[i].kind != INV_IT_LABEL )
      continue;
    item_unlink(f, src, i);
    if ( drop_user && f->it[i].value == 20 )
      continue;
    if ( n < 4096 )
      group[n++] = i;
  }
  for ( k = n - 1; k >= 0; --k )
    item_push_head(f, dest, group[k]);
}

/* 00442d64: the end of an empty chain from b, its labels and jumps moved there */
static int follow_chain(Fold *f, int a1)
{
  int v2 = a1, v4, v3, moved;
  do
  {
    moved = 0;
    if ( empty_fall(f, v2) && f->b[v2].next >= 0 )
      f->b[v2].flags |= 0x100, v2 = f->b[v2].next, moved = 1;
    else if ( empty_jump(f, v2) )
      f->b[v2].flags |= 0x100, v2 = f->b[v2].target, moved = 1;
  }
  while ( moved && v2 >= 0 && !(f->b[v2].flags & 0x100) );
  v4 = v2;
  v3 = a1;
  add_preds(f, a1, -1);
  move_labels(f, v4, a1, 0);
  do
  {
    f->b[v3].flags &= ~0x100;
    if ( empty_fall(f, v3) && f->b[v3].next >= 0 )
    {
      v3 = f->b[v3].next;
      move_labels(f, v4, v3, 0);
    }
    else if ( empty_jump(f, v3) )
    {
      int v6 = f->b[v3].target;
      add_preds(f, v6, -1);
      set_target(f, v3, v4);
      v3 = v6;
      move_labels(f, v4, v6, 0);
    }
  }
  while ( v3 >= 0 && (f->b[v3].flags & 0x100) );
  return v4;
}

static void mark_reachable(Fold *f, int b)
{
  int k;
  while ( b >= 0 && !(f->b[b].flags & 0x200) )
  {
    f->b[b].flags |= 0x200;
    switch ( f->b[b].exit )
    {
      case 1:
        b = f->b[b].next;
        break;
      case 2:
      case 4:
      case 6:
      case 7:
        b = f->b[b].target;
        break;
      case 3:
        mark_reachable(f, f->b[b].next);
        b = f->b[b].target;
        break;
      case 5:
        mark_reachable(f, f->b[b].target);
        for ( k = 0; k < f->b[b].cases; ++k )
          mark_reachable(f, f->case_block[f->b[b].case_first + k]);
        return;
      default:
        return;
    }
  }
}

static void number_blocks(Fold *f)
{
  int b;
  for ( b = f->first; b >= 0; b = f->b[b].next )
    f->b[b].flags &= ~0x40200;
  mark_reachable(f, f->first);
  for ( b = f->first; b >= 0; b = f->b[b].next )
    if ( f->b[b].flags & 0x20 )
    {
      f->b[b].flags |= 0x40000;
      mark_reachable(f, b);
    }
}

static int falls_into(Fold *f, int b, int t)
{
  return f->b[b].next == t;
}

/* a condition's effects as an expression (rules 0x80, 0x1000): a new tree the model
   names by the condition's (negative) */
static void append_effects(Fold *f, int b)
{
  int i = item_new(f, INV_IT_EXPR, 1, -f->b[b].tree);
  if ( i >= 0 )
    item_append(f, b, i);
  f->b[b].flags |= 0x18;
}

static int opt_fold(Fold *f, unsigned int mask)
{
  int v34 = 0, v31 = 0, i, v25;
  do
  {
    v34 |= v31;
    v31 = 0;
    v25 = -1;
    for ( i = f->first; i >= 0; i = f->b[i].next )
    {
      FBlock *bi = &f->b[i];
      int guard = (mask & 0x4001) == 0 || !bi->exit || bi->next < 0
                  || ((bi->flags & 0x200) && ((bi->flags & 0x22) || (bi->preds && (bi->preds != 1 || !ends_in_jump(f, i) || bi->target != i))));
      if ( guard )
      {
        int v33, v32;
        if ( (mask & 2) && !(bi->flags & 0x20) && bi->exit == 1 && (v33 = bi->next) >= 0 && !f->b[v33].preds && !(f->b[v33].flags & 0x20) )
        {
          FBlock *b33 = &f->b[v33];
          int k;
          bi->flags |= b33->flags & ~2;
          bi->next = b33->next;
          bi->exit = b33->exit, bi->target = b33->target, bi->tree = b33->tree, bi->negated = b33->negated, bi->lnot = b33->lnot;
          bi->njl = b33->njl;
          for ( k = 0; k < b33->njl; ++k )
            bi->jl[k] = b33->jl[k];
          bi->case_first = b33->case_first, bi->cases = b33->cases;
          if ( b33->head >= 0 )
          {
            if ( bi->tail >= 0 )
              f->it[bi->tail].next = b33->head, f->it[b33->head].prev = bi->tail;
            else
              bi->head = b33->head;
            bi->tail = b33->tail;
          }
          b33->removed = 1;
          ++v31, ++f->rules[1];
        }
        if ( (mask & 4) && bi->exit == 3 && (v33 = bi->next) >= 0 && !f->b[v33].preds && empty_jump(f, v33) && falls_into(f, v33, bi->target) )
        {
          v32 = bi->target;
          /* make_logical_not: an LNOT root flipped in place, else a new node */
          if ( bi->lnot >= 0 )
            bi->lnot ^= 1;
          else
            bi->negated ^= 1;
          bi->target = f->b[v33].target;
          move_labels(f, f->b[v33].target, v33, 0);
          f->b[v33].exit = 1;
          f->b[v32].flags |= 2;
          add_preds(f, v32, -1);
          ++v31, ++f->rules[2];
        }
        if ( (((mask & 8) && bi->exit == 3) || ((mask & 0x10) && ends_in_jump(f, i))) && (v33 = bi->target) >= 0 && empty_fall(f, v33) && f->b[v33].next >= 0 )
        {
          set_target(f, i, follow_chain(f, v33));
          ++v31, ++f->rules[3];
        }
        if ( (mask & 0x20) && bi->exit == 5 )
        {
          int k;
          v33 = bi->target;
          if ( empty_fall(f, v33) && f->b[v33].next >= 0 )
            set_target(f, i, follow_chain(f, v33)), ++v31, ++f->rules[5];
          for ( k = 0; k < bi->cases; ++k )
          {
            int e = f->case_block[bi->case_first + k];
            if ( empty_fall(f, e) && f->b[e].next >= 0 )
            {
              int t = follow_chain(f, e);
              f->case_block[bi->case_first + k] = t;
              add_preds(f, t, 1);
              ++v31, ++f->rules[5];
            }
          }
        }
        if ( (mask & 0x40) && ends_in_jump(f, i) && falls_into(f, i, bi->target) )
        {
          bi->exit = 1;
          v33 = bi->target;
          f->b[v33].flags |= 2;
          add_preds(f, v33, -1);
          ++v31, ++f->rules[6];
        }
        if ( (mask & 0x80) && bi->exit == 3 && falls_into(f, i, bi->target) && !(bi->tree > 0 && contains_conditional(bi->tree)) )
        {
          append_effects(f, i);
          bi->exit = 1;
          v33 = bi->target;
          f->b[v33].flags |= 2;
          add_preds(f, v33, -1);
          ++v31, ++f->rules[7];
        }
        if ( (((mask & 0x100) && bi->exit == 3) || ((mask & 0x200) && ends_in_jump(f, i))) && (v33 = bi->target) != i && v33 >= 0
             && empty_jump(f, v33) && f->b[v33].target != v33 )
        {
          set_target(f, i, follow_chain(f, v33));
          ++v31, ++f->rules[8];
        }
        if ( (mask & 0x400) && bi->exit == 5 )
        {
          int k;
          v33 = bi->target;
          if ( empty_jump(f, v33) && f->b[v33].target != v33 )
            set_target(f, i, follow_chain(f, v33)), ++v31, ++f->rules[10];
          for ( k = 0; k < bi->cases; ++k )
          {
            int e = f->case_block[bi->case_first + k];
            if ( empty_jump(f, e) && f->b[e].target != e )
            {
              int t = follow_chain(f, e);
              f->case_block[bi->case_first + k] = t;
              add_preds(f, t, 1);
              ++v31, ++f->rules[10];
            }
          }
        }
        if ( (mask & 0x800) && ends_in_jump(f, i) && (v33 = bi->next) >= 0 && empty_jump(f, v33) && f->b[v33].preds && f->b[v33].target == bi->target )
        {
          bi->exit = 1;
          f->b[v33].flags |= 2;
          add_preds(f, f->b[v33].target, -1);
          ++v31, ++f->rules[11];
        }
        if ( (mask & 0x1000) && bi->exit == 3 && (v33 = bi->next) >= 0 && empty_jump(f, v33) && f->b[v33].target == bi->target
             && !(bi->tree > 0 && contains_conditional(bi->tree)) )
        {
          append_effects(f, i);
          bi->exit = 1;
          f->b[v33].flags |= 2;
          add_preds(f, f->b[v33].target, -1);
          ++v31, ++f->rules[12];
        }
        {
          char truth[4];
          if ( (mask & 0x8000) && bi->exit == 3 && bi->tree > 0 && constant_condition(bi->tree, truth) )
          {
            if ( (truth[0] != 0) != bi->negated )
            {
              bi->exit = 2;
              if ( bi->next >= 0 )
                f->b[bi->next].flags &= ~2;
            }
            else
            {
              bi->exit = 1;
              add_preds(f, bi->target, -1);
            }
            number_blocks(f);
            ++v31, ++f->rules[15];
          }
          if ( (mask & 0x10000) && bi->exit == 7 && bi->tree > 0 && constant_condition(bi->tree, truth) && (v33 = bi->next) >= 0
               && (v32 = bi->target) >= 0 && is_empty(f, v32) && f->b[v32].exit == 3 && f->b[v32].target == v33 )
          {
            if ( truth[0] )
            {
              bi->exit = 1;
              add_preds(f, bi->target, -1);
              f->b[v33].flags |= 2;
              number_blocks(f);
            }
            else
            {
              bi->exit = 2;
              set_target(f, i, f->b[v32].next);
              add_preds(f, v32, -1);
            }
            ++v31, ++f->rules[16];
          }
        }
        if ( (mask & 0x2000) && i != f->first && !(bi->flags & 0x30) && !bi->preds && bi->next >= 0 && (bi->exit == 1 || !bi->exit) )
        {
          int v13 = bi->next;
          f->b[v25].next = v13;
          f->b[v13].flags |= bi->flags & 2;
          if ( bi->head >= 0 )
          {
            /* i's actions before v13's */
            f->it[bi->tail].next = f->b[v13].head;
            if ( f->b[v13].head >= 0 )
              f->it[f->b[v13].head].prev = bi->tail;
            else
              f->b[v13].tail = bi->tail;
            f->b[v13].head = bi->head;
          }
          bi->removed = 1;
          ++v31, ++f->rules[13];
          i = v25;
        }
        v25 = i;
        continue;
      }
      /* unreachable */
      {
        int to58 = 0, to60 = 0, k;
        if ( empty_jump(f, i) && bi->target != i )
        {
          move_labels(f, bi->target, i, mask & 1);
          to60 = 1;
        }
        else if ( is_empty(f, i) && bi->exit == 1 )
          to58 = 1;
        if ( !to60 )
        {
          if ( mask & 1 )
          {
            /* 0040a964: the user labels dropped */
            int it, next;
            for ( it = bi->head; it >= 0; it = next )
            {
              next = f->it[it].next;
              if ( f->it[it].kind == INV_IT_LABEL && f->it[it].value == 20 )
                item_unlink(f, i, it);
            }
          }
          (void)to58;
        }
        if ( mask & 1 )
          bb_aire(f, bi->target, i);
        switch ( bi->exit )
        {
          case 1:
            if ( bi->next >= 0 )
              f->b[bi->next].flags &= ~2;
            break;
          case 2:
          case 4:
          case 6:
          case 7:
            add_preds(f, bi->target, -1);
            break;
          case 3:
            add_preds(f, bi->target, -1);
            if ( bi->next >= 0 )
              f->b[bi->next].flags &= ~2;
            break;
          case 5:
            add_preds(f, bi->target, -1);
            for ( k = 0; k < bi->cases; ++k )
              add_preds(f, f->case_block[bi->case_first + k], -1);
            break;
          default:
            break;
        }
        /* 0040a83e: the code removed, no exit */
        if ( bi->flags & 0x10 )
        {
          int it, next;
          for ( it = bi->head; it >= 0; it = next )
          {
            next = f->it[it].next;
            if ( f->it[it].kind == INV_IT_EXPR
                 || (f->it[it].kind == INV_IT_ACTION && (f->it[it].value == 2 || f->it[it].value == 3 || (f->it[it].value >= 0x1a && f->it[it].value <= 0x1d))) )
              item_unlink(f, i, it);
          }
        }
        bi->exit = 0, bi->target = -1;
        fb_recount_code(f, i);
        ++v31, ++f->rules[0];
        v25 = i;
      }
    }
  }
  while ( v31 );
  return v34;
}

static int no_code_after(Fold *f, int i)
{
  for ( ; i >= 0; i = f->it[i].next )
    if ( f->it[i].kind == INV_IT_EXPR || (f->it[i].kind == INV_IT_ACTION && f->it[i].value >= 1 && f->it[i].value <= 4) )
      return 0;
  return 1;
}

/* ---------- opt_tail 0047d3a0 (cross jumping) ----------
   For each block with two or more predecessors (find_block_predecessors' lists, in block
   order): each predecessor ending in a fall-through, jump, return or exit 6 (not flagged
   0x10000) is paired with the later predecessor whose tail matches it longest
   (find_extent: the code actions from the end back, same_expression on their trees,
   labels and the like skipped; returns of the same tree count one; svstk pop/push
   pairs); the matches are grouped by their second block (the groups by descending
   number, a group by ascending count): per count the second block split at its match
   (split_tail: the tail a new block it falls into), and the first block's tail removed
   (its code; its labels to the new block's head), it jumping there (redirect_tail). */
extern char opt_2e __asm__("DAT_004be66e");
extern int fold_trace;
int write(int fd, const void *buffer, unsigned int size);
extern int __cdecl ccm_same_expression(int a, int b) __asm__("FUN_004848f7");
extern int __cdecl same_type_class(void *a, void *b) __asm__("FUN_00484806");

#define PL_MAX 64
static int pl[FB_BLOCKS][PL_MAX], npl[FB_BLOCKS];

/* add_predecessor 0046a3f2 (once each), sub_pred 0046a54f, rpl_pred 0046a77c */
static void pl_add(int b, int p)
{
  int k;
  if ( b < 0 )
    return;
  for ( k = 0; k < npl[b]; ++k )
    if ( pl[b][k] == p )
      return;
  if ( npl[b] < PL_MAX )
    pl[b][npl[b]++] = p;
}

static void pl_sub(int b, int p)
{
  int k;
  if ( b < 0 )
    return;
  for ( k = 0; k < npl[b]; ++k )
    if ( pl[b][k] == p )
    {
      /* the chunk's last entry (chunks of 5) into its place */
      int last = (k / 5) * 5 + 4 < npl[b] - 1 ? (k / 5) * 5 + 4 : npl[b] - 1, q;
      pl[b][k] = pl[b][last];
      for ( q = last; q < npl[b] - 1; ++q )
        pl[b][q] = pl[b][q + 1];
      --npl[b];
      return;
    }
}

static void pl_rpl(int b, int from, int to)
{
  int k;
  if ( b < 0 )
    return;
  for ( k = 0; k < npl[b]; ++k )
    if ( pl[b][k] == from )
    {
      pl[b][k] = to;
      return;
    }
}

/* find_block_predecessors 0046a215 */
static void find_block_predecessors(Fold *f)
{
  int b, k;
  for ( b = 0; b < f->nblocks; ++b )
    npl[b] = 0;
  for ( b = f->first; b >= 0; b = f->b[b].next )
    switch ( f->b[b].exit )
    {
      case 1:
        pl_add(f->b[b].next, b);
        break;
      case 2:
      case 4:
      case 6:
      case 7:
        pl_add(f->b[b].target, b);
        break;
      case 3:
        pl_add(f->b[b].target, b);
        pl_add(f->b[b].next, b);
        break;
      case 5:
        pl_add(f->b[b].target, b);
        for ( k = 0; k < f->b[b].cases; ++k )
          pl_add(f->case_block[f->b[b].case_first + k], b);
        break;
      default:
        break;
    }
}

/* replace_in_successor_preds 0046a629: b's successors have b in place of a */
static void replace_in_successor_preds(Fold *f, int a, int b)
{
  int k;
  switch ( f->b[b].exit )
  {
    case 1:
      pl_rpl(f->b[b].next, a, b);
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      pl_rpl(f->b[b].target, a, b);
      break;
    case 3:
      pl_rpl(f->b[b].target, a, b);
      pl_rpl(f->b[b].next, a, b);
      break;
    case 5:
      pl_rpl(f->b[b].target, a, b);
      for ( k = 0; k < f->b[b].cases; ++k )
        pl_rpl(f->case_block[f->b[b].case_first + k], a, b);
      break;
    default:
      break;
  }
}

/* an item's action kind */
static int fb_kind(Fold *f, int i)
{
  return f->it[i].kind == INV_IT_EXPR ? 1 : f->it[i].kind == INV_IT_LABEL ? 5 : f->it[i].value;
}

/* kinds an_merge and an_exp pass over: labels, listing lines, nops, the block end,
   scopes, merged postflags, removed actions */
static int an_skippable(int k)
{
  return (k >= 5 && k <= 9) || k == 0x14 || k == 0x17 || k == 0x18 || k == 0x19 || k == 0x1c || k == 0x1d;
}

/* positions in a block: an item, or -1 its end (the block_end action, 23); -2 none */
static int fb_prev(Fold *f, int b, int i)
{
  return i == -1 ? f->b[b].tail : f->it[i].prev;
}

/* an_merge 0047e5b3: the first of the skippable items right before i (or i) */
static int an_merge(Fold *f, int b, int i)
{
  int v2 = i, v3 = fb_prev(f, b, i);
  while ( v3 >= 0 && an_skippable(fb_kind(f, v3)) )
    v2 = v3, v3 = f->it[v3].prev;
  return v2;
}

/* an_exp 0047e4dd: the code action before i past skippable ones (1-3, 26, 27), or -2 */
static int an_exp(Fold *f, int b, int i)
{
  int v = fb_prev(f, b, i);
  for ( ; v >= 0; v = f->it[v].prev )
  {
    int k = fb_kind(f, v);
    if ( (k >= 1 && k <= 3) || k == 26 || k == 27 )
      return v;
    if ( !an_skippable(k) )
      return -2;
  }
  return -2;
}

typedef struct
{
  int count, b1, m1, n1, b2, m2, n2;
} Extent;

static int same_trees(int a, int b)
{
  return a && b && ccm_same_expression(a, b);
}

/* find_extent 0047ddb4: how far the tails of b1 and b2 match, from their ends back */
static Extent find_extent(Fold *f, int b1, int b2)
{
  Extent e, saved;
  int x1 = f->b[b1].exit, x2 = f->b[b2].exit, a1, a2, in_svstk = 0;
  e.count = 0, e.b1 = e.b2 = -1, e.m1 = e.m2 = -2, e.n1 = e.n2 = 0;
  saved = e;
  if ( !(x1 == 1 || x1 == 2 || ((x1 == 4 || x1 == 6) && x2 == x1)) )
    return e;
  if ( !(x2 == 1 || x2 == 2 || ((x2 == 4 || x2 == 6) && x2 == x1)) )
    return e;
  e.b1 = b1, e.n1 = f->b[b1].number, e.b2 = b2, e.n2 = f->b[b2].number;
  a1 = a2 = -1;
  if ( x1 == 4 || x1 == 6 )
  {
    if ( x1 == 6 || same_trees(f->b[b1].tree, f->b[b2].tree) )
    {
      e.count = 1;
      e.m1 = a1 = an_merge(f, b1, a1);
      e.m2 = a2 = an_merge(f, b2, a2);
    }
    else
    {
      /* return v; after v = x; in both: ADDRESS(INDIRECT(VARIABLE)) of the same class,
         the variables flagged 0x400000, the assignments' sides the same: two */
      InvNode *t1 = (InvNode *)f->b[b1].tree, *t2 = (InvNode *)f->b[b2].tree, *d1, *d2, *v1, *v2, *s1, *s2;
      int e1, e2;
      if ( !t1 || !t2 || t1->opcode_0a != 20 || t2->opcode_0a != 20 || !same_type_class(t1, t2) )
        return e;
      d1 = (InvNode *)t1->left_1c, d2 = (InvNode *)t2->left_1c;
      if ( d1->opcode_0a != 19 || d2->opcode_0a != 19 || !same_type_class(d1, d2) )
        return e;
      v1 = (InvNode *)d1->left_1c, v2 = (InvNode *)d2->left_1c;
      if ( v1->opcode_0a != 9 || v2->opcode_0a != 9 || !same_type_class(v1, v2)
           || !(((int *)v1->left_1c)[2] & ((int *)v2->left_1c)[2] & 0x400000) )
        return e;
      e1 = an_exp(f, b1, -1), e2 = an_exp(f, b2, -1);
      if ( e1 < 0 || e2 < 0 || f->it[e1].kind != INV_IT_EXPR || f->it[e2].kind != INV_IT_EXPR )
        return e;
      s1 = (InvNode *)f->it[e1].ident, s2 = (InvNode *)f->it[e2].ident;
      if ( s1->opcode_0a != 51 || s2->opcode_0a != 51 || !same_trees(s1->left_1c, (int)d1) || !same_trees(s2->left_1c, (int)d2)
           || !same_trees(s1->right_20, s2->right_20) )
        return e;
      e.count = 2;
      e.m1 = a1 = an_merge(f, b1, e1);
      e.m2 = a2 = an_merge(f, b2, e2);
    }
  }
  a1 = an_exp(f, b1, a1);
  a2 = an_exp(f, b2, a2);
  while ( a1 >= 0 && a2 >= 0 )
  {
    int k1 = fb_kind(f, a1), k2 = fb_kind(f, a2), next = 0;
    if ( k1 == 27 || k1 == 26 || k2 == 27 || k2 == 26 )
    {
      if ( k1 == k2 && k1 == 27 && !in_svstk )
        saved = e, in_svstk = 1, next = 1;
      else if ( k1 == k2 && k1 == 26 && in_svstk )
        in_svstk = 0, next = 1;
    }
    else if ( same_trees(f->it[a1].ident, f->it[a2].ident) )
      next = 1;
    if ( !next )
      break;
    ++e.count;
    e.m1 = an_merge(f, b1, a1);
    e.m2 = an_merge(f, b2, a2);
    a1 = an_exp(f, b1, e.m1);
    a2 = an_exp(f, b2, e.m2);
  }
  return in_svstk ? saved : e;
}

/* remove_code 0040a83e from item m (-1 the end: nothing), the exit none */
static void remove_code(Fold *f, int b, int m)
{
  if ( (f->b[b].flags & 0x10) && m >= 0 )
  {
    int i, next;
    for ( i = m; i >= 0; i = next )
    {
      int k = fb_kind(f, i);
      next = f->it[i].next;
      if ( (k >= 1 && k <= 3) || (k >= 0x1a && k <= 0x1d) )
        item_unlink(f, b, i);
    }
  }
  f->b[b].exit = 0, f->b[b].target = -1;
  fb_recount_code(f, b);
}

/* move_labels 0040a65b from item m on: those labels, in order, to dest's head */
static void move_labels_from(Fold *f, int dest, int src, int m)
{
  int group[4096], n = 0, i, next, k;
  if ( dest < 0 || dest == src )
    return;
  for ( i = m; i >= 0; i = next )
  {
    next = f->it[i].next;
    if ( f->it[i].kind != INV_IT_LABEL )
      continue;
    item_unlink(f, src, i);
    if ( n < 4096 )
      group[n++] = i;
  }
  for ( k = n - 1; k >= 0; --k )
    item_push_head(f, dest, group[k]);
}

/* split_tail 0047d9bd: a new block after b with b's items from m on (its exit); b falls
   into it */
static int split_tail(Fold *f, int b, int m)
{
  FBlock *v, *a = &f->b[b];
  int nb, k, old_tail = a->tail;
  if ( f->nblocks >= FB_BLOCKS )
    return -1;
  nb = f->nblocks++;
  v = &f->b[nb], a = &f->b[b];
  v->number = 0, v->flags = 0x20a, v->preds = 0, v->removed = 0;
  v->exit = a->exit, a->exit = 1;
  v->target = a->target, v->tree = a->tree, v->negated = a->negated, v->lnot = a->lnot;
  v->njl = a->njl;
  for ( k = 0; k < a->njl; ++k )
    v->jl[k] = a->jl[k];
  v->case_first = a->case_first, v->cases = a->cases;
  v->head = v->tail = -1;
  if ( m >= 0 )
  {
    int prev = f->it[m].prev;
    if ( prev >= 0 )
      f->it[prev].next = -1;
    else
      a->head = -1;
    a->tail = prev;
    f->it[m].prev = -1;
    v->head = m, v->tail = old_tail;
  }
  v->next = a->next, a->next = nb;
  replace_in_successor_preds(f, b, nb);
  npl[nb] = 0;
  pl_add(nb, b);
  fb_recount_code(f, nb);
  fb_recount_code(f, b);
  return nb;
}

/* redirect_tail 0047dae9: b's tail from m removed (its labels to t's head), b a jump to t */
static void redirect_tail(Fold *f, int b, int m, int t)
{
  if ( f->b[b].exit == 1 )
    pl_sub(f->b[b].next, b);
  else
  {
    add_preds(f, f->b[b].target, -1);
    pl_sub(f->b[b].target, b);
  }
  remove_code(f, b, m);
  move_labels_from(f, t, b, m);
  f->b[b].exit = 2;
  set_target(f, b, t);
  pl_add(t, b);
  fb_recount_code(f, b);
  if ( f->b[b].next >= 0 )
    f->b[f->b[b].next].flags |= 0x20000;
}

static int opt_tail(Fold *f)
{
  static Extent match[FB_BLOCKS];
  int number = 0, changes = 0, i;
  for ( i = f->first; i >= 0; i = f->b[i].next )
    f->b[i].number = ++number;
  if ( !opt_2e )
    return 0;
  find_block_predecessors(f);
  for ( i = f->first; i >= 0; i = f->b[i].next )
  {
    int nmatch = 0, k, q, x, y;
    if ( !f->b[i].number || npl[i] < 2 )
      continue;
    for ( k = 0; k < npl[i]; ++k )
    {
      int b1 = pl[i][k], ex;
      Extent best;
      if ( b1 == i )
        continue;
      ex = f->b[b1].exit;
      if ( !(ex == 1 || ex == 2 || ex == 4 || ex == 6) || (f->b[b1].flags & 0x10000) )
        continue;
      best.count = 0;
      for ( q = 0; q < npl[i]; ++q )
      {
        int b2 = pl[i][q];
        if ( b2 != i && f->b[b2].number > f->b[b1].number )
        {
          Extent e = find_extent(f, b1, b2);
          if ( fold_trace > 1 )
          {
            char text[120];
            int x1 = an_exp(f, b1, -1), x2 = an_exp(f, b2, -1);
            int n = lib_sprintf(text, "TAIL PAIR join B%d: B%d B%d count %d last %x %x kinds %d %d\n", i, b1, b2, e.count,
                                x1 >= 0 ? f->it[x1].ident : -1, x2 >= 0 ? f->it[x2].ident : -1, x1 >= 0 ? fb_kind(f, x1) : -1, x2 >= 0 ? fb_kind(f, x2) : -1);
            write(2, text, n);
          }
          if ( e.count && (best.count < e.count || (best.count == e.count && best.n2 < e.n2)) )
            best = e;
        }
      }
      if ( best.count && nmatch < FB_BLOCKS )
        match[nmatch++] = best;
    }
    if ( !nmatch )
      continue;
    changes |= 1;
    /* the groups (by the second block, descending number), a group by ascending count
       then first block number; per count one split of the second block */
    for ( x = 0; x < nmatch; ++x )
      for ( y = x + 1; y < nmatch; ++y )
      {
        const Extent *a = &match[x], *c = &match[y];
        int later = a->n2 < c->n2 || (a->n2 == c->n2 && (a->count > c->count || (a->count == c->count && a->n1 > c->n1)));
        if ( later )
        {
          Extent t = match[x];
          match[x] = match[y], match[y] = t;
        }
      }
    {
      int split_count = 0, group = -1, branch = -1;
      for ( x = 0; x < nmatch; ++x )
      {
        if ( match[x].b2 != group )
          group = match[x].b2, split_count = 0;
        if ( match[x].count != split_count )
        {
          branch = split_tail(f, match[x].b2, match[x].m2);
          split_count = match[x].count;
        }
        if ( fold_trace )
        {
          char text[160];
          int n = lib_sprintf(text, "TAIL MATCH join B%d: B%d (exit %d) and B%d (exit %d), %d code actions, into B%d\n", i, match[x].b1,
                              f->b[match[x].b1].exit, match[x].b2, f->b[match[x].b2].exit, match[x].count, branch);
          write(2, text, n);
        }
        if ( branch >= 0 )
          redirect_tail(f, match[x].b1, match[x].m1, branch);
      }
    }
  }
  return changes;
}

/* a trace of the model's phases (blocks by their original numbers) */
int fold_trace;
int write(int fd, const void *buffer, unsigned int size);
static void fold_dump(Fold *f, const char *phase)
{
  static char text[8192];
  int b, i, k, n;
  write(2, phase, __builtin_strlen(phase));
  for ( b = f->first; b >= 0; b = f->b[b].next )
  {
    n = lib_sprintf(text, "  B%d:", b);
    for ( i = f->b[b].head; i >= 0 && n < 8000; i = f->it[i].next )
      n += f->it[i].kind == INV_IT_LABEL ? lib_sprintf(text + n, " L%d.%x", f->it[i].value, f->it[i].ident & 0xfff)
           : f->it[i].kind == INV_IT_ACTION ? lib_sprintf(text + n, " a%d", f->it[i].value) : lib_sprintf(text + n, " e");
    n += lib_sprintf(text + n, " | exit %d", f->b[b].exit);
    if ( f->b[b].target >= 0 )
      n += lib_sprintf(text + n, " ->B%d", f->b[b].target);
    for ( k = 0; k < f->b[b].njl; ++k )
      n += lib_sprintf(text + n, " jl %x", f->b[b].jl[k] & 0xfff);
    n += lib_sprintf(text + n, " preds %d\n", f->b[b].preds);
    write(2, text, n);
  }
}

int inv_fold_branches_model(const InvFlow *before, InvFlow *after, int a2, int a3, int *rules)
{
  Fold *f = &fold;
  int b, k, n, idx[FB_BLOCKS], pass;
  /* the flow into linked blocks */
  f->first = before->nblocks ? 0 : -1, f->nblocks = before->nblocks, f->nitems = 0, f->ncases = before->ncases;
  for ( k = 0; k < 32; ++k )
    f->rules[k] = 0;
  for ( k = 0; k < before->ncases; ++k )
    f->case_value[k] = before->case_value[k], f->case_block[k] = before->case_block[k];
  for ( b = 0; b < before->nblocks; ++b )
  {
    const InvFlowBlock *x = &before->block[b];
    FBlock *y = &f->b[b];
    y->next = b + 1 < before->nblocks ? b + 1 : -1;
    y->flags = x->block_flags, y->preds = x->preds, y->head = y->tail = -1;
    y->exit = x->exit, y->target = x->target, y->tree = x->tree, y->negated = 0, y->lnot = x->tree_lnot;
    y->njl = x->jump_labels;
    for ( k = 0; k < x->jump_labels; ++k )
      y->jl[k] = x->jump_label_list[k];
    y->case_first = x->case_first, y->cases = x->cases, y->removed = 0;
  }
  for ( k = 0; k < before->nitems; ++k )
  {
    int i = item_new(f, before->item[k].kind, before->item[k].value, before->item[k].ident);
    item_append(f, before->item[k].block, i);
  }
  /* fold_branches: until opt_tail changes nothing (then without the first pass and the
     jump labels' move) */
  for ( pass = 0;; ++pass )
  {
  number_blocks(f);
  if ( fold_trace )
    fold_dump(f, pass ? "FOLD MODEL again (opt_tail changed)\n" : "FOLD MODEL start\n");
  if ( !a2 )
    opt_fold(f, 0x2001);
  if ( fold_trace )
    fold_dump(f, "FOLD MODEL after 0x2001\n");
  opt_fold(f, 0x1000);
  opt_fold(f, 0x632);
  if ( fold_trace )
    fold_dump(f, "FOLD MODEL after 0x1000, 0x632\n");
  if ( !a2 )
  {
    int i;
    for ( i = f->first; i >= 0; i = f->b[i].next )
      if ( ends_in_jump(f, i) )
      {
        int v9 = f->b[i].target, j, moved;
        bb_aire(f, v9, i);
        if ( v9 >= 0 && i != v9 )
          do
          {
            moved = 0;
            for ( j = f->b[i].head; j >= 0; j = f->it[j].next )
              if ( f->it[j].kind == INV_IT_LABEL && f->it[j].value == 20 && no_code_after(f, j) )
              {
                item_unlink(f, i, j);
                item_push_head(f, v9, j);
                moved = 1;
                break;
              }
          }
          while ( moved );
      }
  }
  if ( fold_trace )
    fold_dump(f, "FOLD MODEL after the jump labels\n");
  opt_fold(f, 0x1f9ce);
  if ( fold_trace )
    fold_dump(f, "FOLD MODEL after 0x1f9ce\n");
  if ( !a3 || !opt_tail(f) || pass >= 16 )
    break;
  a2 |= 1;
  if ( fold_trace )
    fold_dump(f, "FOLD MODEL after opt_tail\n");
  }
  /* rebuild_items: a removed action a nop */
  for ( k = 0; k < f->nitems; ++k )
    if ( f->it[k].kind == INV_IT_ACTION && f->it[k].value == 29 )
      f->it[k].value = 20;
  /* back into a flow, the blocks in their order */
  for ( n = 0, b = f->first; b >= 0; b = f->b[b].next )
    idx[b] = n++;
  after->nblocks = after->nitems = after->ncases = 0;
  for ( b = f->first; b >= 0; b = f->b[b].next )
  {
    InvFlowBlock *y = &after->block[after->nblocks];
    const FBlock *x = &f->b[b];
    int i;
    y->exit = x->exit, y->target = x->target >= 0 ? idx[x->target] : -1, y->tree = x->tree, y->tree_negated = x->negated, y->tree_lnot = x->lnot;
    y->jump_label = x->njl ? x->jl[0] : 0, y->jump_labels = x->njl;
    for ( k = 0; k < x->njl; ++k )
      y->jump_label_list[k] = x->jl[k];
    y->flags = 0, y->block_flags = x->flags, y->preds = x->preds;
    y->case_first = after->ncases, y->cases = x->cases;
    for ( k = 0; k < x->cases && after->ncases < INV_FLOW_CASES; ++k )
      after->case_value[after->ncases] = f->case_value[x->case_first + k], after->case_block[after->ncases++] = idx[f->case_block[x->case_first + k]];
    for ( i = x->head; i >= 0 && after->nitems < INV_FLOW_ITEMS; i = f->it[i].next )
    {
      InvFlowItem *z = &after->item[after->nitems++];
      z->kind = f->it[i].kind, z->value = f->it[i].value, z->ident = f->it[i].ident, z->block = after->nblocks;
    }
    ++after->nblocks;
  }
  if ( rules )
    for ( k = 0; k < 32; ++k )
      rules[k] = f->rules[k];
  return 1;
}

/* remove_tail_recursion (004415c0) on a flow (without its tail calls): each return's
   target the exit block (`exit_block`, its predecessors counted), a value-less return a
   jump; and the front end's block flags and predecessor counts a flow from the
   statement model lacks (has code 0x18, fall-in 2, the first block 0xa) */
void inv_fold_branches_tail_model(InvFlow *f, int exit_block)
{
  int b, q;
  for ( b = 0; b < f->nblocks; ++b )
    f->block[b].block_flags = 0, f->block[b].preds = 0, f->block[b].jump_labels = f->block[b].jump_label ? 1 : 0,
    f->block[b].jump_label_list[0] = f->block[b].jump_label;
  for ( q = 0; q < f->nitems; ++q )
    if ( f->item[q].kind == INV_IT_EXPR || (f->item[q].kind == INV_IT_ACTION && f->item[q].value == 21) )
      f->block[f->item[q].block].block_flags |= 0x18;
    else if ( f->item[q].kind == INV_IT_ACTION && f->item[q].value == 4 )
      f->block[f->item[q].block].block_flags |= 0x38;   /* an asm action (add_asm_action: 56) */
  for ( b = 0; b < f->nblocks; ++b )
  {
    if ( f->block[b].exit )
      f->block[b].block_flags |= 8;
    if ( b > 0 && (f->block[b - 1].exit == 1 || f->block[b - 1].exit == 3) )
      f->block[b].block_flags |= 2;
    if ( f->block[b].exit == 4 )
    {
      f->block[b].target = exit_block;
      if ( !f->block[b].tree )
        f->block[b].exit = 2;
    }
  }
  f->block[0].block_flags |= 0xa;
  for ( b = 0; b < f->nblocks; ++b )
  {
    if ( (f->block[b].exit == 2 || f->block[b].exit == 3 || f->block[b].exit == 4 || f->block[b].exit == 5 || f->block[b].exit == 7) && f->block[b].target >= 0 )
      ++f->block[f->block[b].target].preds;
    if ( f->block[b].exit == 5 )
      for ( q = 0; q < f->block[b].cases; ++q )
        ++f->block[f->case_block[f->block[b].case_first + q]].preds;
  }
}

/* fold_branches(1, x) (analyze_flow's) inverted where the corpus has it:
   - rule 0x10000: a loop's entry (7) whose condition copy fold_expressions made a true
     constant became a fall-through into the body, the test block (its labels 41 80 of a
     for, 38 80 of a while) then merged into the body's last block (rule 2): the block
     holding the test's label not at its head is split there (the test its own block,
     its exit the merged block's: 3 back to the body), the block before the body an
     entry again (7 to the test; its tree unknown: -1);
   - rebuild_items: a removed action (29) a nop (20): a nop not a parameter's (after 19)
     back to 29. */
/* one split: the first test label (41 80 / 38 80) of a block with body code before it,
   1 done, 0 none */
static int late_split(InvFlow *f)
{
  int b, k, split_block = -1, split_item = -1;
  for ( k = 0; k < f->nitems && split_block < 0; ++k )
  {
    const InvFlowItem *x = &f->item[k];
    int q, code = 0;
    if ( !(x->kind == INV_IT_LABEL && (x->value == 41 || x->value == 38) && k > 0 && f->item[k - 1].block == x->block
           && k + 1 < f->nitems && f->item[k + 1].kind == INV_IT_LABEL && f->item[k + 1].value == 80 && f->block[x->block].exit == 3) )
      continue;
    /* the body's code before it (an empty body: the first fold's while without its entry) */
    for ( q = k - 1; q >= 0 && f->item[q].block == x->block; --q )
      if ( f->item[q].kind == INV_IT_EXPR )
        code = 1;
    if ( code )
      split_block = x->block, split_item = k;
  }
  if ( split_block < 0 || f->nblocks >= INV_FLOW_BLOCKS )
    return 0;
  {
    /* the test block after split_block: blocks after it renumbered */
    int s = f->block[split_block].target, entry, t = split_block + 1;
    InvFlowBlock test = f->block[split_block];
    for ( b = f->nblocks; b > t; --b )
      f->block[b] = f->block[b - 1];
    ++f->nblocks;
    for ( b = 0; b < f->nblocks; ++b )
      if ( f->block[b].target >= t )
        ++f->block[b].target;
    for ( k = 0; k < f->ncases; ++k )
      if ( f->case_block[k] >= t )
        ++f->case_block[k];
    for ( k = 0; k < f->nitems; ++k )
      if ( f->item[k].block >= t || (f->item[k].block == split_block && k >= split_item) )
        ++f->item[k].block;
    f->block[t] = test;
    f->block[t].target = s >= t ? s + 1 : s;
    f->block[split_block].exit = 1, f->block[split_block].target = -1, f->block[split_block].tree = 0, f->block[split_block].exit_tree = -1;
    /* the body starts at the test's target: the block before it the entry */
    entry = f->block[t].target - 1;
    if ( entry >= 0 && f->block[entry].exit == 1 )
      f->block[entry].exit = 7, f->block[entry].target = t, f->block[entry].tree = -1, f->block[entry].tree_lnot = -1, f->block[entry].exit_tree = -1;
  }
  return 1;
}

/* rebuild_items' nops (not a parameter's) back to removed actions 29 */
int inv_rebuild_items(InvFlow *f)
{
  int k, n = 0;
  for ( k = 0; k < f->nitems; ++k )
    if ( f->item[k].kind == INV_IT_ACTION && f->item[k].value == 20
         && !(k > 0 && f->item[k - 1].block == f->item[k].block && f->item[k - 1].kind == INV_IT_ACTION
              && f->item[k - 1].value == 19) )
      f->item[k].value = 29, ++n;
  return n;
}

/* rule 0x10000's merges split back (the loop entries' constant conditions) */
int inv_fold_branches_late_split(InvFlow *f)
{
  int n = 0;
  while ( n < 64 && late_split(f) )
    ++n;
  return n;
}

int inv_fold_branches_late_fold(const InvFlow *after, InvFlow *before)
{
  *before = *after;
  inv_rebuild_items(before);
  inv_fold_branches_late_split(before);
  return 1;
}

/* The trace inverse of fold_branches (the layered inversion), from its code: until opt_tail
   changes nothing (a3), the blocks numbered (number_blocks), the unreachable lines cleared,
   opt_fold with 0x2001 (opt_2d; 0 without) unless a2, 0x1000 and 0x632; unless a2, each block
   ending in a jump (block_ends_in_jump) gets its jump labels at its target's head (bb_aire)
   and, its target another block, its label actions (kind 5) of user labels (class 20) with
   no code after them (no_code_after) moved to the head of its target's actions; opt_fold
   with 0x1b9ce (and 0x4000 under opt_2d); the unreachable code warned (warn_unreachable_code)
   when lines were noted; opt_tail under a3 (a change: a2 1 and again); at the end
   rebuild_items; the value the folds' changes or'ed.  The words the walk reads are the
   structure's as each record's callee left it (the wrapper's journal) and the code's own
   moves.  So the journal and the trace give the value (inv_fold_branches_member: 1, 0, or -1
   for a word no journal entry gives). */
extern char opt_2d_branches __asm__("DAT_004be66d");
extern unsigned int unreachable_first_branches __asm__("DAT_004b85d8");
extern unsigned int unreachable_last_branches __asm__("DAT_004b85dc");

typedef struct { unsigned int pointer; int n; unsigned int words[64]; } FbtObject;
typedef struct
{
  const unsigned int *journal;
  int journal_words, j;
  void *root;
  FbtObject *pool;
  int pool_count, pool_max, full;
  const InvDriverCall *calls;
  int count, k;
  unsigned int first;
  unsigned int written[1024];
  int written_count;
} FbtState;

static int fbt_compare(const void *a, const void *b)
{
  unsigned int x = ((const FbtObject *)a)->pointer, y = ((const FbtObject *)b)->pointer;
  return (x > y) - (x < y);
}

static void fbt_kept(void *node)
{
  (void)node;
}

static void fbt_set(FbtState *s, unsigned int pointer, const unsigned int *words, int n)
{
  FbtObject **found;
  if ( s->pool_count >= s->pool_max || n > 64 )
  {
    s->full = 1;
    return;
  }
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, fbt_compare)) )
  {
    s->full = 1;
    return;
  }
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->n = n, memcpy((*found)->words, words, (unsigned int)n * 4);
}

static unsigned int *fbt_words(FbtState *s, unsigned int pointer)
{
  FbtObject key, **found;
  key.pointer = pointer;
  if ( !pointer || !(found = tfind(&key, &s->root, fbt_compare)) )
  {
    s->full = 1;
    return 0;
  }
  return (*found)->words;
}

static void fbt_synced(FbtState *s)
{
  while ( s->j + 3 <= s->journal_words && (int)s->journal[s->j] <= s->k )
  {
    int n = (int)s->journal[s->j + 2];
    fbt_set(s, s->journal[s->j + 1], s->journal + s->j + 3, n);
    s->j += 3 + n;
  }
}

static const InvDriverCall *fbt_take(FbtState *s, int kind, unsigned int a, unsigned int b, unsigned int c)
{
  const InvDriverCall *r;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || s->calls[s->k].a != a || s->calls[s->k].b != b || s->calls[s->k].c != c )
    return 0;
  r = &s->calls[s->k++];
  fbt_synced(s);
  return r;
}

static void fbt_wrote(FbtState *s, unsigned int pointer)
{
  if ( s->written_count < 1024 )
    s->written[s->written_count++] = pointer;
}

/* the user labels with no code after them moved from a jump block to its target's head */
static int fbt_labels_moved(FbtState *s, unsigned int block, unsigned int target)
{
  const InvDriverCall *r;
  unsigned int *b, *a, *t;
  int moved;
  do
  {
    unsigned int previous = 0, action;
    moved = 0;
    if ( !(b = fbt_words(s, block)) )
      return -1;
    for ( action = b[4]; action; action = a[0] )
    {
      if ( !(a = fbt_words(s, action)) )
        return -1;
      if ( ((unsigned char *)a)[21] == 5 && a[9] == 20 )
      {
        if ( !(r = fbt_take(s, INV_DRIVER_FOLD_STEP, 0x442f17, action, 0)) )
          return 0;
        if ( r->value )
        {
          unsigned int next, *p, *n;
          if ( !(a = fbt_words(s, action)) || !(b = fbt_words(s, block)) || !(t = fbt_words(s, target)) )
            return -1;
          next = a[0];
          if ( previous )
          {
            if ( !(p = fbt_words(s, previous)) )
              return -1;
            p[0] = next, fbt_wrote(s, previous);
          }
          else
            b[4] = next, fbt_wrote(s, block);
          if ( next )
          {
            if ( !(n = fbt_words(s, next)) )
              return -1;
            n[1] = previous, fbt_wrote(s, next);
          }
          else
            b[5] = previous, fbt_wrote(s, block);
          a[0] = t[4], a[1] = 0, fbt_wrote(s, action);
          if ( t[4] )
          {
            if ( !(n = fbt_words(s, t[4])) )
              return -1;
            n[1] = action, fbt_wrote(s, t[4]);
          }
          else
            t[5] = action;
          t[4] = action, fbt_wrote(s, target);
          moved = 1;
          break;
        }
      }
      previous = action;
      if ( !(a = fbt_words(s, action)) )
        return -1;
    }
  }
  while ( moved );
  return 1;
}

static const InvDriverCall *fbt_fold(FbtState *s, unsigned int flags, int pass)
{
  return fbt_take(s, INV_DRIVER_OPT_FOLD, s->first, flags, (unsigned int)pass);
}

int inv_fold_branches_member(const void *first_block, int fold_mode, int tail_pass, int value, const unsigned int *journal, int journal_words,
                             const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  static FbtState s;
  const InvDriverCall *r;
  int changes = 0, again, result = 1, j;
  s.journal = journal, s.journal_words = journal_words, s.j = 0, s.root = 0, s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(FbtObject));
  s.full = 0, s.calls = calls, s.count = count, s.k = 0, s.first = (unsigned int)first_block, s.written_count = 0;
  fbt_synced(&s);
  do
  {
    unsigned int *first_line, *last_line, block, *b;
    again = 0;
    if ( !fbt_take(&s, INV_DRIVER_FOLD_STEP, 0x442fba, s.first, 0) )
      goto refused;
    if ( !(first_line = fbt_words(&s, (unsigned int)&unreachable_first_branches)) || !(last_line = fbt_words(&s, (unsigned int)&unreachable_last_branches)) )
      goto unknown;
    *first_line = *last_line = 0;
    if ( !fold_mode )
    {
      if ( !(r = fbt_fold(&s, opt_2d_branches ? 0x2001 : 0, 0)) )
        goto refused;
      changes |= (int)r->value;
    }
    if ( !(r = fbt_fold(&s, 4096, fold_mode)) )
      goto refused;
    changes |= (int)r->value;
    if ( !(r = fbt_fold(&s, 1586, fold_mode)) )
      goto refused;
    changes |= (int)r->value;
    if ( !fold_mode )
      for ( block = s.first; block; block = b[0] )
      {
        if ( !(r = fbt_take(&s, INV_DRIVER_FOLD_STEP, 0x40a31f, block, 0)) )
          goto refused;
        if ( r->value )
        {
          unsigned int target;
          int got;
          if ( !(b = fbt_words(&s, block)) )
            goto unknown;
          target = b[10];
          if ( !fbt_take(&s, INV_DRIVER_FOLD_STEP, 0x40a5d3, target, block) )
            goto refused;
          if ( block != target && (got = fbt_labels_moved(&s, block, target)) != 1 )
          {
            result = got;
            goto done;
          }
        }
        if ( !(b = fbt_words(&s, block)) )
          goto unknown;
      }
    if ( !(r = fbt_fold(&s, (opt_2d_branches ? 0x4000 : 0) | 0x1b9ce, fold_mode)) )
      goto refused;
    changes |= (int)r->value;
    if ( !(last_line = fbt_words(&s, (unsigned int)&unreachable_last_branches)) )
      goto unknown;
    if ( *last_line && !fbt_take(&s, INV_DRIVER_FOLD_STEP, 0x441a1d, 0, 0) )
      goto refused;
    if ( tail_pass )
    {
      if ( !(r = fbt_take(&s, INV_DRIVER_FOLD_STEP, 0x47d3a0, s.first, 0)) )
        goto refused;
      if ( r->value )
        changes |= 1, again = 1, fold_mode |= 1;
    }
  }
  while ( again );
  if ( !fbt_take(&s, INV_DRIVER_FOLD_STEP, 0x40b07e, s.first, 0) )
    goto refused;
  result = s.full ? -1 : s.k == count && value == changes;
  for ( j = 0; result == 1 && j < s.written_count; ++j )   /* (an object the moves wrote: its first words now) */
  {
    unsigned int *w = fbt_words(&s, s.written[j]);
    result = w && !memcmp(w, (const void *)s.written[j], 8);
  }
  goto done;
refused:
  result = s.full ? -1 : 0;
  goto done;
unknown:
  result = -1;
done:
  tdestroy(s.root, fbt_kept);
  return result;
}
