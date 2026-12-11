/* Inverse of emit_stack_pop (00474913), from its code: a pop of 0 does nothing; another adds
   to the requested and pending pop bytes; under opt_28 a pending count below
   stack_pop_drop_limit opens a drop region (select_section 0, begin_drop_region: its
   position the region's begin); the stack pointer (a copy of stack_pointer_node) is assigned
   it plus the pending count (make_typed_constant of the pop type: kind 2, one derivation,
   index -4; make_assignment 52), crunched as the expression root with crunching_stack_pop
   set (crunch, context 4; both restored after) and its registers released; then the drop
   region closed (end_drop_region: the region's end), or the pending count added to the
   emitted bytes and a saved context begun (backend_begin_saved_codegen_context: pending,
   begin and end 0).  So the trace (the drop calls, the constant's pre-order record with the
   type's word, the copy, the assignment's, crunch's and its node state, the release, the
   context's with the pending and emitted counts at its entry) and the counts after give the
   counts before; the region words a branch writes are overwritten: any
   (inv_emit_stack_pop_member: 1, the requested, pending and emitted counts before; 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_28_pop __asm__("DAT_004be668");
extern unsigned int stack_pop_drop_limit_pop __asm__("DAT_004addcc");
extern unsigned char stack_pointer_node_pop[48] __asm__("DAT_004bc720");
int inv_emit_stack_pop_member(int pop_bytes, const InvStackPopCounts *after, const InvDriverCall *calls, int count, InvStackPopCounts *before)
{
  unsigned int pending;
  int drop, k = 0;
  *before = *after;
  if ( !pop_bytes )
    return count == 0;
  drop = count > 0 && calls[0].kind == INV_DRIVER_SELECT_SECTION;
  if ( drop )
  {
    if ( count < 2 || calls[0].a || calls[1].kind != INV_DRIVER_BEGIN_DROP || calls[1].value != after->region_begin )
      return 0;
    k = 2;
  }
  if ( k + 6 > count || calls[k].kind != INV_DRIVER_TYPED_CONSTANT || calls[k].c != 0xfffc0102u )
    return 0;
  pending = calls[k].a;
  if ( drop != (opt_28_pop && pending < stack_pop_drop_limit_pop) )
    return 0;
  if ( calls[k + 1].kind != INV_DRIVER_COPY_NODE || calls[k + 1].a != (unsigned int)stack_pointer_node_pop || calls[k + 2].kind != INV_DRIVER_MAKE_ASSIGNMENT
       || calls[k + 2].a != 52 || calls[k + 2].b != calls[k + 1].value || calls[k + 2].c != calls[k].value || calls[k + 3].kind != INV_DRIVER_CRUNCH
       || calls[k + 3].a != calls[k + 2].value || calls[k + 3].b || calls[k + 3].c || calls[k + 3].d || calls[k + 3].e != 4 || calls[k + 3].out
       || calls[k + 4].kind != INV_DRIVER_CRUNCH_STATE || calls[k + 4].d != calls[k + 2].value || calls[k + 4].e != 1 || calls[k + 5].kind != INV_DRIVER_RELEASE_TREE
       || calls[k + 5].a != calls[k + 2].value )
    return 0;
  k += 6;
  before->requested = after->requested - (unsigned int)pop_bytes, before->pending = pending - (unsigned int)pop_bytes;
  if ( drop )
    return count == k + 1 && calls[k].kind == INV_DRIVER_END_DROP && calls[k].value == after->region_end && after->pending == pending;
  if ( count != k + 1 || calls[k].kind != INV_DRIVER_BEGIN_SAVED || after->pending || after->region_begin || after->region_end )
    return 0;
  before->emitted = calls[k].b - calls[k].a;
  return after->emitted == calls[k].b;
}

/* The generating direction (the decompiler, Phase 12 task 12): emit_stack_pop inverted at the lines.  After a call
   whose arguments pushed bytes, emit_stack_pop adds them to the pending count and crunches sp = sp + pending (assignment
   52 to stack_pointer_node: inst prints "ADDQ.L #n,A7" for 1..8, "LEA n(A7),A7" above, format_number 0048f510 spelling
   n decimal to 9 and "0x%X" above); under opt_28 below stack_pop_drop_limit (DAT_004addcc) the line is inside a drop
   region (begin_drop_region 00466670 ".++", end_drop_region 004666c1 ".+-"), which peep 004667cf drops unless genblk
   neutralised it (then its release is in the final text, right after the call), and the pending count stays; at the
   limit the release is emitted and the count starts again.  The count also starts again at a label (emit_label_symbol
   00450253) and after a branch (genblk 004479d4's next block), and at a tail's junction (".R", the core's
   tail_unmerge).  An internal function inst's template calls takes its arguments off itself (inv_inst_helper). */

/* a release line's bytes (the text above), -1 for another line.  O(the line) */
int inv_emit_stack_pop_release(const char *line)
{
  char number[32], tail[16];
  if ( sscanf(line, "\tADDQ.L\t#%31[0-9],A%15s", number, tail) == 2 && !strcmp(tail, "7") )
    return (int)strtol(number, 0, 10);
  if ( sscanf(line, "\tLEA\t%31[0-9A-Fx](A7),A%15s", number, tail) == 2 && !strcmp(tail, "7") )
    return (int)strtol(number, 0, 0);
  return -1;
}

/* the release text of a dropped region (inst's template for sp = sp + bytes, format_number's spelling).  O(1) */
int inv_emit_stack_pop_release_text(int bytes, char *out, int size)
{
  if ( bytes <= 8 )
    return snprintf(out, (unsigned int)size, "\tADDQ.L\t#%d,A7", bytes);
  return snprintf(out, (unsigned int)size, bytes > 9 ? "\tLEA\t0x%X(A7),A7" : "\tLEA\t%d(A7),A7", bytes);
}

/* a call at lines[q] inside another's arguments, as inv_emit_stack_pop_generate marks it (".++", its release, ".+-",
   ".N" after it): its release's bytes, 0 for another line.  O(1) */
int inv_emit_stack_pop_nested(char (*lines)[INV_LINE], int q, int to)
{
  return q + 4 < to && !strncmp(lines[q + 1], ".++", 3) && !strncmp(lines[q + 3], ".+-", 3) && !strncmp(lines[q + 4], ".N", 2)
           ? inv_emit_stack_pop_release(lines[q + 2]) : 0;
}

/* a call line's own argument bytes the callee takes off (an internal function: inv_inst_helper), -1 for a call
   leaving them to emit_stack_pop, 0 for no call.  O(the line) */
static int pop_call(const char *line, int *helper_bytes)
{
  unsigned int read, written, parts, written_parts;
  int load, call = 0;
  char name[INV_LINE];
  if ( inv_split_calls_line_registers(line, &read, &written, &parts, &written_parts, &load, &call) < 0 || !call )
    return 0;
  return sscanf(line, "\t%*s\t%255s", name) == 1 && inv_inst_helper(name, helper_bytes, 0) ? 1 : -1;
}

/* the pending pops and the bytes pushed since the last call over lines from..to (the state a link's call reads,
   InvGenState.pending_pop): a push adds its bytes, a call moves them to the pending count (a helper takes its own
   off, a nested call releases its own), a release outside a drop region takes the count back to 0.  O(lines) */
void inv_emit_stack_pop_track(char (*lines)[INV_LINE], int from, int to, int *pending, int *pushed)
{
  int q, in_drop = 0, size, kind;
  for ( q = from; q < to; ++q )
  {
    const char *line = lines[q];
    if ( !strncmp(line, ".++", 3) || !strncmp(line, ".+-", 3) )
      in_drop = line[2] == '+';
    else if ( line[0] == '.' && line[1] == 'R' )
      *pending = 0;   /* (a tail's junction: the label's pops start again) */
    else if ( line[0] != '\t' )
      continue;
    else if ( (size = inv_split_calls_line_push(line)) )
      *pushed += size;
    else if ( (kind = pop_call(line, &size)) > 0 )
      *pushed = *pushed > size ? *pushed - size : 0;
    else if ( kind < 0 && (size = inv_emit_stack_pop_nested(lines, q, to)) > 0 )
      *pushed -= size;   /* (a call inside another's arguments: its own bytes released, the pending pops kept) */
    else if ( kind < 0 )
      *pending += *pushed, *pushed = 0;
    else if ( !in_drop && ((!strncmp(line, "\tLEA\t", 5) && strstr(line, "(A7),A7"))
                           || ((!strncmp(line, "\tADDQ", 5) || !strncmp(line, "\tADD.", 5)) && strstr(line, ",A7"))) )
      *pending = 0;   /* (a stack release outside a region: emitted, the count again from 0) */
  }
}

/* Where the drop regions were (the lines as the final text has them -> as genblk printed them): per line its edit
   (InvStackPopEdit): a call's release kept in a region (genblk neutralised it: the release follows the call and is the
   pending count, below the limit), a nested call's release (a call inside another's arguments releases its own bytes,
   less than the pending and its own pushed bytes: the outer call's pushes stay above the pending pops) kept in a region
   marked ".N", a dropped region put back after a call (its release text, below the limit), a materialized release
   while pops are pending dropped (genblk's own, no codexp line).  The pending count starts again at a block's label (one
   a branch goes to: an internal loop label of inst's block copy, DBF's, is none -- traced, synthetic-sides.i's mkbig2
   pops 0x34 over its structure's copy loop), after a branch, and at a ".R" junction.  A call's own bytes (emit_stack_pop's pop_bytes: split_calls'
   +0x24, its arguments) are the pushes above its floor: the depth after the previous call, or, inside a conditional
   expression's arm, the depth at the arm's branch -- the arm's calls take only their own -- and at the arms' join the
   floor before the branch again, the arm's pushes the next call's (traced in inverse-tests/test_real_stack_pop.c:
   put(1, 2, m ? 7 : 8) pops 12, g2(k ? g(2) : h(), g(3)) h none and g2 8).  The depth goes with the flow: through a
   fall, into the statement a branch reaches as it was at the branch (the first branch to it).  O(lines) time,
   O(statements) memory besides the edits */
const int *inv_emit_stack_pop_roles;   /* (the core's: inv_crunch_conditional_arms' roles, 0 none) */
typedef struct { int depth, floor, parent, arm, set; } PopFlow;
int inv_emit_stack_pop_generate(const InvOwnerInput *in, const char (*labels)[64], InvStackPopEdit *edits)
{
  PopFlow *into = calloc((unsigned int)in->statements + 1, sizeof(PopFlow)), at = {0, 0, 0, 0, 1};
  int s, q, pending = 0, size, kind, amount, cc, count = 0, own, *targeted = calloc((unsigned int)in->statements + 1, sizeof(int));
  char label[64];
  if ( !into || !targeted )
    return free(into), free(targeted), -1;
  for ( s = 0; s < in->statements; ++s )
    if ( in->successors[2 * s + 1] >= 0 )
      targeted[in->successors[2 * s + 1]] = 1;   /* (a block's label: a branch goes there; inst's loop labels, DBcc's, not) */
  for ( s = 0; s < in->statements; ++s )
  {
    int last = in->first[s] - 1, branch = 0;
    while ( s > 0 && last >= in->first[s - 1] && in->line[last][0] != '\t' )
      --last;
    branch = s > 0 && last >= in->first[s - 1] && inv_lines_branch(in->line[last], &cc, label);
    if ( ((labels[s][0] && targeted[s] && in->first[s] < in->first[s + 1]) || branch)
         && !(inv_emit_stack_pop_roles && inv_emit_stack_pop_roles[s] >= 1 && inv_emit_stack_pop_roles[s] <= 3) )
      pending = 0;   /* (not at a conditional expression's arm or join: crunch's labels, inv_crunch_conditional_arms) */   /* (RESET / POPRESET: a block's label, emit_label_symbol 00450253, or a branch before the block; an
                        emptied tail's label none: tail_unmerge's ".R" in each copy is its junction) */
    if ( s > 0 && in->successors[2 * (s - 1)] == s && branch && cc <= 10 )
      at.parent = at.floor, at.floor = at.depth, at.arm = 1;   /* (a conditional branch's fall: an arm, its floor here) */
    else if ( s > 0 && in->successors[2 * (s - 1)] == s && labels[s][0] && targeted[s] && at.arm )
      at.floor = at.parent, at.parent = 0, at.arm = 0;         /* (the arms' join: the floor before the branch) */
    else if ( s > 0 && in->successors[2 * (s - 1)] != s )
      at = into[s].set ? into[s] : (PopFlow){0, 0, 0, 0, 1};   /* (no fall into it: as a branch to it carries) */
    for ( q = in->first[s]; q < in->first[s + 1]; ++q )
    {
      const char *line = in->line[q];
      edits[q].edit = INV_POP_KEEP, edits[q].text[0] = 0;
      if ( line[0] == '.' && line[1] == 'R' )
        pending = 0;
      if ( line[0] != '\t' )
        continue;
      at.depth += inv_split_calls_line_push(line), own = at.depth - at.floor;
      if ( (kind = pop_call(line, &size)) > 0 )
      {
        at.depth -= own > size ? size : own;   /* (inst's template: the callee takes its arguments off) */
        continue;
      }
      if ( kind < 0 && own > 0 )
      {
        amount = q + 1 < in->first[s + 1] && in->line[q + 1][0] == '\t' ? inv_emit_stack_pop_release(in->line[q + 1]) : -1;
        if ( amount > 0 && amount < pending + own && amount <= own )
        {
          at.depth -= amount, edits[++q].edit = INV_POP_NESTED, edits[q].text[0] = 0, ++count;
          continue;
        }
        pending += own, at.depth = at.floor;
        if ( amount == pending )
        {
          edits[++q].edit = (unsigned int)pending < stack_pop_drop_limit_pop ? INV_POP_REGION : INV_POP_KEEP, edits[q].text[0] = 0;
          count += edits[q].edit != INV_POP_KEEP, pending = 0;
          continue;
        }
        if ( (unsigned int)pending < stack_pop_drop_limit_pop )
          edits[q].edit = INV_POP_DROPPED, inv_emit_stack_pop_release_text(pending, edits[q].text, sizeof(edits[q].text)), ++count;
        continue;
      }
      if ( inv_emit_stack_pop_release(line) >= 0 && pending )
        pending = 0, edits[q].edit = INV_POP_MATERIALIZED, ++count;
    }
    {
      /* (a branch's target statement: the flow as at the branch, a conditional one's an arm) */
      int t = in->successors[2 * s + 1], conditional = 0;
      for ( q = in->first[s + 1] - 1; q >= in->first[s] && in->line[q][0] != '\t'; --q )
        ;
      conditional = q >= in->first[s] && inv_lines_branch(in->line[q], &cc, label) && cc <= 10;
      if ( t > s && !into[t].set )
        into[t] = conditional ? (PopFlow){at.depth, at.depth, at.floor, 1, 1} : at;
    }
  }
  free(into), free(targeted);
  return count;
}
