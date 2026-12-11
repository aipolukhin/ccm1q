/* Inverse of opt_tail (0047d3a0), from its code: the blocks (by word 0) numbered from 1 at
   +0x38; with opt_2e the predecessors found again (find_block_predecessors) and each
   numbered block with at least two predecessors (+0x60 chunks) a join: a pool mark
   (pool_alloc_12), the match groups DAT_004b9ccc and the save-stack flag DAT_004b9cd0
   none; each predecessor (not the join) ending in 1, 2, 4 or 6 and without flag 1 at +6
   compared with every later-numbered one (find_extent): the extent of most actions (on a
   tie the larger +0x38 of the second) recorded (record_tail_match); then for each group
   (by word 0) its matches (+8, by word 0): a new branch point split off (split_tail of the
   match's +0x14 block at its +0x18 action) whenever its count (+4) changes, each match's
   block redirected to it (redirect_tail of +8, +0xc); the groups make the value 1 (with the
   save stack DAT_004bc818 flag 1); the pool freed back (vfree of DAT_004a2b58).  The
   decisions of a join read the state as the earlier joins left it, so a candidate is taken
   at each join: its predecessors with their end kinds, +6 flags and numbers when its pool
   mark is taken, its groups' matches and the flag when the pool is freed; with the trace of
   the calls made (find_extent with its extent, record_tail_match's extent, split_tail with
   its value, redirect_tail) it is a member when the code run on it gives the trace, the
   numbering now (the numbered blocks 1, 2, ... in order, new ones 0), the value and the
   flag (inv_opt_tail_member: 1, or 0; -1 past the candidate).  Each call's own effects
   are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_2e_tail __asm__("DAT_004be66e");
extern unsigned int save_stack_flags_tail __asm__("DAT_004bc818");

static const InvTailCall *trace;
static int trace_count, trace_at;
/* (the tails the jumps variant takes back into its jumping predecessors only, split_tail's block staying after the one
   falling into it (opt_tail_goto_tails: the falling predecessor's own statement, a conditional branch before it);
   inv_opt_tail_generate_rows leaves such a block in place, the jumps to it threaded past it (each jumping predecessor
   has its copy).  tail_kept[t] by statement, set by the jumps variant's call) */
static char *tail_kept;
static int tail_kept_count;
/* (a tail the jumps variant kept in place for its falling predecessor: its block that predecessor's own.  O(1)) */
int inv_opt_tail_kept(int t)
{
  return tail_kept && t >= 0 && t < tail_kept_count && tail_kept[t];
}
/* (the jumps variant's readings, by tail statement: which took it this round (tail_jump_reading and the others below)) */
enum { TAIL_READ_NONE, TAIL_READ_JUMP, TAIL_READ_EXIT, TAIL_READ_FALL_JOIN, TAIL_READ_JOIN_GOTO, TAIL_READ_GOTO_TAIL, TAIL_READ_CONSTRUCT, TAIL_READ_GROUP, TAIL_READ_MIXED_EXIT };
static unsigned char *tail_why;
static int tail_why_count;
static char tail_exit_label[64];   /* the input's own epilogue target, for kept exit tails' copies */
/* (the reading that took tail t this round, TAIL_READ_*, 0 none.  O(1)) */
int inv_opt_tail_reading(int t)
{
  return tail_why && t >= 0 && t < tail_why_count ? tail_why[t] : 0;
}

static const InvTailCall *next_call(int kind)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != kind )
    return 0;
  return &trace[trace_at++];
}

int inv_opt_tail_member(const unsigned int *first, int value, const InvTailJoin *joins, int join_count, const InvTailPred *preds, const InvTailMatch *matches,
                        const InvTailCall *calls, int count)
{
  const unsigned int *block;
  unsigned int number = 0;
  int j, changes = 0, flag = 0;
  trace = calls, trace_count = count, trace_at = 0;
  /* the numbering: the old blocks 1, 2, ... in order, the split ones 0 */
  for ( block = first; block; block = (const unsigned int *)block[0] )
    if ( block[14] && block[14] != ++number )
      return 0;
  if ( !opt_2e_tail )
    return !value && !join_count && !count;
  for ( j = 0; j < join_count; ++j )
  {
    const InvTailJoin *join = &joins[j];
    const InvTailPred *p = preds + join->first_pred;
    int a, b, m, split_count = 0;
    unsigned int branch = 0;
    /* the finding: each first predecessor against the later-numbered ones */
    for ( a = 0; a < join->pred_count; ++a )
    {
      unsigned int best[8];
      int e = p[a].exit_kind;
      if ( !p[a].block || p[a].block == join->join || !(e == 1 || e == 2 || e == 4 || e == 6) || (p[a].flag6 & 1) )
        continue;
      best[1] = 0;
      for ( b = 0; b < join->pred_count; ++b )
      {
        const InvTailCall *c;
        if ( !p[b].block || p[b].block == join->join || p[b].number <= p[a].number )
          continue;
        if ( !(c = next_call(INV_TAIL_FIND)) || c->a != (unsigned int)p[a].block || c->b != (unsigned int)p[b].block )
          return 0;
        if ( c->extent[1] && (best[1] < c->extent[1] || (best[1] == c->extent[1] && best[7] < c->extent[7])) )
          memcpy(best, c->extent, sizeof(best));
      }
      if ( best[1] )
      {
        const InvTailCall *c = next_call(INV_TAIL_RECORD);
        if ( !c || memcmp(c->extent + 1, best + 1, 7 * sizeof(unsigned int)) )
          return 0;
      }
    }
    /* the merging: the groups' matches in order */
    for ( m = join->first_match; m < join->first_match + join->match_count; ++m )
    {
      const InvTailMatch *x = &matches[m];
      const InvTailCall *c;
      if ( x->group_start )
        split_count = 0;
      if ( x->words[1] != (unsigned int)split_count )
      {
        if ( !(c = next_call(INV_TAIL_SPLIT)) || c->a != x->words[5] || c->b != x->words[6] )
          return 0;
        branch = c->value, split_count = (int)x->words[1];
      }
      if ( !(c = next_call(INV_TAIL_REDIRECT)) || c->a != x->words[2] || c->b != x->words[3] || c->extent[0] != branch )
        return 0;
    }
    if ( join->groups )
      changes = 1, flag |= join->svstk != 0;
  }
  return trace_at == trace_count && value == changes && (!flag || (save_stack_flags_tail & 1));
}

static int tail_through_empty(const InvOwnerInput *in, int s);
/* (where edge e of statement q goes for the tails: past the statements an earlier round emptied (tail_through_empty),
   none (-1) from such a statement, which is no predecessor: the recorded example's `example_symbol (..., 0x1D)` tail emptied,
   its jumps then going on into `example_symbol ();`, the statement falling into it the one before the emptied tail (switch
   opt_tail_empty_predecessors).  O(the statements passed)) */
static int tail_edge(const InvOwnerInput *in, int q, int e)
{
  int g, code = 0;
  if ( inv_rules_off("opt_tail_empty_predecessors") )
    return in->successors[2 * q + e];
  for ( g = in->first[q]; g < in->first[q + 1] && !code; ++g )
    code = in->line[g][0] == '\t';
  return code ? tail_through_empty(in, in->successors[2 * q + e]) : -1;
}

/* the statements' ends and predecessors for the tails (inv_opt_tail_generate, _jumps): jump[s] 1 a jump, 2 a
   conditional branch, 0 none; push_end[s] its last line before a jump an argument's push; count[t] the predecessors
   jumping or falling into t; bad[t] a conditional branch to it, or no label, or (evidence) no call in t or a predecessor
   not ending in a push; tail_of -1.  O(statements + lines) */
static void tail_flow(const InvOwnerInput *in, const char (*labels)[64], int *count, int *bad, int *push_end, int *jump, int evidence)
{
  int n = in->statements, s, q, e, empty = 0, labelled = 0;
  for ( s = 0; s < n; ++s )
  {
    unsigned int read, written, parts, written_parts;
    int load, call = 0, made = 0, last = -1, before = -1, cc;
    char label[64];
    for ( q = in->first[s]; q < in->first[s + 1]; ++q )
      if ( in->line[q][0] == '\t' )
      {
        before = last, last = q;
        made |= inv_split_calls_line_registers(in->line[q], &read, &written, &parts, &written_parts, &load, &call) >= 0 && call;
      }
    /* (a label of the statements an earlier round emptied right before it its own: their jumps go on into it) */
    labelled = labels[s][0] || (empty && labelled && !inv_rules_off("opt_tail_empty_predecessors"));
    empty = last < 0;
    jump[s] = last >= 0 && inv_lines_branch(in->line[last], &cc, label) ? (cc == 11 ? 1 : 2) : 0;   /* (1 a jump, 2 a conditional branch) */
    if ( jump[s] == 1 )
      last = before;
    push_end[s] = last >= 0 && inv_split_calls_line_push(in->line[last]) > 0;
    bad[s] = !(labelled && (made || (!evidence && last >= 0)));
  }
  /* (the predecessors counted over the statements' edges: a jump's and a fall's; a conditional branch's target refused) */
  for ( q = 0; q < n; ++q )
    for ( e = 0; e < 2; ++e )
    {
      int to = tail_edge(in, q, e);
      if ( to >= 0 && e == 1 && jump[q] != 1 )
        bad[to] = 1;   /* (a conditional branch to it) */
      else if ( to >= 0 )
        ++count[to], bad[to] |= (evidence && !push_end[q]) || (jump[q] == 2 && (evidence || inv_rules_off("opt_tail_whole_block")));
        /* (a conditional branch's fall: opt_tail compares no predecessor ending so (kind 3), the join's; but find_extent
           0047ddb4's match may take P2 whole, split_tail 0047d9bd then leaving P2 an empty block falling into the
           branch block (its first action the merge's: before_merge 0), so the jumps' readings take a block a
           conditional branch falls into (the recorded example's case 1, its loop's test falling into `Beep (1000);
           break;`, case 0's copy redirected there; switch opt_tail_whole_block)) */
    }
}

/* a statement naming a string literal (an operand's address the image's STRING rows begin at, inv_gen_string_at): emit
   gives each literal of the source its own data (two `"PASS"` two literals, traced: no pooling), so two copies of a
   tail never name one literal and a merged tail names none.  O(lines x log strings) */
static int tail_literal(const InvOwnerInput *in, int s)
{
  const char *p;
  int q;
  for ( q = in->first[s]; q < in->first[s + 1]; ++q )
    for ( p = in->line[q]; (p = strstr(p, "0x")) != 0; p += 2 )
      if ( inv_gen_string_at((unsigned int)strtoul(p + 2, 0, 16)) )
        return 1;
  return 0;
}

/* the tails' blocks and the nested merges (inv_opt_tail_generate, _jumps): tail_end[t] (when given) the last statement
   of the block split_tail made from t: the statements SDS debug records's line marks cut it into, to its jump; a block falling on
   keeps t alone (the join it fell into has no label once its predecessors all go through the tail: where the tail ended
   is lost); no return (its value's statement the core's alone) nor a statement naming a string literal (tail_literal: the
   join's code past the tail), nor a block whose jump goes back (a loop's end: its one jump back kept); none of it without
   block (switch opt_tail_block).  With tail_of: a predecessor inside a tail going back this
   round makes the tail it goes to (a nested merge's) the next round's, for every predecessor (an emptied tail some
   branch still reaches would fall into what follows it); the count of predecessors given none so.  O(statements) */
static int tail_return_value(const InvOwnerInput *in, int s);
/* (a statement ending in a jump to the exit after a value's load (its line before the jump writing D0, not by a call): a
   return statement's, `return 1;`.  O(its lines)) */
static int tail_value_exit(const InvOwnerInput *in, int s)
{
  unsigned int read, written, parts, written_parts;
  int g, last = -1, before = -1, cc, load, call = 0;
  char label[64];
  for ( g = in->first[s]; g < in->first[s + 1]; ++g )
    if ( in->line[g][0] == '\t' )
      before = last, last = g;
  return last >= 0 && before >= 0 && inv_lines_branch(in->line[last], &cc, label) && cc == 11 && in->successors[2 * s] < 0
         && in->successors[2 * s + 1] < 0 && inv_split_calls_line_registers(in->line[before], &read, &written, &parts, &written_parts, &load, &call) >= 0
         && !call && (written & 1u);
}
/* (a statement ending in a jump to the exit after no value's load (its line before the jump no D0 load, or none): a void
   return's, the statement's own code before it.  O(its lines)) */
static int tail_lone_exit(const InvOwnerInput *in, int s)
{
  unsigned int read, written, parts, written_parts;
  int g, last = -1, before = -1, cc, load, call = 0;
  char label[64];
  for ( g = in->first[s]; g < in->first[s + 1]; ++g )
    if ( in->line[g][0] == '\t' )
      before = last, last = g;
  if ( last < 0 || !inv_lines_branch(in->line[last], &cc, label) || cc != 11 || in->successors[2 * s] >= 0 || in->successors[2 * s + 1] >= 0
       || (label[0] == '_' && !strspn(label + 1, "0123456789")) )
    return 0;   /* (a jump to another function's symbol (`asm (" BRA _Task_Mngr")`, the core's external jump) no exit of
                   the function: opt_tail merges no asm statement's text (traced: the original compiler trace
                   analysis/phase12/traces/external-jump-v1.txt), so no tail takes it in; the recorded example's one jump to example_symbol
                   after the arms' merged `HWD.Index++`.  A C name after the `_` never starts with a digit, the compiler's
                   own labels `_12` do: those are the function's exit) */
  return before < 0 || inv_rules_off("opt_tail_void_return_statement")
         ? before < 0
         : !(inv_split_calls_line_registers(in->line[before], &read, &written, &parts, &written_parts, &load, &call) >= 0 && !call && (written & 1u));
}
/* split_tail 0047d9bd's straight block at s, cut by source marks into
   statements: stop at a branch, a new target label or a literal belonging to
   another source occurrence. Shared by the ordinary and mixed-edge readings.
   O(statements + lines) time, O(1) memory. */
static int tail_linear_end(const InvOwnerInput *in, const char (*labels)[64], const int *jump, int s)
{
  int m = s;
  while ( !jump[m] && m + 1 < in->statements && !labels[m + 1][0] && jump[m + 1] != 2
          && !(jump[m + 1] == 1 && in->successors[2 * (m + 1) + 1] < 0) && !tail_literal(in, m + 1) )
    ++m;
  return m;
}

/* (the tails' blocks above: each labelled statement's block, a void return's lone jump its own; label_end 1 the block falling
   into a labelled statement to its end, 2 also into the exit.  O(statements + lines)) */
static int tail_blocks(const InvOwnerInput *in, const char (*labels)[64], const int *count, int *bad, int *push_end, const int *jump,
                       int *tail_of, int *tail_end, int no_block, int label_end)
{
  int n = in->statements, s, q, dropped = 0;
  char *back = calloc((unsigned int)n + 1, 1);   /* (a loop's head: a branch back to it; no block, the copy would go into
                                                    the loop's end) */
  for ( q = 0; back && tail_end && q < n; ++q )
    if ( jump[q] == 1 && in->successors[2 * q + 1] >= 0 && in->successors[2 * q + 1] <= q )
      back[in->successors[2 * q + 1]] = 1;
  for ( s = 0; back && tail_end && s < n; ++s )
  {
    int m = s;
    if ( count[s] >= 2 && !bad[s] && !no_block && !back[s] )
      m = tail_linear_end(in, labels, jump, s);
    if ( count[s] >= 2 && !bad[s] && !no_block && !back[s] && !jump[m] && m + 1 < n && !labels[m + 1][0] && tail_lone_exit(in, m + 1)
         && !tail_return_value(in, m) && !inv_rules_off("opt_tail_void_return") )
      ++m;   /* (a void return, its own statement a lone jump to the exit, after a statement loading no value: the block's
                own jump (cases sharing `f (); return;`: traced: the original compiler trace
                analysis/phase12/traces/void-return-tail-v1.txt; the recorded example's example_symbol (); switch
                opt_tail_void_return)) */
    else if ( count[s] >= 2 && !bad[s] && !no_block && !back[s] && !jump[m] && m + 1 < n && !labels[m + 1][0] && tail_value_exit(in, m + 1)
              && !tail_return_value(in, m) && !inv_rules_off("opt_tail_value_return") )
      ++m;   /* (a value's return, its own statement after the block's last: the arms' `...; return 1;` merged whole, the
                copies read as returns (inv_opt_tail_generate_rows' TOEXIT); traced: the original compiler trace
                analysis/phase12/traces/return-join-v1.txt; the recorded example's `example_symbol (); return 1;`;
                switch opt_tail_value_return) */
    tail_end[s] = (jump[m] == 1 && (in->successors[2 * m + 1] < 0 || in->successors[2 * m + 1] > m || !inv_rules_off("opt_tail_back_tails")))
                  || (label_end && !jump[m] && m > s && m + 1 < n && labels[m + 1][0] && !inv_rules_off("opt_tail_fall_label"))
                  || (label_end == 2 && !jump[m] && m > s && in->successors[2 * m] < 0 && !inv_rules_off("opt_tail_fall_exit")) ? m : s;
      /* (a block falling into the function's exit: the last block's end, split_tail's tail the whole of it, each copy
         then a return (the recorded example's `example_symbol (); ...; Beep (1024);`, the first of its two nested merges, the
         sprintf's push tail the second, taken back the round before; the jumps' readings alone, label_end 2: the
         conditional copies' blocks end as before; switch opt_tail_fall_exit)) */
      /* (its jump back, a loop's end: the block too, its copies' jumps continues of the loop (the recorded example's commands
         each `...; continue;` as the loop's end, an else-if chain then; traced: the original compiler trace
         analysis/phase12/traces/back-tail-v1.txt, where the arms read as an if / else chain, the live test on
         the recorded example's own C; switch opt_tail_back_tails; without it the loop's one jump back kept);
         a block falling into a labelled statement, a join
         other jumps reach: the original block's end, which split_tail's tail keeps (the recorded example's case 12 tail
         falling into the switch's end; the merges without a push alone, label_end; switch opt_tail_fall_label)) */
  }
  free(back);
  if ( !tail_of )
    return 0;
  memset(push_end, 0, sizeof(int) * (unsigned int)n);
  for ( q = 0; q < n; ++q )
    if ( tail_of[q] >= 0 )
      push_end[tail_of[q]] = 1;
  for ( s = 0; s < n; ++s )
    for ( q = s; push_end[s] && q <= (tail_end ? tail_end[s] : s); ++q )
      if ( tail_of[q] >= 0 )
        bad[tail_of[q]] = 2;
  for ( q = 0; q < n; ++q )
    if ( tail_of[q] >= 0 && bad[tail_of[q]] == 2 )
      tail_of[q] = -1, ++dropped;
  return dropped;
}

/* The generating direction (the decompiler, Phase 12 task 12): opt_tail inverted at the lines.  With opt_2e each join
   (a numbered block with two predecessors at least, find_block_predecessors' +0x60 chunks) has every predecessor ending
   in a jump or a fall (exit kinds 1, 2, 4, 6: not a conditional branch's, 3) compared with the later ones (find_extent
   0047ddb4: their identical last actions); the longest match is split off into a new branch point (split_tail
   0047d9bd) every matching predecessor is redirected to (redirect_tail 0047dae9).  At the lines that branch point is a
   statement with a label all of whose predecessors jump (BRA) or fall into it, two at least, none by a conditional
   branch.  Where the match began is lost (find_extent's extent: how many actions the predecessors shared): a C
   statement leaves no argument pushed, so a predecessor ending in an argument's push (inv_split_calls_line_push: before
   its jump, or its last line when it falls) had the call in its tail, and the labelled statement making the call is
   taken as that tail, as SDS debug records's line marks bound it (the original compiler trace opt_tail).  tail_of[q]: the
   statement whose lines go back into predecessor q (before its jump, or after its last line when it falls), -1 none;
   the count of predecessors with a tail.  The tail is the whole block split_tail made (switch opt_tail_block): from the
   label on, the statements SDS debug records's line marks cut it into, to its jump; a conditional branch ends a block, so none
   inside (the predecessors end in a jump or a fall); a block falling into the next statement keeps the labelled
   statement alone (the join it fell into has no label once its predecessors all go through the tail: where the tail
   ended is lost): tail_end[t] its last statement (when given; t itself without the switch).  The statements' flow from in->successors
   (inv_lines_statement_flow).  O(statements + lines) time, O(statements) memory */
/* (a join's place against the key.  O(1)) */
static int joins_by_place(const void *key, const void *element)
{
  int k = *(const int *)key, p = ((const InvStatementJoin *)element)->place;
  return (k > p) - (k < p);
}
/* a jump from `from` to `to` a construct's (its join's place among the joins, `from` inside the construct; `also` too
   when not negative) or the exit's.  O(log joins + the joins at that place) */
static int tail_jump_within(const InvStatementJoin *join, int joins, const int *place, int from, int to, int also);
static int tail_jump_made(const InvStatementJoin *join, int joins, const int *place, int from, int to)
{
  return tail_jump_within(join, joins, place, from, to, -1);
}
/* (the jump above, `also` inside the construct too.  O(log joins + the joins at that place)) */
static int tail_jump_within(const InvStatementJoin *join, int joins, const int *place, int from, int to, int also)
{
  const InvStatementJoin *hit;
  int key;
  if ( to < 0 )
    return 1;   /* (the exit: a return) */
  key = place[to];
  if ( !(hit = joins > 0 ? bsearch(&key, join, (unsigned int)joins, sizeof(InvStatementJoin), joins_by_place) : 0) )
    return 0;
  while ( hit > join && hit[-1].place == key )
    --hit;
  for ( ; hit < join + joins && hit->place == key; ++hit )
    if ( hit->lo <= from && from <= hit->hi && (also < 0 || (hit->lo <= also && also <= hit->hi)) )
      return 1;
  return 0;
}
/* (a conditional branch no construct makes, by its target: the join gotos' order.  O(1)) */
typedef struct { int target, from; } TailGoto;
static int gotos_by_target(const void *a, const void *b)
{
  const TailGoto *x = a, *y = b;
  return x->target != y->target ? (x->target > y->target) - (x->target < y->target) : (x->from > y->from) - (x->from < y->from);
}
/* (bsearch's key: the target alone.  O(1)) */
static int goto_target(const void *a, const void *b)
{
  int x = ((const TailGoto *)a)->target, y = ((const TailGoto *)b)->target;
  return (x > y) - (x < y);
}

/* (a conditional branch no construct makes (list, k, by target) to statement m + 1 from inside the construct whose jump
   q's to t is: the join reading's goto past the block t .. m, opt_tail's merged arms' end the evidence.  O(log k + the
   gotos at m + 1 x log joins)) */
static int tail_goto_past(const InvStatementJoin *join, int joins, const int *place, const TailGoto *list, int k, int q, int t, int m)
{
  TailGoto key;
  const TailGoto *hit;
  key.target = m + 1;
  for ( hit = k > 0 ? bsearch(&key, list, (unsigned int)k, sizeof(TailGoto), goto_target) : 0; hit && hit > list && hit[-1].target == key.target; --hit )
    ;
  for ( ; hit && hit < list + k && hit->target == key.target; ++hit )
    if ( tail_jump_within(join, joins, place, hit->from, t, q) )
      return 1;   /* (the goto inside the construct the jump to t is) */
  return 0;
}
/* (the tails above.  O(statements log statements + lines + cases) time, O(statements + cases) memory) */
int inv_opt_tail_generate(const InvOwnerInput *in, const char (*labels)[64], int *tail_of, int *tail_end)
{
  int n = in->statements, *count = calloc((unsigned int)n + 1, sizeof(int)), *bad = calloc((unsigned int)n + 1, sizeof(int));
  int *push_end = calloc((unsigned int)n + 1, sizeof(int)), *jump = calloc((unsigned int)n + 1, sizeof(int)), q, e, found = 0;
  if ( !count || !bad || !push_end || !jump )
    return free(count), free(bad), free(push_end), free(jump), -1;
  memset(tail_of, 0xff, sizeof(int) * (unsigned int)n);
  free(tail_kept), tail_kept = 0, tail_kept_count = 0;   /* (no tail kept in place: the jumps variant's goto tails only) */
  free(tail_why), tail_why = 0, tail_why_count = 0;   /* (the readings: the jumps variant's) */
  tail_flow(in, labels, count, bad, push_end, jump, 1);
  for ( q = 0; q < n; ++q )
    for ( e = 0; e < 2; ++e )
    {
      int to = tail_edge(in, q, e);
      if ( to >= 0 && (e == 0 || jump[q] == 1) && !bad[to] && count[to] >= 2 )
        tail_of[q] = to, ++found;
    }
  found -= tail_blocks(in, labels, count, bad, push_end, jump, tail_of, tail_end, inv_rules_off("opt_tail_block"), 0);
  /* (a block past the labelled statement only where a predecessor's jump into it is no construct's (inv_statement_joins):
     where each is a break, a continue or an if's join the statement alone takes the jumps back, the constructs kept) */
  for ( q = 0; tail_end && q < n; ++q )
    if ( tail_of[q] >= 0 && tail_end[tail_of[q]] > tail_of[q] )
      break;
  if ( tail_end && q < n )
  {
    InvStatementJoin *join = 0;
    TailGoto *list = malloc(sizeof(TailGoto) * ((unsigned int)n + 1));
    int joins = inv_statement_joins(in, labels, &join), t, k = 0, j;
    memset(push_end, 0, sizeof(int) * (unsigned int)n);
    inv_statement_places(in, count);   /* (count: the places now) */
    for ( q = 0; list && joins >= 0 && q < n; ++q )
      if ( jump[q] == 2 && (j = in->successors[2 * q + 1]) > q && !tail_jump_made(join, joins, count, q, j) )
        list[k].target = j, list[k++].from = q;
    if ( list )
      qsort(list, (unsigned int)k, sizeof(TailGoto), gotos_by_target);
    for ( q = 0; q < n; ++q )
      if ( (t = tail_of[q]) >= 0 && jump[q] == 1 && in->successors[2 * q + 1] == t
           && (joins < 0 || !tail_jump_made(join, joins, count, q, t)
               || (list && (tail_value_exit(in, tail_end[t]) || tail_lone_exit(in, tail_end[t]))
                   && tail_goto_past(join, joins, count, list, k, q, t, tail_end[t]) && !inv_rules_off("opt_tail_block_gotos"))) )
        push_end[t] = 1;   /* (a jump into the tail no construct's; or the construct's (an if / else's over its else, the
                              block at its join) with a goto inside it past the block, the block ending in a return (each
                              copy then leaves by it; a block going on, the recorded example's switch's `example_symbol (...); goto`,
                              stays at the join): the join reading's goto, opt_tail's merged arms' end (the recorded example's `sprintf (Gstr, ...); example_symbol (); return 1;`
                              each arm's, the second arm's tests going past it to `return 0`; traced: the original compiler trace
                              return_join.c, analysis/phase12/traces/return-join-v1.txt; switch opt_tail_block_gotos)) */
    for ( t = 0; t < n; ++t )
      if ( !push_end[t] )
        tail_end[t] = t;
    free(join), free(list);
  }
  free(count), free(bad), free(push_end), free(jump);
  return found;
}

/* (a statement whose last line loads D0, not by a call: a return value's, a return statement the return-copies reading
   takes (inv_opt_tail_return_tails), no exit tail.  O(its lines)) */
static int tail_return_value(const InvOwnerInput *in, int s)
{
  unsigned int read, written, parts, written_parts;
  int g, last = -1, load, call = 0;
  for ( g = in->first[s]; g < in->first[s + 1]; ++g )
    if ( in->line[g][0] == '\t' )
      last = g;
  return last >= 0 && inv_split_calls_line_registers(in->line[last], &read, &written, &parts, &written_parts, &load, &call) >= 0 && !call
         && (written & 1u);
}
/* (where a jump to statement s goes: past the statements with no line of code, an earlier round's emptied tails, to the
   first with code, or the exit (-1): a tail taken back leaves its label falling on into what followed it, a nested
   merge's outer tail jumping there jumping on (the recorded example's `example_symbol` tail jumping to the emptied
   `HWD.Index += 1;` before the exit: traced: the original compiler trace analysis/phase12/traces/
   nested-tail-v1.txt; switch opt_tail_nested_tails).  O(statements)) */
static int tail_through_empty(const InvOwnerInput *in, int s)
{
  int g, code;
  while ( s >= 0 && !inv_rules_off("opt_tail_nested_tails") )
  {
    for ( code = 0, g = in->first[s]; g < in->first[s + 1] && !code; ++g )
      code = in->line[g][0] == '\t';
    if ( code || in->successors[2 * s + 1] >= 0 )
      break;
    s = in->successors[2 * s];
  }
  return s;
}
/* (a statement of the source's own that is a lone jump: one line, a BRA, its own mark (SDS debug records's source line): an else's
   jump over its arm, a break, continue or goto written so: no predecessor of a tail falling into a join (a redirect
   jumping into a tail with a jump of its own may keep the removed copy's mark: the recorded example' case 1); the recorded example
   Final_Data's `BRA L1F930` at line 2372, an if / else's join with a goto inside, falling into the loop's step (traced:
   the original compiler trace analysis/phase12/traces/lone-jump-v1.txt; switch opt_tail_lone_jump).  O(its lines)) */
static int tail_lone_jump(const InvOwnerInput *in, int s)
{
  int g, code = 0;
  for ( g = in->first[s]; g < in->first[s + 1]; ++g )
    code += in->line[g][0] == '\t';
  return code == 1 && in->source_line && in->source_line[s] > 0;
}
/* (statement s's code its jump alone: one code line.  O(its lines)) */
static int tail_jump_alone(const InvOwnerInput *in, int s)
{
  int q, code = 0;
  for ( q = in->first[s]; q < in->first[s + 1]; ++q )
    code += in->line[q][0] == '\t';
  return code == 1;
}
/* ---------- opt_tail 0047d3a0 inverted whole: the generating direction ----------
   Forward (fold_branches 00441788's round, `do { opt_fold ...; opt_tail } while (tail changed)`): at each join J (two
   predecessors at least) every predecessor ending in a fall, a jump, a return or a test (exits 1, 2, 6, 4) is matched
   with the later-numbered ones (find_extent 0047ddb4: their identical last actions); per match group split_tail
   0047d9bd cuts the later block at the match (the branch block T: no number, that block falling into it, its exit T's)
   and redirect_tail 0047dae9 makes each earlier one a jump to T (its tail's code removed, its labels moved to T's head);
   the next round's opt_fold threads jumps to an emptied block (mask 0x200) and folds `Bcc skip; BRA T; skip:` into `Bcc
   T` (fold_branches).  At the lines: a branch block t .. m (tail_blocks: SDS debug records's marks cut it), the statements jumping,
   falling or branching into it, each a redirect (its copy goes back) or the source's own jump: only that is lost
   (the original compiler trace opt_tail).  The readings below decide it, one list per kind of predecessor, each its
   switch: the push evidence first (inv_opt_tail_generate: a predecessor ending in an argument's push had the call in its
   tail), then a jump's (tail_jump_reading's), then a folded conditional branch's (tail_branch_reading's).  The round's
   flow, constructs and gotos are built once (TailScene); the reading that took each block is kept (tail_why,
   inv_opt_tail_reading). */

/* (a round's scene: the jumps' flow (tail_flow without the push evidence), the blocks (tail_blocks), the statements'
   places and constructs' joins (inv_statement_joins), the conditional branches' targets, the gotos by target) */
typedef struct
{
  const InvOwnerInput *in;
  const char (*labels)[64];
  int n, joins, gotos, all_gotos, all_jumps;   /* (all_gotos: the jumps and branches no construct makes in the whole function,
                                                  inv_statement_gotos; all_jumps: the jumps alone, inv_statement_jump_gotos) */
  int *count, *bad, *push_end, *jump, *place, *branched, *tail_end, *chain, *chain_tried;   /* (chain: tail_chain_of's keys,
                                         generate_jumps'; chain_tried: t + 1 a chain's copies refused for, by key) */
  InvStatementJoin *join;
  TailGoto *goto_list;
  int *jump_first, *jump_next, *source_before, *source_after;
  char exit_label[64];
} TailScene;
/* (the scene's arrays freed.  O(1)) */
static void tail_scene_close(TailScene *sc)
{
  free(sc->count), free(sc->bad), free(sc->push_end), free(sc->jump), free(sc->place), free(sc->branched), free(sc->join), free(sc->goto_list);
  free(sc->chain), free(sc->chain_tried);
  free(sc->jump_first), free(sc->jump_next), free(sc->source_before), free(sc->source_after);
  memset(sc, 0, sizeof(*sc));
}
/* (the scene above for in, its blocks into tail_end; 0 no memory.  O(statements log statements + lines + cases) time,
   O(statements + cases) memory) */
static int tail_scene_open(TailScene *sc, const InvOwnerInput *in, const char (*labels)[64], int *tail_end)
{
  int n = in->statements, q, t, j;
  memset(sc, 0, sizeof(*sc));
  sc->in = in, sc->labels = labels, sc->n = n, sc->tail_end = tail_end;
  sc->count = calloc((unsigned int)n + 1, sizeof(int)), sc->bad = calloc((unsigned int)n + 1, sizeof(int));
  sc->push_end = calloc((unsigned int)n + 1, sizeof(int)), sc->jump = calloc((unsigned int)n + 1, sizeof(int));
  sc->place = calloc((unsigned int)n + 1, sizeof(int)), sc->branched = calloc((unsigned int)n + 1, sizeof(int));
  sc->goto_list = malloc(sizeof(TailGoto) * ((unsigned int)n + 1));
  sc->jump_first = malloc(sizeof(int) * ((unsigned int)n + 1)), sc->jump_next = malloc(sizeof(int) * ((unsigned int)n + 1));
  sc->source_before = calloc((unsigned int)n + 1, sizeof(int)), sc->source_after = calloc((unsigned int)n + 1, sizeof(int));
  if ( !sc->count || !sc->bad || !sc->push_end || !sc->jump || !sc->place || !sc->branched || !sc->goto_list
       || !sc->jump_first || !sc->jump_next || !sc->source_before || !sc->source_after
       || (sc->joins = inv_statement_joins(in, labels, &sc->join)) < 0 )
    return tail_scene_close(sc), 0;
  inv_statement_places(in, sc->place);
  tail_flow(in, labels, sc->count, sc->bad, sc->push_end, sc->jump, 0);
  tail_blocks(in, labels, sc->count, sc->bad, sc->push_end, sc->jump, 0, tail_end, 0, 2);   /* (2: the jumps' readings, a block
                                                                                              falling into the exit theirs) */
  memset(sc->jump_first, 0xff, sizeof(int) * ((unsigned int)n + 1));
  for ( q = 0, j = 0; q < n; ++q )
  {
    if ( in->source_line && in->source_line[q] > 0 )
      j = in->source_line[q];
    sc->source_before[q] = j;
  }
  for ( q = n - 1, j = 0; q >= 0; --q )
  {
    sc->source_after[q] = j;
    if ( in->source_line && in->source_line[q] > 0 )
      j = in->source_line[q];
  }
  for ( q = 0; q < n; ++q )
  {
    if ( sc->jump[q] == 1 && (t = tail_edge(in, q, 1)) >= 0 )
      sc->jump_next[q] = sc->jump_first[t], sc->jump_first[t] = q;
    if ( sc->jump[q] && in->successors[2 * q + 1] < 0 && !sc->exit_label[0] )
    {
      int g = in->first[q + 1] - 1, cc;
      char label[64];
      while ( g >= in->first[q] && in->line[g][0] != '\t' )
        --g;
      if ( g >= in->first[q] && inv_lines_branch(in->line[g], &cc, label)
           && !(label[0] == '_' && !strspn(label + 1, "0123456789")) )
        snprintf(sc->exit_label, sizeof(sc->exit_label), "%s", label);
    }
    if ( sc->jump[q] == 2 && (t = tail_edge(in, q, 1)) >= 0 )
      sc->branched[t] = 1;   /* (a conditional branch to t: a conditional tail's, inv_opt_tail_generate_conds) */
    if ( sc->jump[q] == 2 && (j = in->successors[2 * q + 1]) > q && !tail_jump_made(sc->join, sc->joins, sc->place, q, j) )
      sc->goto_list[sc->gotos].target = j, sc->goto_list[sc->gotos++].from = q;
  }
  qsort(sc->goto_list, (unsigned int)sc->gotos, sizeof(TailGoto), gotos_by_target);
  sc->all_gotos = inv_statement_gotos(in, labels), sc->all_jumps = inv_statement_jump_gotos(in, labels);
  return 1;
}

/* (operand k (0 the first, 1 the second) of a code line's operands split at the commas outside parentheses, into out; 0
   none.  O(the line)) */
static int tail_operand(const char *line, int k, char *out, int size)
{
  const char *p = line[0] == '\t' ? strchr(line + 1, '\t') : 0;
  int depth = 0, n = 0;
  if ( !p )
    return 0;
  for ( ++p; *p && k > 0; ++p )
  {
    depth += (*p == '(') - (*p == ')');
    k -= *p == ',' && !depth;
  }
  for ( depth = 0; *p && *p != '\t' && *p != ';' && !(*p == ',' && !depth) && n + 1 < size; ++p )
    depth += (*p == '(') - (*p == ')'), out[n++] = *p;
  out[n] = 0;
  return n > 0;
}
/* (the copy of t .. m reading the memory q's last line before its jump writes: one statement's lines then, the store's
   value read back after the junction, which the core reads as one assignment (the recorded example's `Gaverage1 =
   ...;` then the copy's `Gdata.gravity = Gaverage1;`); a register's write none (the junction forgets registers); a store
   through an address register the copy loads again before reading it none (the copy's operand then another place:
   the recorded example's `*SPCR0 = 0x8111` through A0, the copy's `MOVE.L D5,A0; CLR.W (A0)` *SPCR1's; switch
   opt_tail_reads_rebased).  O(the lines of q and of t .. m)) */
static int tail_reads_written(const InvOwnerInput *in, int q, int t, int m)
{
  char written[64], read[64], named[64];
  const char *base;
  unsigned int rd, wr, rp, wp;
  int g, last = -1, before = -1, cc, load, call, address = -1;
  for ( g = in->first[q]; g < in->first[q + 1]; ++g )
    if ( in->line[g][0] == '\t' )
      before = last, last = g;
  if ( last >= 0 && inv_lines_branch(in->line[last], &cc, read) )
    last = before;   /* (its line before the jump) */
  if ( last >= 0 && (strstr(in->line[last], "\tBSR\t") || strstr(in->line[last], "\tJSR\t")) )
    return inv_rules_off("opt_tail_call_helpers") || (sscanf(in->line[last], "\t%*[BJ]SR\t%63s", read) == 1 && inv_inst_helper(read, &cc, &before));
    /* (a call last: an internal function's (inst's template calls, inv_inst_helper: __divd's result stored through its
       last pushed address, the recorded example's Gaverage1 the copy's __dtos reads, the core's one assignment); an
       ordinary function's (sprintf into Gstr, `JSR (A2)`) stores nothing the core reads back as an assignment
       (the recorded example's example_symbol () before case 0's copy, the recorded example's sprintf before `example_symbol ()`;
       switch opt_tail_call_helpers) */
  if ( last < 0 || !tail_operand(in->line[last], 1, written, sizeof(written))
       || ((written[0] == 'D' || written[0] == 'A') && written[1] >= '0' && written[1] <= '7' && !written[2]) || !strncmp(written, "FP", 2) )
    return 0;
  snprintf(named, sizeof(named), "%s", written), inv_lines_register_names(named);   /* (a placeholder "&I&" its name) */
  if ( (base = strstr(named, "(A")) && base[2] >= '0' && base[2] <= '7' && !inv_rules_off("opt_tail_reads_rebased") )
    address = 8 + base[2] - '0';   /* (the store's address register, A0-A7 bits 8-15 of inv_split_calls_line_registers) */
  for ( g = in->first[t]; g < in->first[m + 1]; ++g )
    if ( in->line[g][0] == '\t' )
    {
      if ( tail_operand(in->line[g], 0, read, sizeof(read)) && !strcmp(read, written) )
        return 1;
      if ( address >= 0 && inv_split_calls_line_registers(in->line[g], &rd, &wr, &rp, &wp, &load, &call) >= 0 && (wr >> address & 1) )
        return 0;   /* (the address register loaded again: the copy's operands another place) */
    }
  return 0;
}
/* (statement t's label: its own, else that of a statement an earlier round emptied right before it (no line of code,
   falling into t: its jumps go on into t, tail_through_empty), the nearest; "" none.  A round's tails taken back leave
   their labels on the emptied statements, the next round's tails after them (the recorded example's example_symbol (14, 221,
   ...) after the sprintf call's emptied LC9E6; switch opt_tail_emptied_labels).  O(the statements passed + their
   lines)) */
static const char *tail_label(const InvOwnerInput *in, const char (*labels)[64], int t)
{
  int g;
  for ( ; t >= 0 && !labels[t][0] && t > 0 && !inv_rules_off("opt_tail_emptied_labels"); --t )
  {
    for ( g = in->first[t - 1]; g < in->first[t] && in->line[g][0] != '\t'; ++g )
      ;
    if ( g < in->first[t] )
      return "";   /* (t - 1 has code: no label of t's) */
  }
  return t >= 0 ? labels[t] : "";
}
/* (a jumping predecessor q of t, the jump an if / else's over its else, t the join, t's own jump forward no construct's:
   the join reading leaves it a goto; opt_tail merged the arms' last statement (arm 1's into arm 3's, its jump over the
   else then the merged block's; t split_tail's block, labelled, the statement falling into it may end in a conditional
   branch: the merge was the join's predecessors'), the copy the source's, the block kept for the statement falling into
   it.  q the jump alone, or its code before the jump writing nothing the copy reads (tail_reads_written; switch
   opt_tail_goto_tails_code: the recorded example's `*PORTF0 = 0;` then the copy `*SPCR0 = 0xA311;`), no mark of its own
   (the source's jump over an else has its line: synthetic-lone-jump.i).  Traced: the original compiler trace analysis/phase12/traces/
   goto-tail-v1.txt (`_85 BRA _15`, arm 3's `_15 CLR.L (A5); BRA _22` past arm 4); the recorded example's `plot_cursor =
   0`; switch opt_tail_goto_tails.  O(log joins + q's lines)) */
static int tail_goto_reading(const TailScene *sc, int q, int t)
{
  const InvOwnerInput *in = sc->in;
  int m = sc->tail_end[t], e;
  return sc->jump[q] == 1 && sc->labels[t][0] && !sc->branched[t] && sc->count[t] >= 2 && m >= t && !(sc->jump[t] == 1 && tail_jump_alone(in, t))
         && !tail_literal(in, t) && (tail_jump_alone(in, q) || (!tail_reads_written(in, q, t, m) && !inv_rules_off("opt_tail_goto_tails_code")))
         && !tail_lone_jump(in, q) && tail_jump_made(sc->join, sc->joins, sc->place, q, t)
         && sc->jump[m] == 1 && !tail_return_value(in, m) && (e = tail_through_empty(in, in->successors[2 * m + 1])) > m
         && !tail_jump_made(sc->join, sc->joins, sc->place, m, e) && !inv_rules_off("opt_tail_goto_tails");
}

/* (a jumping predecessor q of t whose jump no construct makes (a goto of the source or opt_tail's redirect; with the
   construct around the tail's end the redirect gives the same lines): t's own jump its construct's from q
   (TAIL_READ_JUMP), or t falling into the exit, the function's end (a switch's cases sharing their last statement:
   the recorded example's example_symbol (); traced: the original compiler trace analysis/phase12/traces/exit-tail-v1.txt;
   switch opt_tail_exit_tails; TAIL_READ_EXIT), or t falling into a join q's construct reaches, q no lone jump of the
   source's own (switches opt_tail_fall_join, opt_tail_lone_jump; TAIL_READ_FALL_JOIN); TAIL_READ_NONE else.
   O(log joins + the tail's lines)) */
static int tail_copy_room(const InvOwnerInput *in, int q, int t, int m);
static int tail_jump_reading(const TailScene *sc, int q, int t)
{
  const InvOwnerInput *in = sc->in;
  int m = sc->tail_end[t];
  if ( sc->jump[q] != 1 || sc->bad[t] || sc->count[t] < 2 || m < t || tail_literal(in, t) || tail_jump_made(sc->join, sc->joins, sc->place, q, t) )
    return TAIL_READ_NONE;
  if ( sc->jump[m] == 1 && tail_jump_made(sc->join, sc->joins, sc->place, q, tail_through_empty(in, in->successors[2 * m + 1])) )
    return TAIL_READ_JUMP;
  if ( !sc->jump[m] && in->successors[2 * m] < 0 && !tail_return_value(in, m) && !inv_rules_off("opt_tail_exit_tails")
       && (m == t || (sc->count[t] == 2 && (!tail_lone_jump(in, q) || inv_rules_off("opt_tail_lone_exit"))
                      && (inv_rules_off("opt_tail_exit_room") || tail_copy_room(in, q, t, m)))) )
    return TAIL_READ_EXIT;   /* (a block of several statements, opt_tail_fall_exit's: q no lone jump with its own mark, the
                                source's goto (the recorded example' `BRA L1E298` at 1463 over the "full" block; switch
                                opt_tail_lone_exit), and room for q's copy in the marks (tail_copy_room: the recorded example's
                                NO key `goto` past the YES code, 587 .. 589 for seven statements, the source's; switch opt_tail_exit_room);
                                q its only jump: with more the forward's merges come in rounds, one per jump
                                (the recorded example's arms), which one tail does not decompose) */
  if ( !sc->jump[m] && in->successors[2 * m] >= 0 && !tail_return_value(in, m)
       && tail_jump_within(sc->join, sc->joins, sc->place, q, tail_through_empty(in, in->successors[2 * m]), t)
       && (!tail_lone_jump(in, q) || inv_rules_off("opt_tail_lone_jump")) && !inv_rules_off("opt_tail_fall_join") )
    return TAIL_READ_FALL_JOIN;
  return TAIL_READ_NONE;
}

/* (a tail at an if / else's join, the then arm's jump q to it the construct's, the statement J2 right after its block one
   a conditional branch inside that if / else reaches with no construct's jump, the tail falling into J2 or its own jump a
   construct's from the then arm: opt_tail merged the arms' common end, an inner if's skip in an arm going to the arms'
   join J2 past it, or an else-if's false branch to the next test (the jump a goto unless the tail goes back into the
   arms).  The tail one statement: a copy of several, one statement's lines in its predecessor, has no mark between them,
   and a register one of them sets for the next (a variable's) reads as the emission's temporary, no candidate printing
   it (the recorded example's `cram_p = CR0; *cram_p = ...`).  the recorded example's `example_symbol (4, 104, Gstr, Font10x8, 1)`,
   the recorded example's `example_symbol (29, 222, ...)` and its `goto L960E`; traced: the original compiler trace
   analysis/phase12/traces/join-tail-v1.txt, the original compiler trace analysis/phase12/traces/
   chain-tail-v1.txt; switch opt_tail_join_tails.  1 taken, else 0.  O(log gotos + the gotos at J2 x log joins)) */
static int tail_join_goto_reading(const TailScene *sc, int q, int t)
{
  const InvOwnerInput *in = sc->in;
  int m = sc->tail_end[t];
  if ( sc->gotos <= 0 || inv_rules_off("opt_tail_join_tails") || sc->jump[q] != 1 || t <= q || sc->bad[t] || sc->count[t] < 2 || m != t
       || tail_literal(in, t) || m + 1 >= sc->n || sc->jump[m] == 2 || tail_return_value(in, m) || !tail_jump_made(sc->join, sc->joins, sc->place, q, t)
       || (sc->jump[m] && !tail_jump_made(sc->join, sc->joins, sc->place, q, tail_through_empty(in, in->successors[2 * m + 1]))) )
    return 0;
  return tail_goto_past(sc->join, sc->joins, sc->place, sc->goto_list, sc->gotos, q, t, m);
}

/* (room for q's own copy of t .. m in the source lines: opt_tail's merge took the predecessor's statements and their
   line records went with them (to the tail's label, where SDS debug records keeps one `.mark`: trace copy-statements-v1.txt, `.S
   _11,0x23,0xA` .. `0xE`), so their lines are the gap between the mark at or before q and the next statement's; the
   copy's marked statements (its distinct lines) must fit it (the recorded example's 401 .. 415 for case 14's seven;
   the recorded example's then part between 514 and 515 none: its gotos the source's).  O(statements)) */
static int tail_copy_room(const InvOwnerInput *in, int q, int t, int m)
{
  int s, before = -1, after = -1, lines = 0, last = -1;
  if ( !in->source_line )
    return 0;
  for ( s = q; s >= 0 && before < 0; --s )
    before = in->source_line[s] > 0 ? in->source_line[s] : -1;
  for ( s = q + 1; s < in->statements && after < 0; ++s )
    after = in->source_line[s] > 0 ? in->source_line[s] : -1;
  for ( s = t; s <= m; ++s )
    if ( in->source_line[s] > 0 && in->source_line[s] != last )
      ++lines, last = in->source_line[s];
  return before > 0 && after > before && after - before - 1 >= lines;
}

/* (room for q's copy of t .. m unless the marks say there is none: tail_copy_room, or no mark at or before q or after it
   (nothing known).  O(statements)) */
static int tail_room_open(const InvOwnerInput *in, int q, int t, int m)
{
  int s, before = 0, after = 0;
  if ( !in->source_line )
    return 1;
  for ( s = q; s >= 0 && before <= 0; --s )
    before = in->source_line[s];
  for ( s = q + 1; s < in->statements && after <= 0; ++s )
    after = in->source_line[s];
  return before <= 0 || after <= 0 || tail_copy_room(in, q, t, m);
}

/* (statement t named for a reading from q: its own label, or that of an earlier round's emptied statement before it
   (tail_label) when the merge there was its own: several jumps reach t (a join was there, the chains' measure decides:
   tail_chain_copies), or q's one jump with t's mark one of q's lines (between the marks around q: a deleted copy's line
   record at its branch point, SDS debug records's one mark there; the recorded example's example_symbol (29, 222, ...) after the emptied
   L1E6FA marked 1621, the MEMORY_FULL arm's, 1620 .. 1624; synthetic-empty-predecessor.i's after `_252` marked 246, the
   0x4400 arm's own: the sprintf call's merge alone, the example_symbol after the if / else; switch opt_tail_emptied_marks).
   q -1: no jump's.  O(the statements passed + statements)) */
static int tail_named(const TailScene *sc, int q, int t)
{
  const InvOwnerInput *in = sc->in;
  int s, before = 0, after = 0;
  if ( sc->labels[t][0] || !tail_label(in, sc->labels, t)[0] )
    return sc->labels[t][0] != 0;
  if ( sc->count[t] > 2 || inv_rules_off("opt_tail_emptied_marks") )
    return 1;
  if ( q < 0 || !in->source_line || in->source_line[t] <= 0 )
    return 0;
  for ( s = q; s >= 0 && before <= 0; --s )
    before = in->source_line[s];
  for ( s = q + 1; s < in->statements && after <= 0; ++s )
    after = in->source_line[s];
  return before > 0 && after > before && before < in->source_line[t] && in->source_line[t] < after;
}

/* (the construct whose jump from q to t is: the innermost join at t's place whose statements hold q, its index among the
   scene's joins; -1 none.  O(log joins + the joins at that place)) */
static int tail_join_of(const TailScene *sc, int q, int t)
{
  const InvStatementJoin *hit;
  int key, best = -1;
  if ( t < 0 || sc->joins <= 0 )
    return -1;
  key = sc->place[t];
  if ( !(hit = bsearch(&key, sc->join, (unsigned int)sc->joins, sizeof(InvStatementJoin), joins_by_place)) )
    return -1;
  while ( hit > sc->join && hit[-1].place == key )
    --hit;
  for ( ; hit < sc->join + sc->joins && hit->place == key; ++hit )
    if ( hit->lo <= q && q <= hit->hi && (best < 0 || hit->hi - hit->lo < sc->join[best].hi - sc->join[best].lo) )
      best = (int)(hit - sc->join);
  return best;
}

/* (the chain of q's jump to t, its key: the arms of an else-if chain (p the jump to t before q, the next if's test p + 1
   falling into q's then part and branching past q, to the next test or threaded on: `p: BRA t; p + 1: Bcc past q; ...;
   q: BRA t`; the recorded example's `& 0x40` / `& 0x80` arms jumping into the last arm's example_symbol (4, 120, ...), the second
   test's branch threaded to the chain's end) or a switch's cases (the one join at t's place holding them, rep[] its
   first case) break to their end alike; the key the chain's first jump.  chain[] the earlier predecessors' (ascending).
   O(log joins + the joins at that place)) */
static int tail_chain_of(const TailScene *sc, const int *chain, int p, int *rep, int q, int t)
{
  const InvOwnerInput *in = sc->in;
  int j;
  if ( p >= 0 && p + 1 < q && sc->jump[p + 1] == 2 && in->successors[2 * (p + 1)] == p + 2 && in->successors[2 * (p + 1) + 1] > q && chain[p] >= 0 )
    return chain[p];
  if ( (j = tail_join_of(sc, q, t)) < 0 )
    return q;
  return rep[j] < 0 ? (rep[j] = q) : rep[j];
}

static int tail_group_scratch(const TailScene *sc, int t, int m, int on, const char *copy, int extra, int q, int *made, int jumps);
/* (with several jumps into t: the copies of t .. m back into every jumping predecessor of q's chain at once (tail_chain_of;
   the arms breaking to their end alike, opt_tail 0047d3a0's find_extent 0047ddb4 matches their tails all or none: a
   copy in some of them only compiles as none, traced: the original compiler trace analysis/phase12/traces/
   chain-merges-v1.txt), taken when the whole function then has fewer jumps no construct makes (the jumps alone: the
   copies move jumps, and an if / else turned into an if hides its branch into the else part, inv_statement_jump_gotos
   on tail_group_scratch's lines, mj where m's copy goes); take[] 1 the chain's, 2 the other jumps into t (they keep
   theirs, the block kept).  the recorded example's EXTERNAL arm alone in its chain; synthetic-chain-tail.i's inner chain on
   temp (`temp <= 10.0` .. `else`) refused, its first arm's copy alone fewer gotos, the chain's no jump fewer; switch
   opt_tail_chain_copies.  1 taken, 2 taken with other jumps kept, 0 not.  O(statements + lines + statements log
   statements + cases)) */
static int tail_chain_copies(const TailScene *sc, int q, int t, int m, int mj, char *take)
{
  const InvOwnerInput *in = sc->in;
  int n = in->statements, s, extra = 0, gotos, others = 0;
  char *copy;
  if ( sc->chain[q] >= 0 && sc->chain_tried[sc->chain[q]] == t + 1 )
    return 0;   /* (the chain's copies already refused: one measure per chain) */
  if ( !(copy = calloc((unsigned int)n + 1, 1)) )
    return 0;
  for ( s = 0; s < n; ++s )
    if ( sc->jump[s] == 1 && tail_edge(in, s, 1) == t && s < t && (s == q || (sc->chain[q] >= 0 && sc->chain[s] == sc->chain[q])) )
    {
      if ( tail_lone_jump(in, s) || (!tail_jump_alone(in, s) && tail_reads_written(in, s, t, m)) )
        return sc->chain[q] >= 0 && (sc->chain_tried[sc->chain[q]] = t + 1), free(copy), 0;   /* (a member that cannot take
                                                                                   its copy: the chain's none) */
      copy[s] = 1, extra += in->first[m + 1] - in->first[t] + 1;
    }
  if ( (gotos = tail_group_scratch(sc, t, m, mj, copy, extra, -1, 0, 1)) < 0 || gotos >= sc->all_jumps )
    return sc->chain[q] >= 0 && (sc->chain_tried[sc->chain[q]] = t + 1), free(copy), 0;
  for ( s = 0; s < n; ++s )
    if ( copy[s] )
      take[s] = 1;
    else if ( sc->jump[s] == 1 && tail_edge(in, s, 1) == t )
      take[s] = 2, ++others;
  free(copy);
  return 1 + (others > 0);
}

/* (a block P2 left whole: the statement falling into it ends in a conditional branch (tail_flow's opt_tail_whole_block).
   An if / else whose else part ends in a loop's test before the join gives the same lines (no merge), so the readings
   leave such a block to the constructs' check by the whole function's gotos alone, with room for q's copy in the marks
   (tail_copy_room; the recorded example refused, the recorded example's join after the else part's loop no copy).  O(1)) */
static int tail_whole(const TailScene *sc, int t)
{
  const InvOwnerInput *in = sc->in;
  return t > 0 && in->successors[2 * (t - 1)] == t && sc->jump[t - 1] == 2 && !inv_rules_off("opt_tail_whole_block");
}

/* (the constructs' check, opt_tail's lossy point decided by statement 00411a57's own constructs: the copy of t .. m put
   back into q (q's jump to t dropped; the copy's code lines, m's own jump kept, else q falling where m falls), the block
   kept for the predecessor falling into it.  The jumps no construct makes among q's and m's before (the scene's
   joins) and after (inv_statement_joins on the scratch lines): the copy taken when it leaves fewer; whole: t a block P2
   left whole (tail_whole), decided by the whole function's gotos alone.  O(lines + statements log statements + cases)) */
static int tail_construct_check(const TailScene *sc, int q, int t, int m, int whole, char *take)
{
  const InvOwnerInput *in = sc->in;
  int n = in->statements, s, g, k = 0, joins, before, after, qj = -1, mj, ok = 0, *first, *succ, *place;
  char (*line)[INV_LINE];
  InvOwnerInput x;
  InvStatementJoin *join = 0;
  int on = sc->jump[m] == 1 ? -1 : tail_through_empty(in, in->successors[2 * m]);   /* (where the block falls on, past emptied tails) */
  if ( sc->jump[m] != 1 && (on < 0 || !tail_label(in, sc->labels, on)[0]) )
    return 0;   /* (the copy falling on: q's jump then to that label (generate_rows'), none without it) */
  line = malloc(sizeof(*line) * ((unsigned int)(in->lines + in->first[m + 1] - in->first[t]) + 2));
  first = malloc(sizeof(int) * ((unsigned int)n + 1)), succ = malloc(sizeof(int) * 2u * ((unsigned int)n + 1));
  place = malloc(sizeof(int) * ((unsigned int)n + 1));
  if ( !line || !first || !succ || !place )
    return free(line), free(first), free(succ), free(place), 0;
  for ( g = in->first[q]; g < in->first[q + 1]; ++g )
    if ( in->line[g][0] == '\t' )
      qj = g;   /* (q's last code line: its jump to t) */
  for ( s = 0; s < n; ++s )
  {
    first[s] = k;
    for ( g = in->first[s]; g < in->first[s + 1]; ++g )
      if ( s != q || g != qj )
        memcpy(line[k++], in->line[g], INV_LINE);
    for ( g = s == q ? in->first[t] : 0; s == q && g < in->first[m + 1]; ++g )
      if ( in->line[g][0] == '\t' )
        memcpy(line[k++], in->line[g], INV_LINE);   /* (the copy's code, its jump m's) */
    if ( s == q && sc->jump[m] != 1 )
      snprintf(line[k++], INV_LINE, "\tBRA\t%s", tail_label(in, sc->labels, on));   /* (falling on: a jump to that label) */
    succ[2 * s] = in->successors[2 * s], succ[2 * s + 1] = in->successors[2 * s + 1];
  }
  first[n] = k;
  mj = sc->jump[m] == 1 ? tail_through_empty(in, in->successors[2 * m + 1]) : on;
  succ[2 * q] = sc->jump[m] == 1 ? in->successors[2 * m] : -1, succ[2 * q + 1] = mj;
  before = !tail_jump_made(sc->join, sc->joins, sc->place, q, t) + (sc->jump[m] == 1 && !tail_jump_made(sc->join, sc->joins, sc->place, m, mj));
  x = *in, x.lines = k, x.line = line, x.first = first, x.successors = succ;
  if ( (joins = inv_statement_joins(&x, sc->labels, &join)) >= 0 )
  {
    inv_statement_places(&x, place);
    after = (mj >= 0 && !tail_jump_made(join, joins, place, q, mj)) + (sc->jump[m] == 1 && !tail_jump_made(join, joins, place, m, mj));
    ok = after < before && !whole;   /* (a whole block: the whole function's measure alone, tail_whole) */
    if ( !ok && sc->count[t] > 2 && !inv_rules_off("opt_tail_construct_gotos_multi") && !inv_rules_off("opt_tail_chain_copies") )
      ok = sc->all_jumps > 0 && !inv_rules_off("opt_tail_construct_gotos") && (inv_rules_off("opt_tail_copy_room") || tail_copy_room(in, q, t, m))
           ? tail_chain_copies(sc, q, t, m, mj, take) : 0;   /* (several jumps: q's chain at once, by the jumps; 2 others kept) */
    else if ( !ok && sc->all_gotos > 0 && (sc->count[t] == 2 || !inv_rules_off("opt_tail_construct_gotos_multi")) && !inv_rules_off("opt_tail_construct_gotos")
         && (inv_rules_off("opt_tail_copy_room") || tail_copy_room(in, q, t, m)) )
      ok = (after = inv_statement_gotos(&x, sc->labels)) >= 0 && after < sc->all_gotos;   /* (the whole function's: a jump the
                       constructs read as theirs that the copy leaves to its own construct (the recorded example's case 14
                       into the 6 / 5 arm's tail, its if / else read as joining there, the 6 / 5 arm's || test then a
                       goto); switch opt_tail_construct_gotos; the copy's lines room in the marks, tail_copy_room, switch
                       opt_tail_copy_room; with several jumps into the block, the copy here q's (opt_tail_construct_gotos_multi:
                       the recorded example's EXTERNAL arm's own example_symbol (14, 221, ...) merged into the last arm's, the inner
                       chain's arms jumping there the inner if's join), the others' by their room and construct
                       (opt_tail_take_room)) */
  }
  free(line), free(first), free(succ), free(place), free(join);
  return ok;
}

/* (the scratch lines of the copies of t .. m back into the predecessors copy[] marks: 1 a jump's (its jump to t dropped,
   the copy's code and m's own jump, or a jump to the label m falls on, `on`), 2 a conditional branch's (going where the
   copy ends); its gotos (inv_statement_gotos; jumps: inv_statement_jump_gotos, the jumps alone), and with made and q the
   jump of q to t still a construct's there (q no copy) instead.  -1 no memory.  O(lines + statements log statements +
   cases)) */
static int tail_group_scratch(const TailScene *sc, int t, int m, int on, const char *copy, int extra, int q, int *made, int jumps)
{
  const InvOwnerInput *in = sc->in;
  int n = in->statements, s, g, w = 0, gotos = -1, *first = malloc(sizeof(int) * ((unsigned int)n + 1));
  int *succ = malloc(sizeof(int) * 2u * ((unsigned int)n + 1)), *place = malloc(sizeof(int) * ((unsigned int)n + 1)), joins;
  char (*line)[INV_LINE] = malloc(sizeof(*line) * ((unsigned int)(in->lines + extra) + 1));
  InvOwnerInput x;
  InvStatementJoin *join = 0;
  if ( !line || !first || !succ || !place )
    return free(line), free(first), free(succ), free(place), -1;
  for ( s = 0; s < n; ++s )
  {
    int qj = -1, c = s == q ? 0 : copy[s];
    first[s] = w;
    for ( g = in->first[s]; c == 1 && g < in->first[s + 1]; ++g )
      if ( in->line[g][0] == '\t' )
        qj = g;   /* (the predecessor's last code line: its jump to t) */
    for ( g = in->first[s]; g < in->first[s + 1]; ++g )
      if ( g != qj )
        memcpy(line[w++], in->line[g], INV_LINE);
    succ[2 * s] = in->successors[2 * s], succ[2 * s + 1] = in->successors[2 * s + 1];
    if ( c == 2 )
      succ[2 * s + 1] = on;   /* (the branch where its then part's copy ends) */
    if ( c != 1 )
      continue;
    for ( g = in->first[t]; g < in->first[m + 1]; ++g )
      if ( in->line[g][0] == '\t' )
        memcpy(line[w++], in->line[g], INV_LINE);   /* (the copy's code, its jump m's) */
    if ( sc->jump[m] != 1 )
      snprintf(line[w++], INV_LINE, "\tBRA\t%s", tail_label(in, sc->labels, on));   /* (falling on: a jump to that label) */
    succ[2 * s] = -1, succ[2 * s + 1] = on;
  }
  first[n] = w;
  x = *in, x.lines = w, x.line = line, x.first = first, x.successors = succ;
  if ( q < 0 )
    gotos = jumps ? inv_statement_jump_gotos(&x, sc->labels) : inv_statement_gotos(&x, sc->labels);
  else if ( (joins = inv_statement_joins(&x, sc->labels, &join)) >= 0 )
    inv_statement_places(&x, place), *made = tail_jump_made(join, joins, place, q, t), gotos = 0;
  free(line), free(first), free(succ), free(place), free(join);
  return gotos;
}

/* opt_tail 0047d3a0 / split_tail 0047d9bd can redirect ordinary predecessors
   into a terminal block already reached by a source conditional goto. Restore
   the jumping predecessors' copies, retain the conditional edge and its block.
   This is the existing exit-tail reading with a retained conditional target:
   absence of a jump's own mark and room for the copy distinguish the supported
   representative. Goto versus copied source tail is lossy (lossy_rules.md).
   The jump must still reach this same block and the copy must reach the same
   epilogue. No intermediate branch, string occurrence or value return is copied.
   BINARY/INFERRED. Trace: analysis/phase12/quality-codex-20261117-v1/mixed-exit-tail-baseline-v1.txt;
   synthetic-mixed-exit-tail.i checks the forward's exact redirected predecessors.
   The supported merge group has multiple ordinary jumping copies as well as
   the retained conditional predecessor; a single jump remains the existing
   void-return/construct reading's case.
   O(tail statements + input lines + predecessors x tail lines) time,
   O(1) additional memory beyond the scene and output arrays. */
static int tail_mixed_exit(const TailScene *sc, int t, char *take)
{
  const InvOwnerInput *in = sc->in;
  int m, q, jumps = 0, marked = 0, last = -1;
  if ( inv_rules_off("opt_tail_mixed_exit") || !sc->branched[t] || sc->count[t] < 2
       || !tail_label(in, sc->labels, t)[0] || !sc->exit_label[0]
       || sc->jump_first[t] < 0 || sc->jump_next[sc->jump_first[t]] < 0 )
    return 0;
  m = tail_linear_end(in, sc->labels, sc->jump, t);
  if ( sc->jump[m] || tail_through_empty(in, in->successors[2 * m]) >= 0
       || tail_return_value(in, m) || tail_literal(in, t) )
    return 0;
  for ( q = t; in->source_line && q <= m; ++q )
    if ( in->source_line[q] > 0 && in->source_line[q] != last )
      ++marked, last = in->source_line[q];
  for ( q = sc->jump_first[t]; q >= 0; q = sc->jump_next[q] )
  {
    int before = sc->source_before[q], after = sc->source_after[q];
    if ( q < t && !tail_lone_jump(in, q) && (before <= 0 || after <= 0 || after - before - 1 >= marked)
         && (tail_jump_alone(in, q) || !tail_reads_written(in, q, t, m)) )
      take[q] = 1, ++jumps;
  }
  if ( jumps >= 2 )
    sc->tail_end[t] = m;
  return jumps >= 2;
}

/* (the constructs' check for one branch block t .. m and its predecessors at once, the forward's group: the jumping
   predecessors' copies back, the conditional predecessors' branches going where the copy ends (a then part's copy,
   inv_opt_tail_generate_conds: P falling into t, no || / && chain's branch into its then part), t .. m kept for a
   predecessor falling into it.  The lost fact (the original compiler trace opt_tail) decided by the function's own
   constructs: the copies taken when the function then has fewer jumps and branches no construct makes (inv_statement_gotos), the
   switch's end among them; a jump still a construct's without its copy (an if / else's own jump to its join, P2's
   predecessor when split_tail took P2 whole) keeps it, take[q] the others.  the recorded example' case 0-3 `BNE` and
   `BSET; BRA` into case 5's `Gdata.Line_Dir = Dir`, the dispatch's default past it, case 5's then part's jump its if's
   (traced: the original compiler trace analysis/phase12/traces/switch-tail-branch-v1.txt; switch
   opt_tail_group_check).  O(predecessors x (lines + statements log statements + cases))) */
static int tail_group_check(const TailScene *sc, int t, int m, int before, char *take)
{
  const InvOwnerInput *in = sc->in;
  int n = in->statements, s, g, jumps = 0, conds = 0, past, extra = 0, made = 0, kept = 0;
  int on = sc->jump[m] == 1 ? tail_through_empty(in, in->successors[2 * m + 1]) : tail_through_empty(in, in->successors[2 * m]);
  char *copy = calloc((unsigned int)n + 1, 1);
  if ( !copy || (sc->jump[m] != 1 && (on < 0 || !tail_label(in, sc->labels, on)[0])) || before <= 0 )
    return free(copy), 0;
  for ( s = 0; s < n; ++s )
    if ( sc->jump[s] == 1 && tail_edge(in, s, 1) == t && s < t && !tail_lone_jump(in, s) && (tail_jump_alone(in, s) || !tail_reads_written(in, s, t, m)) )
      copy[s] = 1, ++jumps, extra += in->first[m + 1] - in->first[t] + 1;   /* (no copy for a jump back, the source's own lone
                                       jump, or a copy the core reads into the jump's statement: that jump stays, t kept) */
    else if ( sc->jump[s] == 2 && tail_edge(in, s, 1) == t && s < t && in->successors[2 * (t - 1)] == t && sc->jump[t - 1] != 1 && t - 1 != s )
    {
      for ( g = s; g < t - 1 && sc->jump[g] == 2 && in->successors[2 * g] == g + 1; ++g )
        ;   /* (the run of tests from s to the one falling into t: a || / && chain's branch into its then part, no copy) */
      if ( g == t - 1 && sc->jump[g] == 2 && inv_bb_ebcc_chain(in->successors, s, t - 1, &past) == s )
        return free(copy), 0;
      copy[s] = 2, ++conds;
    }
  g = jumps && conds ? tail_group_scratch(sc, t, m, on, copy, extra, -1, 0, 0) : -1;
  for ( s = 0; g >= 0 && g < before && s < n; ++s )
    if ( copy[s] == 1 && tail_group_scratch(sc, t, m, on, copy, extra, s, &made, 0) >= 0 )
      take[s] = !made, kept += !made;   /* (its jump a construct's without the copy: the source's own) */
  free(copy);
  return g >= 0 && g < before && kept > 0;
}

/* The generating direction, a lossy point: opt_tail's merges with no push before the tail (an assignment's, a whole
   statement's: the original compiler trace opt_tail), which inv_opt_tail_generate leaves (a C statement's tail after the
   join compiles alike): each jumping predecessor read (tail_goto_reading, tail_jump_reading, tail_join_goto_reading, in
   that order); a tail one of them takes goes back into every jumping predecessor and the falling one (but a kept tail's,
   tail_goto_reading's: that block the falling one's own).  tail_of / tail_end as inv_opt_tail_generate's (switch
   opt_tail_jumps).  O(statements log statements + lines + cases) time, O(statements + cases) memory */
int inv_opt_tail_generate_jumps(const InvOwnerInput *in, const char (*labels)[64], int *tail_of, int *tail_end)
{
  TailScene sc;
  int n = in->statements, q, e, t, found = 0, why, j, c, *refused, *last = 0, *rep = 0;
  char *take = 0;   /* (the group check's jumping predecessors taking their copy) */
  if ( inv_rules_off("opt_tail_jumps") )
    return 0;
  memset(tail_of, 0xff, sizeof(int) * (unsigned int)n);
  free(tail_why), tail_why = calloc((unsigned int)n + 1, 1), tail_why_count = tail_why ? n : 0;
  free(tail_kept), tail_kept = calloc((unsigned int)n + 1, 1), tail_kept_count = tail_kept ? n : 0;
  if ( !tail_why || !tail_kept || !(take = calloc((unsigned int)n + 1, 1)) || !tail_scene_open(&sc, in, labels, tail_end) )
    return free(take), -1;
  if ( !(sc.chain = malloc(sizeof(int) * ((unsigned int)n + 1))) || !(sc.chain_tried = calloc((unsigned int)(n + sc.joins) + 1, sizeof(int)))
       || !(last = malloc(sizeof(int) * ((unsigned int)n + 1))) || !(rep = malloc(sizeof(int) * ((unsigned int)sc.joins + 1))) )
    return free(last), tail_scene_close(&sc), free(take), -1;
  memset(last, 0xff, sizeof(int) * ((unsigned int)n + 1)), memset(rep, 0xff, sizeof(int) * ((unsigned int)sc.joins + 1));
  for ( q = 0; q < n; ++q )
    if ( (sc.chain[q] = -1, sc.jump[q] == 1) && (t = tail_edge(in, q, 1)) >= 0 )
      sc.chain[q] = inv_rules_off("opt_tail_chain_copies") ? tail_join_of(&sc, q, t) : tail_chain_of(&sc, sc.chain, last[t], rep, q, t),
      last[t] = q;   /* (ascending: the arm before first; last[t] the latest jump to t) */
  free(last), free(rep);
  for ( q = 0; q < n; ++q )
    if ( sc.jump[q] == 1 && (t = tail_edge(in, q, 1)) >= 0 && !tail_whole(&sc, t) )
    {
      if ( tail_goto_reading(&sc, q, t) )
        tail_why[t] = TAIL_READ_GOTO_TAIL, tail_kept[t] = 1;
      else if ( (why = tail_jump_reading(&sc, q, t)) != TAIL_READ_NONE )
        tail_why[t] = (unsigned char)why;
    }
  for ( q = 0; q < n; ++q )
    if ( sc.jump[q] == 1 && (t = tail_edge(in, q, 1)) >= 0 && !tail_why[t] && !tail_whole(&sc, t) && tail_join_goto_reading(&sc, q, t) )
      tail_why[t] = TAIL_READ_JOIN_GOTO;
  /* (the readings above left it: the constructs themselves, tail_construct_check; the block kept for a falling
     predecessor; switch opt_tail_construct_check) */
  for ( q = 0; q < n && !inv_rules_off("opt_tail_construct_check"); ++q )
    if ( sc.jump[q] == 1 && (t = tail_edge(in, q, 1)) > q && !tail_why[t] && tail_named(&sc, q, t) && !sc.branched[t] && sc.count[t] >= 2
         && (e = sc.tail_end[t]) >= t && !(sc.jump[t] == 1 && tail_jump_alone(in, t)) && !tail_literal(in, t) && !tail_lone_jump(in, q)
         && !tail_return_value(in, e) && sc.jump[e] != 2 && (tail_jump_alone(in, q) || !tail_reads_written(in, q, t, e))
         && (c = tail_construct_check(&sc, q, t, e, tail_whole(&sc, t), take)) )
      tail_why[t] = TAIL_READ_CONSTRUCT, tail_kept[t] = c == 2 ? 2 : t > 0 && in->successors[2 * (t - 1)] == t;   /* (2: other
                                                                                    jumps kept, tail_chain_copies) */
  /* (the blocks the readings left with a conditional predecessor: the group's check, every predecessor at once) */
  for ( t = 0, e = -2; t < n && !inv_rules_off("opt_tail_group_check"); ++t )
    if ( !tail_why[t] && tail_named(&sc, -1, t) && sc.branched[t] && sc.count[t] >= 2 && (q = sc.tail_end[t]) >= t && !tail_literal(in, t)
         && !(sc.jump[t] == 1 && tail_jump_alone(in, t)) && !tail_return_value(in, q) && sc.jump[q] != 2
         && (e != -2 || (e = inv_statement_gotos(in, labels)) >= 0) && tail_group_check(&sc, t, q, e, take) )
      tail_why[t] = TAIL_READ_GROUP, tail_kept[t] = t > 0 && in->successors[2 * (t - 1)] == t;
  for ( t = 1; t < n && !inv_rules_off("opt_tail_whole_block"); ++t )
    if ( tail_why[t] && in->successors[2 * (t - 1)] == t && sc.jump[t - 1] == 2 )
      tail_kept[t] = 1;   /* (the statement falling into the block ends in a conditional branch: no P2 (find_extent 0047ddb4
                             matches no exit of kind 3), P2 taken whole and left empty (split_tail 0047d9bd), the block P2's
                             own code at its place; the recorded example's `Beep (1000); break;` after case 1's loop) */
  if ( !inv_rules_off("opt_tail_take_room") && (refused = calloc((unsigned int)(n + sc.joins) + 1, sizeof(int))) )
  {
    /* (each jumping predecessor's copy in the lines its marks leave (tail_room_open): one without room keeps its jump,
       the block stays for it, and so do the others whose jumps the same construct makes (a switch's cases breaking to
       its end alike: one tail's copies there all or none); the recorded example's switch cases, `case 1: sprintf (...); break;` on
       consecutive lines, their breaks to the example_symbol (4, 104, ...) after the switch, the EXTERNAL arm's copy of it
       taken; the goto tails' and the constructs' readings, a block several jumps reach there: the readings of a
       switch's cases sharing their last statement take every case's copy, one-line cases' copies on their lines,
       the recorded example; switch opt_tail_take_room) */
    for ( q = 0; q < n; ++q )
      if ( sc.jump[q] == 1 && (t = tail_edge(in, q, 1)) >= 0 && (tail_why[t] == TAIL_READ_GOTO_TAIL || tail_why[t] == TAIL_READ_CONSTRUCT)
           && sc.tail_end[t] >= t && !tail_room_open(in, q, t, sc.tail_end[t]) )
        take[q] = 2, tail_kept[t] = 2, (j = sc.chain[q]) >= 0 && (refused[j] = 1);
    for ( q = 0; q < n; ++q )
      if ( sc.jump[q] == 1 && (t = tail_edge(in, q, 1)) >= 0 && (tail_why[t] == TAIL_READ_GOTO_TAIL || tail_why[t] == TAIL_READ_CONSTRUCT)
           && take[q] != 2 && (j = sc.chain[q]) >= 0 && refused[j] )
        take[q] = 2, tail_kept[t] = 2;
    free(refused);
  }
  for ( t = 0; t < n; ++t )
    if ( !tail_why[t] && tail_mixed_exit(&sc, t, take) )
      tail_why[t] = TAIL_READ_MIXED_EXIT, tail_kept[t] = 2,
      snprintf(tail_exit_label, sizeof(tail_exit_label), "%s", sc.exit_label);
  for ( q = 0; q < n; ++q )
    for ( e = 0; e < 2; ++e )
      if ( (t = tail_edge(in, q, e)) >= 0 && tail_why[t] && (e == 0 || sc.jump[q] == 1) && !(e == 0 && tail_kept[t])
           && ((tail_why[t] != TAIL_READ_GROUP && tail_why[t] != TAIL_READ_MIXED_EXIT) || take[q]) && !(e == 1 && take[q] == 2) )
        tail_of[q] = t, ++found;   /* (a kept tail: its falling predecessor none, the block its own) */
  found -= tail_blocks(in, labels, sc.count, sc.bad, sc.push_end, sc.jump, tail_of, 0, 0, 1);
  tail_scene_close(&sc), free(take);
  return found;
}

/* The generating direction, opt_tail's merges with a conditional predecessor: an if's then part whose whole code
   opt_tail's match took (find_extent 0047ddb4) is left a block of the jump to the branch point split_tail 0047d9bd made
   after another predecessor P (P falling into it), and fold_branches 00441788's next round (opt_tail at its line 82,
   the loop again with fold_mode 1) folds `Bcc' skip; BRA T; skip:` into `Bcc T`.  At the lines a statement q ending in
   a conditional branch forward to a labelled statement t, no construct's branch from q (inv_statement_joins), whose block
   t .. m (tail_blocks: no branch inside) a predecessor falls into (P, split_tail's), its end a jump or fall to the exit
   (a void return; a value's return copies are the return-copies reading's, inv_opt_tail_return_tails), to q's own fall
   (the if's join) or to a construct's join from q: q's then part a copy of t .. m (tail_branch_reading).  cond_of[q] =
   t, tail_end[t] = m, copy_to[q] where the copy's end goes (a statement, -1 the exit); the count.  A source's `if (c)
   goto t;` gives the same lines (the original compiler trace opt_tail).  Traced: the original compiler trace
   analysis/phase12/traces/nested-tail-v1.txt (the recorded example's `BEQ LED9E`); switch opt_tail_conditional_tails.
   No P: t an if / else's else part, its whole block the tail other ifs' else parts matched (each one's block a jump to
   t, the branch to it threaded there by opt_fold 00441ae0's mask 0x100), t's own if the one whose branch to it is a
   construct's; the others' then parts copies (the original compiler trace analysis/phase12/traces/else-tail-v1.txt:
   cases 4 and 5 `BEQ _17`, case 7's else `_17 BSR _S`; the recorded example's `example_symbol ()`; switch
   opt_tail_else_tails). */
/* (the conditional predecessors' scene: every predecessor counted (a conditional branch's too), a block a labelled
   statement with code besides its jump (bad: none), the loops' heads, the else parts an if owns, the constructs) */
typedef struct
{
  const InvOwnerInput *in;
  int n, joins;
  int *count, *bad, *push_end, *jump, *place, *code, *owned, *head, *tail_end;
  InvStatementJoin *join;
} TailBranchScene;
/* (the scene's arrays freed.  O(1)) */
static void tail_branch_scene_close(TailBranchScene *sc)
{
  free(sc->count), free(sc->bad), free(sc->push_end), free(sc->jump), free(sc->place), free(sc->code), free(sc->owned), free(sc->head);
  free(sc->join);
  memset(sc, 0, sizeof(*sc));
}
/* (the scene above, the blocks into tail_end; 0 no memory.  O(statements log statements + lines + cases) time,
   O(statements + cases) memory) */
static int tail_branch_scene_open(TailBranchScene *sc, const InvOwnerInput *in, const char (*labels)[64], int *tail_end)
{
  int n = in->statements, q, e, t, g;
  memset(sc, 0, sizeof(*sc));
  sc->in = in, sc->n = n, sc->tail_end = tail_end;
  sc->count = calloc((unsigned int)n + 1, sizeof(int)), sc->bad = calloc((unsigned int)n + 1, sizeof(int));
  sc->push_end = calloc((unsigned int)n + 1, sizeof(int)), sc->jump = calloc((unsigned int)n + 1, sizeof(int));
  sc->place = calloc((unsigned int)n + 1, sizeof(int)), sc->code = calloc((unsigned int)n + 1, sizeof(int));
  sc->owned = calloc((unsigned int)n + 1, sizeof(int)), sc->head = calloc((unsigned int)n + 1, sizeof(int));
  if ( !sc->count || !sc->bad || !sc->push_end || !sc->jump || !sc->place || !sc->code || !sc->owned || !sc->head
       || (sc->joins = inv_statement_joins(in, labels, &sc->join)) < 0 )
    return tail_branch_scene_close(sc), 0;
  inv_statement_places(in, sc->place);
  tail_flow(in, labels, sc->count, sc->bad, sc->push_end, sc->jump, 0);
  memset(sc->count, 0, sizeof(int) * (unsigned int)n);
  for ( q = 0; q < n; ++q )
  {
    for ( e = 0; e < 2; ++e )
      if ( (t = in->successors[2 * q + e]) >= 0 )
        ++sc->count[t];   /* (every predecessor: a conditional branch's too) */
    for ( g = in->first[q]; g < in->first[q + 1]; ++g )
      sc->code[q] += in->line[g][0] == '\t';
    sc->bad[q] = !labels[q][0] || sc->code[q] <= (sc->jump[q] == 1);   /* (a label and a line of code besides its jump) */
  }
  tail_blocks(in, labels, sc->count, sc->bad, sc->push_end, sc->jump, 0, tail_end, 0, 1);
  for ( q = 0; q < n; ++q )
  {
    if ( (t = in->successors[2 * q + 1]) >= 0 && t <= q )
      sc->head[t] = 1;   /* (a loop's head: a branch back to it) */
    if ( sc->jump[q] == 2 && t > q && tail_jump_made(sc->join, sc->joins, sc->place, q, t) )
      sc->owned[t] = 1;   /* (an if's branch to its else part) */
  }
  return 1;
}
/* (conditional predecessor q's branch into a tail: its target t, *to where the copy's end goes, -1 none.  P falling into
   t, a line of its own (an earlier round's emptied tail no P), or t an else part (opt_tail_else_tails); q's branch no
   construct's, no || / && chain's into its then part (the chain's last test falling into t: bb_ebcc 00408da0's chain,
   inv_bb_ebcc_chain; the recorded example's `!confirm_seq && kbd_buff[0] == 56 || ...`; traced: the original compiler trace
   chain_branch.c, analysis/phase12/traces/chain-branch-v1.txt; switch opt_tail_chain_branches); the copy's end the
   exit, q's own fall, a construct's join from q, or a return statement another statement falls into (opt_tail's earlier
   merge of the copy's `return v` into it, the kept one reached still: the recorded example's `example_symbol ();
   return 1;`; traced: the original compiler trace analysis/phase12/traces/return-end-v1.txt; switch
   opt_tail_return_ends).  O(the run of tests + log joins)) */
static int tail_branch_reading(const TailBranchScene *sc, int q, int *to)
{
  const InvOwnerInput *in = sc->in;
  int t, m, g, past;
  if ( sc->jump[q] != 2 || (t = in->successors[2 * q + 1]) <= q || sc->count[t] < 2 || sc->bad[t] || sc->head[t] || tail_literal(in, t)
       || ((in->successors[2 * (t - 1)] != t || sc->jump[t - 1] == 1 || !sc->code[t - 1] || t - 1 == q)
           && (!sc->owned[t] || inv_rules_off("opt_tail_else_tails")))
       || tail_jump_made(sc->join, sc->joins, sc->place, q, t) )
    return -1;
  for ( g = q; g < t - 1 && sc->jump[g] == 2 && in->successors[2 * g] == g + 1; ++g )
    ;   /* (the run of tests from q to the one falling into t) */
  if ( g == t - 1 && sc->jump[g] == 2 && inv_bb_ebcc_chain(in->successors, q, t - 1, &past) == q && !inv_rules_off("opt_tail_chain_branches") )
    return -1;
  m = sc->tail_end[t];
  *to = sc->jump[m] == 1 ? tail_through_empty(in, in->successors[2 * m + 1]) : tail_through_empty(in, in->successors[2 * m]);
  if ( sc->jump[m] == 2 || tail_return_value(in, m)
       || !(*to < 0 || *to == tail_through_empty(in, in->successors[2 * q]) || tail_jump_made(sc->join, sc->joins, sc->place, q, *to)
            || (*to > m && tail_return_value(in, *to) && in->successors[2 * *to] < 0 && in->successors[2 * *to + 1] < 0
                && in->successors[2 * (*to - 1)] == *to && !inv_rules_off("opt_tail_return_ends"))) )
    return -1;
  return t;
}
/* (the conditional tails above.  O(statements log statements + lines + cases) time, O(statements + cases) memory) */
int inv_opt_tail_generate_conds(const InvOwnerInput *in, const char (*labels)[64], int *cond_of, int *tail_end, int *copy_to)
{
  TailBranchScene sc;
  int n = in->statements, q, t, to, found = 0;
  if ( inv_rules_off("opt_tail_conditional_tails") )
    return 0;
  if ( !tail_branch_scene_open(&sc, in, labels, tail_end) )
    return -1;
  memset(cond_of, 0xff, sizeof(int) * (unsigned int)n), memset(copy_to, 0xff, sizeof(int) * (unsigned int)n);
  for ( q = 0; q < n; ++q )
    if ( (t = tail_branch_reading(&sc, q, &to)) >= 0 )
      cond_of[q] = t, copy_to[q] = to, ++found;
  tail_branch_scene_close(&sc);
  return found;
}

/* opt_tail's tails taken back, the flow past them (the core's last pass): a jump into a statement an earlier round
   emptied goes on where that statement falls (tail_through_empty), -1 the exit: the place decomp_e2e's printing reads
   (its place()), the structure stages reading the jump where it goes (the recorded example's cases' copies of
   `HWD.Index++; return;` jumping to the emptied `HWD.Index++`, the first switch's break past every case otherwise;
   switch opt_tail_thread_flow).  The count of jumps moved.  O(statements + the statements passed) */
int inv_opt_tail_thread_flow(const InvOwnerInput *in, int *successors)
{
  int q, t, moved = 0;
  for ( q = 0; q < in->statements && !inv_rules_off("opt_tail_thread_flow"); ++q )
    if ( (t = successors[2 * q + 1]) >= 0 && tail_through_empty(in, t) != t )
      successors[2 * q + 1] = tail_through_empty(in, t), ++moved;
  return moved;
}

/* (the label a LABEL row between rows from and to gives the statement after them, 0 none.  O(to - from)) */
static const char *rows_label(char **rows, int from, int to)
{
  for ( ; from >= 0 && from < to; ++from )
    if ( !strncmp(rows[from], "LABEL ", 6) )
      return rows[from] + 6;
  return 0;
}

/* opt_tail's tails taken back at the core's rows (inv_opt_tail_generate's tail_of and tail_end over `statements`
   STMT .. END rows; the core's tail_unmerge, moved here): the rows again into out, a tail's lines (its statements' L rows,
   tail .. tail_end) before a predecessor's jump (its last code row a BRA) or before its END when it falls, a ".S" row
   between the tail's statements, after a junction ".R" (the label's state there: emit_label_symbol 00450253 forgetting the registers' contents, genblk 004479d4's
   pops starting again; the arguments pushed before it stay the call's); the tail's own lines dropped (and the RESET before
   it); a predecessor's jump to the tail gone when the tail ends in its own jump, to the labelled statement it falls
   into when it falls on (switch opt_tail_thread_falls).  thread[id & 4095] (by the tail's STMT
   id) where a jump to the emptied tail goes now: its last jump's label.  The count of rows out, -1 no memory.  O(rows) time, O(rows + statements) memory */
int inv_opt_tail_generate_rows(char **rows, int count, int statements, const int *tail_of, const int *tail_end, char **out, char (*thread)[64])
{
  int n = statements, *at = malloc(sizeof(int) * (unsigned int)(count + 1)), *mark = malloc(sizeof(int) * 3u * (unsigned int)(n + 1));
  int *emptied = calloc((unsigned int)n + 1, sizeof(int)), k, k2, s = -1, o = 0, q, u, cc, t, m;
  char label[64], text[96];
  const char *fall;
  if ( !at || !mark || !emptied )
    return free(at), free(mark), free(emptied), -1;   /* (mark[3 s], [3 s + 1], [3 s + 2]: STMT, END, last code row) */
  for ( k = 0; k < count; ++k )
    if ( !strncmp(rows[k], "STMT ", 5) && s + 1 < n )
      mark[3 * ++s] = k, mark[3 * s + 1] = mark[3 * s + 2] = -1;
    else if ( s >= 0 && !strcmp(rows[k], "END") && mark[3 * s + 1] < 0 )
      mark[3 * s + 1] = k;
    else if ( s >= 0 && mark[3 * s + 1] < 0 && !strncmp(rows[k], "L \t", 3) )
      mark[3 * s + 2] = k;
  for ( memset(at, 0xff, sizeof(int) * (unsigned int)(count + 1)), s = 0; s < n; ++s )
    if ( (t = tail_of[s]) >= 0 && mark[3 * s + 1] >= 0 )
    {
      at[mark[3 * s + 2] >= 0 && inv_lines_branch(rows[mark[3 * s + 2]] + 2, &cc, label) && cc == 11 ? mark[3 * s + 2] : mark[3 * s + 1]] = t;
      for ( m = tail_end ? tail_end[t] : t, u = t; u <= m && !(tail_kept && t < tail_kept_count && tail_kept[t]); ++u )
        emptied[u] = 1;   /* (a kept block, the goto tails', stays in place; its jumping predecessors each a copy, their
                             jumps thread past it as an emptied tail's: the goto form prints the block's jump there) */
      if ( tail_kept && t < tail_kept_count && tail_kept[t] == 2 )
        ;   /* (a kept block jumps reach still, the predecessors without room for a copy (opt_tail_take_room): no thread) */
      else if ( thread && mark[3 * m + 2] >= 0 && inv_lines_branch(rows[mark[3 * m + 2]] + 2, &cc, label) && cc == 11 )
        snprintf(thread[strtol(rows[mark[3 * t]] + 5, 0, 10) & 4095], 64, "%s", label);   /* (a tail falling on: its label
                                                                       the place the jumps reach, before what follows) */
      else if ( thread && m + 1 < n && (fall = rows_label(rows, mark[3 * m + 1], mark[3 * (m + 1)])) && !inv_rules_off("opt_tail_thread_falls") )
        snprintf(thread[strtol(rows[mark[3 * t]] + 5, 0, 10) & 4095], 64, "%s", fall);   /* (a tail falling on into a labelled
                                       statement: there, a later round's thread from it on; the recorded example's `example_symbol (5,
                                       184, ...)` into the cases' shared `break`) */
    }
  for ( k = 0, s = -1; k < count; ++k )
  {
    s += !strncmp(rows[k], "STMT ", 5) && s + 1 < n;
    if ( !strncmp(rows[k], "STMT ", 5) && (t = tail_of[s]) >= 0 && (m = tail_end ? tail_end[t] : t) < n && mark[3 * m] > 0
         && (!strcmp(rows[mark[3 * m] - 1], "TOEXIT") || (tail_why && t < tail_why_count && tail_why[t] == TAIL_READ_MIXED_EXIT))
         && (o == 0 || strcmp(out[o - 1], "TOEXIT")) && !inv_rules_off("opt_tail_value_return") )
      out[o++] = "TOEXIT";   /* (the copy ends in the tail's return: the predecessor's block goes to the exit now, its last
                                emission the return's value, the core's return rule) */
    if ( !strncmp(rows[k], "STMT ", 5) && (t = tail_of[s]) >= 0 && tail_why && t < tail_why_count && tail_why[t] == TAIL_READ_MIXED_EXIT )
    {
      snprintf(text, sizeof(text), "CJUMP %ld %s", strtol(rows[k] + 5, 0, 10), tail_exit_label), out[o++] = strdup(text);
      /* The final printer started from the input flow: pass this inverse's
         copied predecessor's new endpoint as well as its changed code lines. */
    }
    if ( at[k] >= 0 )
    {
      t = at[k], m = tail_end ? tail_end[t] : t;
      for ( out[o++] = "L .R", u = t; u <= m; ++u )
      {
        for ( q = mark[3 * u] + 1, k2 = 0; u > t && q < mark[3 * u + 1] && !k2; ++q )
          k2 = !strncmp(rows[q], "L \t", 3) && !inv_lines_branch(rows[q] + 2, &cc, label);   /* (an action's line: a
                                  statement of a jump alone, a return's or a break's, no action of its own) */
        if ( k2 && !inv_rules_off("opt_tail_copy_statements") )
          out[o++] = "L .S";   /* (the copy's next statement: the predecessor's own statements, their marks gone with them
                                  (find_extent 0047ddb4 matched them action by action), each statement's actions ended at
                                  its end (genblk 004479d4, codexp 00421c63): the split's action end there; traced:
                                  the original compiler trace analysis/phase12/traces/copy-statements-v1.txt,
                                  `_84 BRA _11` into the five statements _11 .. _815; the recorded example's case 14,
                                  `cram_p = CR0` in A1 then `*cram_p++ = ...`; switch opt_tail_copy_statements) */
        for ( q = mark[3 * u] + 1; q < mark[3 * u + 1]; ++q )
          if ( rows[q][0] == 'L' )
            out[o++] = rows[q];
      }
      if ( k == mark[3 * s + 2] && tail_why && t < tail_why_count && tail_why[t] == TAIL_READ_MIXED_EXIT )
      {
        snprintf(text, sizeof(text), "L \tBRA\t%s", tail_exit_label), out[o++] = strdup(text);
        continue;   /* its copy returns; the conditional predecessor still reaches the original tail */
      }
      if ( k == mark[3 * s + 2] && mark[3 * m + 2] >= 0 && inv_lines_branch(rows[mark[3 * m + 2]] + 2, &cc, label) && cc == 11 )
        continue;   /* (the tail's own jump its exit: the predecessor's jump to it gone) */
      if ( k == mark[3 * s + 2] && m + 1 < n && (fall = rows_label(rows, mark[3 * m + 1], mark[3 * (m + 1)])) && !inv_rules_off("opt_tail_thread_falls") )
      {
        snprintf(text, sizeof(text), "L \tBRA\t%s", fall), out[o++] = strdup(text);
        continue;   /* (the tail falling on into a labelled statement: the predecessor's jump goes there, its jump before
                       opt_tail's merge, the emptied tail none's: the recorded example's then arm, its if / else's join the inner if's
                       (the original compiler trace analysis/phase12/traces/join-tail-v1.txt); switch
                       opt_tail_thread_falls) */
      }
    }
    if ( !(s >= 0 && emptied[s] && k > mark[3 * s] && k < mark[3 * s + 1] && rows[k][0] == 'L')
         && !(!strcmp(rows[k], "RESET") && s + 1 < n && emptied[s + 1] && k < mark[3 * (s + 1)]) )
      out[o++] = rows[k];   /* (an emptied tail's RESET gone too: its label's state is each copy's ".R") */
  }
  free(at), free(mark), free(emptied);
  return o;
}

/* The generating direction (Phase 12.2 task 12), a lossy point: opt_tail merges a return's copies.  The function's exit
   is a join whose predecessors are its return blocks (exit kinds 1, 2: a jump, a fall); a later predecessor whose last
   actions match an earlier one's (find_extent 0047ddb4: `return 0;` twice, the value's load) is split off into a new
   branch point (split_tail 0047d9bd) the others are redirected to (redirect_tail 0047dae9), and fold_branches 00441788
   then branches over the emptied then-blocks straight to it: at the lines a return statement (its last line before
   the exit writing D0, no successor but the exit) whose label branches reach.  A `goto` to a `return v;` gives those
   lines too, without opt_tail's change, which the code shows only through what follows it (fold_branches' second
   opt_fold, fold_mode 1: the recorded example's F kept in D4 with TST.W).  Which branches were the return's copies is lost
   (the original compiler trace opt_tail's return copies): tails[] the return statements some branch reaches, in order
   (switch opt_tail_return_copies); their count.  The core's reading prints one of them at a time with its branches as
   the return (P12_RETURN_TAIL).  O(lines) time, O(statements) memory */
int inv_opt_tail_return_tails(const InvOwnerInput *in, int *tails)
{
  int n = in->statements, q, g, count = 0, cc, load, to;
  unsigned int read, written, parts, written_parts;
  char *reached = calloc((unsigned int)n + 1, 1), label[64];
  if ( !reached || inv_rules_off("opt_tail_return_copies") )
    return free(reached), 0;
  for ( q = 0; q < n; ++q )
  {
    int last = -1;
    for ( g = in->first[q]; g < in->first[q + 1]; ++g )
      if ( in->line[g][0] == '\t' )
        last = g;
    if ( last >= 0 && inv_lines_branch(in->line[last], &cc, label) && (to = in->successors[2 * q + 1]) >= 0 && to < n )
      reached[to] = 1;   /* (a branch's target statement) */
  }
  for ( q = 0; q < n; ++q )
  {
    int last = -1, call = 0;
    if ( !reached[q] || in->successors[2 * q] >= 0 || in->successors[2 * q + 1] >= 0 )
      continue;   /* (no branch to it, or it goes on in the function: no return) */
    for ( g = in->first[q]; g < in->first[q + 1]; ++g )
      if ( in->line[g][0] == '\t' && !(inv_lines_branch(in->line[g], &cc, label) && cc == 11) )
        last = g;   /* (its last line before the jump to the exit) */
    if ( last >= 0 && inv_split_calls_line_registers(in->line[last], &read, &written, &parts, &written_parts, &load, &call) >= 0 && !call
         && (written & 1u) )
      tails[count++] = q;   /* (the return value's load into D0) */
  }
  free(reached);
  return count;
}

