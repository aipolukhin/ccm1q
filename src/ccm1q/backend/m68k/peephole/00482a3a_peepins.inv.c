/* Inverse of peepins (00482a3a), from its code: one code line (`line`, its instruction
   `instruction` a suffix of it) through the window state machine:

     1 + peep_window_text_2 -> 2;  2 + text_3 -> 3, + text_6 -> 6;  4 + text_5 -> 5,
     4 + text_7 (its first 11 characters, any register at [11]: text_7[11], text_8[11]
     become it) -> 7;  7 + text_8 -> 8;  10 + text_11 -> 11      (nothing printed)
     3, 5, 6, 8 + a line "\tBNE\tT": peep_emit_rewrite_prefix, "\tDBF\tDn," and T;
                + "\tBEQ\tT": the prefix, "\tDBF\tDn,", a new internal label line _K,
                  "\tBRA\t", T and the label line _K again                       -> 0
     11 + a branch "\tBcc\t...": the prefix, peep_rewrite_text_11 ("\tTST.L\tDn\n"),
                stage 11 (peep_put_stage 0, 0), the line                         -> 0
     20 + text_20_end: the prefix (the copy back is dropped)                     -> 0
     else: the window printed (peeplab(NULL): peep_abort_window(0), its value to
       peep_label_dangling), then a new window when the instruction opens one (MOVE.W
       Dn,Dm -> 1, SUBQ.W #--1,Dn -> 4 while !opt_16 || ptrf_option == 2; MOVE.L Dn,Am
       -> 10; MOVE.L Dn,Dm, n != m -> 20: the line held, the texts awaited patched with
       its registers), or the line printed (peep_label_dangling 0).

   inv_peepins_cases lists the branches that can give `text` and the state after (a
   transition, a rewrite, the default branch printing or opening) with the window state
   before and the window texts before; inv_peepins_parse parses the text by the branch's
   prints (inv_peep_abort_window_parse over the prefix's or the window's items, then the rewrite's
   texts and the line as the rest, weighted by its readings: the instruction's places
   that take the branch); inv_peepins_member gives the preimage of a rank and
   inv_peepins_rank the rank of one.  The texts before: the call patches them only when it
   opens a window, and only that window kind's; a held line is always an opening's line
   (only openings write the line buffers), ending with the instruction that patched its
   kind's texts, so a window of the opening's own kind was printed with the texts read
   back from its line (one case per place its line can end); the 4 -> 7 move's digits are
   not read before it: kept as after.  The held lines after and the options are read
   where the forward reads them.  (The value peepins returns is the last call's low byte,
   which peep ignores: not inverted.) */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char ins_texts[160] __asm__("DAT_004b4760");
extern char ins_bne[] __asm__("s_BNE_004b4848");
extern char ins_beq[] __asm__("s_BEQ_004b4850");
extern char ins_bra[] __asm__("s_BRA_004b4858");
extern char ins_branch[] __asm__("DAT_004b4860");
extern char ins_move_w_d[] __asm__("s_MOVE.W_D_004b4864");
extern char ins_move_w_comma_d[] __asm__("DAT_004b4870");
extern char ins_subq_w_1_d[] __asm__("s_SUBQ.W_#--1,D_004b4874");
extern char ins_move_l_d[] __asm__("s_MOVE.L_D_004b4884");
extern char ins_move_l_comma_a[] __asm__("DAT_004b4890");
extern char ins_move_l_d_pair[] __asm__("s_MOVE.L_D_004b4894");
extern char ins_move_l_comma_d[] __asm__("DAT_004b48a0");
extern char ins_line_move_w[256] __asm__("DAT_004bb060");
extern char ins_line_subq[256] __asm__("DAT_004bb160");
extern char ins_line_move_l[256] __asm__("DAT_004b9d98");
extern char ins_line_move_l_pair[256] __asm__("DAT_004b9ea0");
extern char ins_opt_16 __asm__("DAT_004be656");
extern short ins_ptrf_option __asm__("DAT_004bdb7a");

#define length_of(t) ((int)strlen(t))
#define same(a, b) (!strcmp((a), (b)))
#define begins_with(text, prefix, n) (!strncmp((text), (prefix), (n)))

/* at most n characters of `from`, ended */
static void copy_text(char *to, const char *from, int n)
{
  const char *end = memchr(from, 0, n);
  int k = end ? (int)(end - from) : n;
  memcpy(to, from, k);
  to[k] = 0;
}

/* the window an instruction opens in the default branch (0: none) */
static int opens(const char *s)
{
  if ( !ins_opt_16 || ins_ptrf_option == 2 )
  {
    if ( begins_with(s, ins_move_w_d, 8) && s[8] && begins_with(s + 9, ins_move_w_comma_d, 2) && s[11] && s[12] == '\n' && !s[13] )
      return 1;
    if ( begins_with(s, ins_subq_w_1_d, 13) && !s[15] )
      return 4;
  }
  if ( begins_with(s, ins_move_l_d, 8) && s[8] && begins_with(s + 9, ins_move_l_comma_a, 2) && s[11] && s[12] == '\n' && !s[13] )
    return 10;
  if ( begins_with(s, ins_move_l_d_pair, 8) && s[8] && begins_with(s + 9, ins_move_l_comma_d, 2) && s[11] && s[12] == '\n' && !s[13]
       && s[8] != s[11] )
    return 20;
  return 0;
}

/* the window kind a state holds: 1 (the MOVE.W line: states 1, 2, 3, 6), 4 (SUBQ.W: 4, 5,
   7, 8), 10 (MOVE.L: 10, 11), 20 (the MOVE.L pair: 20); 0 none */
static int kind_of(int state)
{
  return state == 1 || state == 2 || state == 3 || state == 6 ? 1 : state == 4 || state == 5 || state == 7 || state == 8 ? 4
         : state == 10 || state == 11 ? 10 : state == 20 ? 20 : 0;
}

/* the opening instruction's length (it ends the held line) */
static int opening_length(int kind)
{
  return kind == 4 ? 15 : 13;
}

/* the texts an opening of `kind` patches, from the instruction s */
static void patch_from(int kind, const char *s, char *texts)
{
  if ( kind == 1 )
    texts[INV_REWRITE + 6] = s[8], texts[INV_TEXT_6 + 11] = s[8], texts[INV_TEXT_2 + 13] = s[8], texts[INV_TEXT_3 + 7] = s[11];
  else if ( kind == 4 )
    texts[INV_REWRITE + 6] = s[13], texts[INV_TEXT_5 + 11] = s[13], texts[INV_TEXT_7 + 8] = s[13];
  else if ( kind == 10 )
    texts[INV_TEXT_11 + 11] = s[8], texts[INV_TEXT_11 + 8] = s[11], texts[INV_REWRITE_11 + 8] = s[8];
  else if ( kind == 20 )
    texts[INV_TEXT_20_END + 11] = s[8], texts[INV_TEXT_20_END + 8] = s[11];
}

/* whether the texts after hold the opening instruction's registers */
static int patched_as(int kind, const char *s)
{
  static char texts[160];
  memcpy(texts, ins_texts, 160);
  patch_from(kind, s, texts);
  return !memcmp(texts, ins_texts, 160);
}

/* whether the state's own case takes the line or the instruction (else the default
   branch), with the texts before */
static int takes_line(int state, const char *line)
{
  if ( state == 3 || state == 5 || state == 6 || state == 8 )
    return begins_with(line, ins_bne, 5) || begins_with(line, ins_beq, 5);
  if ( state == 11 )
    return begins_with(line, ins_branch, 2) && line[2] && line[3] && line[4] == '\t';
  return 0;
}

static int takes_instruction(int state, const char *s, const char *texts)
{
  switch ( state )
  {
    case 1:
      return same(s, texts + INV_TEXT_2);
    case 2:
      return same(s, texts + INV_TEXT_3) || same(s, texts + INV_TEXT_6);
    case 4:
      return same(s, texts + INV_TEXT_5) || (begins_with(s, texts + INV_TEXT_7, 11) && s[11] && same(s + 12, texts + INV_TEXT_7 + 12));
    case 7:
      return same(s, texts + INV_TEXT_8);
    case 10:
      return same(s, texts + INV_TEXT_11);
    case 20:
      return same(s, texts + INV_TEXT_20_END);
    default:
      return 0;
  }
}

/* the instruction places of a line that take the default branch and open `opened`
   (0: open nothing): calls with the k-th place's offset when k >= 0; their number */
static int readings(int state, const char *line, int opened, const char *texts, int k)
{
  int n = length_of(line), at, count = 0;
  if ( takes_line(state, line) )
    return 0;
  for ( at = 0; at <= n; ++at )
    if ( opens(line + at) == opened && (!opened || patched_as(opened, line + at)) && !takes_instruction(state, line + at, texts) )
    {
      if ( count == k )
        return at;
      ++count;
    }
  return k >= 0 ? -1 : count;
}

static const int named_states[] = {0, -1, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 20};

static int case_dangling;   /* (the dangling flag before, for put_case) */

static int put_case(InvPeepInsCase *cases, int found, int max, int kind, int state, int line_length, const char *texts)
{
  if ( found >= max )
    return found;
  cases[found].kind = kind, cases[found].state = state, cases[found].line_length = line_length, cases[found].dangling = case_dangling;
  memcpy(cases[found].texts, texts, 160);
  return found + 1;
}

int inv_peepins_cases(const char *text, int dangling, int state_after, InvPeepInsCase *cases, int max)
{
  static const struct
  {
    int after, before, awaited;
  } moves[] = {{2, 1, INV_TEXT_2}, {3, 2, INV_TEXT_3}, {6, 2, INV_TEXT_6}, {5, 4, INV_TEXT_5}, {7, 4, INV_TEXT_7}, {8, 7, INV_TEXT_8}, {11, 10, INV_TEXT_11}};
  int found = 0, k, s, n = length_of(text);
  case_dangling = dangling != 0;
  if ( !n )
    for ( k = 0; k < 7; ++k )
      if ( moves[k].after == state_after && (state_after != 7 || ins_texts[INV_TEXT_8 + 11] == ins_texts[INV_TEXT_7 + 11]) )
        found = put_case(cases, found, max, INV_PEEPINS_MOVE, moves[k].before, -1, ins_texts);
  if ( !state_after )
  {
    for ( s = 3; s <= 8; ++s )
      if ( s == 3 || s == 5 || s == 6 || s == 8 )
        found = put_case(cases, found, max, INV_PEEPINS_DBF, s, -1, ins_texts);
    found = put_case(cases, found, max, INV_PEEPINS_TST_L, 11, -1, ins_texts);
    found = put_case(cases, found, max, INV_PEEPINS_COPY_BACK, 20, -1, ins_texts);
    for ( k = 0; k < (int)(sizeof(named_states) / sizeof(named_states[0])); ++k )
      found = put_case(cases, found, max, INV_PEEPINS_PRINTED, named_states[k], -1, ins_texts);
  }
  if ( state_after == 1 || state_after == 4 || state_after == 10 || state_after == 20 )
  {
    int length = opening_length(state_after), l;
    static char texts[160];
    for ( k = 0; k < (int)(sizeof(named_states) / sizeof(named_states[0])); ++k )
    {
      s = named_states[k];
      if ( kind_of(s) != state_after )
      {
        found = put_case(cases, found, max, INV_PEEPINS_OPENED, s, -1, ins_texts);
        continue;
      }
      /* the window's own kind: its line ends with an opening instruction where the text
         holds one */
      for ( l = length; l <= n && l <= 255; ++l )
      {
        static char instruction[16];
        int q;
        copy_text(instruction, text + l - length, length);
        if ( opens(instruction) != state_after )
          continue;
        for ( q = 0; q < 160; ++q )
          texts[q] = ins_texts[q];
        patch_from(state_after, text + l - length, texts);
        found = put_case(cases, found, max, INV_PEEPINS_OPENED, s, l, texts);
      }
    }
  }
  return found;
}

#define clear_item inv_peep_abort_window_item

/* the BEQ rewrite's tail from i: "_K\n\tBRA\tT_K\n", K a gensym number; T's length or -1 */
static int beq_tail(const char *text, int n, int i, unsigned int *number)
{
  static char label_line[64];
  int first;
  for ( first = 0; i + first < n && text[i + first] != '\n'; ++first )
    ;
  if ( i + first >= n || first + 1 > 62 )
    return -1;
  ++first;
  copy_text(label_line, text + i, first);
  if ( inv_put_internal_label_line(label_line, number) < 0 || !begins_with(text + i + first, ins_bra, 5) || n - i < 2 * first + 5
       || !begins_with(text + n - first, label_line, first) )
    return -1;
  return n - i - 2 * first - 5;
}

static double rest_weight[INV_WINDOW_TEXT + 1];

double inv_peepins_parse(const char *text, int dangling, int state_after, const InvPeepInsCase *c, InvWindowParse *parse)
{
  int n = length_of(text), items, i;
  parse->text = text, parse->n = n, parse->value = -1, parse->items = 0, parse->accept = 0;
  if ( n > INV_WINDOW_TEXT )
    return 0;
  for ( i = 0; i <= n; ++i )
    rest_weight[i] = 0;
  switch ( c->kind )
  {
    case INV_PEEPINS_MOVE:
      return 1;
    case INV_PEEPINS_DBF:
    case INV_PEEPINS_TST_L:
    case INV_PEEPINS_COPY_BACK:
    {
      items = inv_peep_prefix_items(dangling, c->texts, c->state, parse);
      if ( c->kind == INV_PEEPINS_COPY_BACK )
        return inv_peep_abort_window_parse(parse);
      clear_item(&parse->item[items], INV_WINDOW_TEXT);
      copy_text(parse->tab_text[2], c->texts + (c->kind == INV_PEEPINS_DBF ? INV_REWRITE : INV_REWRITE_11), 16);
      parse->item[items++].text = parse->tab_text[2];
      if ( c->kind == INV_PEEPINS_TST_L )
        clear_item(&parse->item[items++], INV_WINDOW_STAGE);
      clear_item(&parse->item[items], INV_WINDOW_REST);
      parse->item[items].max = INV_WINDOW_TEXT, parse->item[items++].weight = rest_weight;
      parse->items = items;
      /* the line's readings from each start: the BNE target, the BEQ tail; the branch */
      for ( i = 0; i <= n; ++i )
        if ( c->kind == INV_PEEPINS_DBF )
        {
          unsigned int number;
          rest_weight[i] = (5 + n - i <= 255) + (beq_tail(text, n, i, &number) >= 0 && 5 + beq_tail(text, n, i, &number) <= 255);
        }
        else
          rest_weight[i] = n - i <= 255 && takes_line(11, text + i);
      return inv_peep_abort_window_parse(parse);
    }
    case INV_PEEPINS_PRINTED:
    {
      /* the readings of the line text[i..n): the places r of its instruction opening nothing
         and not taken by the state's case, unless the case takes the line itself */
      static double from[INV_WINDOW_TEXT + 2];
      items = inv_peep_abort_items(0, dangling, c->texts, c->state, parse);
      for ( i = n, from[n + 1] = 0; i >= 0; --i )
        from[i] = from[i + 1] + (!opens(text + i) && !takes_instruction(c->state, text + i, c->texts));
      for ( i = 0; i <= n; ++i )
        rest_weight[i] = n - i <= 255 && !takes_line(c->state, text + i) ? from[i] : 0;
      clear_item(&parse->item[items], INV_WINDOW_REST);
      parse->item[items].max = 255, parse->item[items++].weight = rest_weight;
      parse->items = items;
      return inv_peep_abort_window_parse(parse);
    }
    case INV_PEEPINS_OPENED:
    {
      const char *held = state_after == 1 ? ins_line_move_w : state_after == 4 ? ins_line_subq : state_after == 10 ? ins_line_move_l : ins_line_move_l_pair;
      items = inv_peep_abort_items(0, dangling, c->texts, c->state, parse);
      if ( c->line_length >= 0 )
        parse->item[0].least = parse->item[0].max = c->line_length;
      rest_weight[n] = readings(c->state, held, state_after, c->texts, -1);
      clear_item(&parse->item[items], INV_WINDOW_REST);
      parse->item[items].max = 0, parse->item[items++].weight = rest_weight;
      parse->items = items;
      return inv_peep_abort_window_parse(parse);
    }
    default:
      return 0;
  }
}

void inv_peepins_member(const char *text, int state_after, const InvPeepInsCase *c, const InvWindowParse *parse, double rank, InvPeepIns *out)
{
  static InvWindowMember member;
  int n = length_of(text), k, q, start;
  out->state = c->state, out->line[0] = 0, out->instruction_at = -1, out->head_unknown = 0, out->internal_label = -1;
  out->printed_window = 0, out->dangling_after = 0;
  for ( k = 0; k < 160; ++k )
    out->texts[k] = c->texts[k];
  for ( k = 0; k < 3; ++k )
    out->window.stage[k].comments[0] = out->window.stage[k].label[0] = 0;
  out->window.state = c->state, out->window.line[0] = 0, out->window.result = 0;
  if ( c->kind == INV_PEEPINS_MOVE )
  {
    static const int awaited[][2] = {{1, INV_TEXT_2}, {7, INV_TEXT_8}, {10, INV_TEXT_11}};
    int place = state_after == 3 ? INV_TEXT_3 : state_after == 6 ? INV_TEXT_6 : state_after == 5 ? INV_TEXT_5 : state_after == 7 ? INV_TEXT_7 : -1;
    for ( k = 0; k < 3 && place < 0; ++k )
      if ( awaited[k][0] == c->state )
        place = awaited[k][1];
    copy_text(out->line, c->texts + place, 16);
    out->instruction_at = 0, out->head_unknown = 1, out->dangling_after = c->dangling;   /* (nothing printed) */
    return;
  }
  inv_peep_abort_window_member(parse, rank, &member);
  inv_peep_window_of(parse, &member, c->state, &out->window);
  start = member.at[parse->items - 1];
  if ( c->kind == INV_PEEPINS_PRINTED || c->kind == INV_PEEPINS_OPENED )
  {
    const char *held = state_after == 1 ? ins_line_move_w : state_after == 4 ? ins_line_subq : state_after == 10 ? ins_line_move_l : ins_line_move_l_pair;
    out->printed_window = 1;
    out->dangling_after = c->kind == INV_PEEPINS_OPENED ? out->window.result : 0;
    if ( c->kind == INV_PEEPINS_PRINTED )
      copy_text(out->line, text + start, n - start);
    else
      copy_text(out->line, held, 255);
    out->instruction_at = readings(c->state, out->line, c->kind == INV_PEEPINS_OPENED ? state_after : 0, c->texts, (int)member.weight_rank);
    return;
  }
  /* the rewrites: the prefix's value, then the line */
  out->printed_window = 2;
  for ( k = 0, q = 0; k < parse->items && q < (c->state == 11 || c->state == 20 ? 1 : c->state == 5 ? 2 : 3); ++k )
    if ( parse->item[k].kind == INV_WINDOW_STAGE )
      out->dangling_after = member.stage[k].label[0] != 0, ++q;
  if ( c->kind == INV_PEEPINS_COPY_BACK )
  {
    copy_text(out->line, c->texts + INV_TEXT_20_END, 16);
    out->instruction_at = 0, out->head_unknown = 1;
  }
  else if ( c->kind == INV_PEEPINS_TST_L )
    copy_text(out->line, text + start, n - start);
  else if ( member.weight_rank < 1 && 5 + n - start <= 255 )
    copy_text(out->line, ins_bne, 5), copy_text(out->line + 5, text + start, n - start);
  else
  {
    unsigned int number = 0;
    int t = beq_tail(text, n, start, &number), first = (n - start - t - 5) / 2;
    copy_text(out->line, ins_beq, 5), copy_text(out->line + 5, text + start + first + 5, t);
    out->internal_label = (int)number;
  }
}

/* the rank of a preimage in its case (-1: not one of its preimages) */
double inv_peepins_rank(const char *text, int state_after, const InvPeepInsCase *c, const InvWindowParse *parse, const InvPeepIns *ins)
{
  static InvWindowMember member;
  int n = length_of(text), k, at = 0, flag = 0, s = 0;
  if ( ins->state != c->state )
    return -1;
  if ( c->kind == INV_PEEPINS_MOVE )
  {
    static InvPeepIns only;
    inv_peepins_member(text, state_after, c, parse, 0, &only);
    return ins->head_unknown && same(ins->line, only.line) ? 0 : -1;
  }
  /* the window's places from its pieces, then the line's reading */
  k = inv_peep_window_places(parse, &ins->window, &member);
  member.weight_rank = 0;
  if ( k < parse->items )
  {
    if ( c->kind == INV_PEEPINS_PRINTED || c->kind == INV_PEEPINS_OPENED )
    {
      int r, count = 0;
      for ( r = 0; r < ins->instruction_at; ++r )
        if ( opens(ins->line + r) == (c->kind == INV_PEEPINS_OPENED ? state_after : 0)
             && (c->kind != INV_PEEPINS_OPENED || patched_as(state_after, ins->line + r)) && !takes_instruction(c->state, ins->line + r, c->texts) )
          ++count;
      member.weight_rank = count;
    }
    else if ( c->kind == INV_PEEPINS_DBF )
      member.weight_rank = begins_with(ins->line, ins_beq, 5) && 5 + n - member.at[k] <= 255;
  }
  at = n, (void)flag, (void)s;
  /* the line as the branch reads it from the text (or holds it) */
  if ( k < parse->items )
  {
    static char reading[256];
    const char *rest = text + member.at[k];
    if ( c->kind == INV_PEEPINS_PRINTED || c->kind == INV_PEEPINS_TST_L )
      copy_text(reading, rest, 255);
    else if ( c->kind == INV_PEEPINS_OPENED )
      copy_text(reading, state_after == 1 ? ins_line_move_w : state_after == 4 ? ins_line_subq : state_after == 10 ? ins_line_move_l : ins_line_move_l_pair, 255);
    else
    {
      static InvPeepIns as_read;
      inv_peepins_member(text, state_after, c, parse, inv_peep_abort_window_rank(parse, &member), &as_read);
      copy_text(reading, as_read.line, 255);
    }
    if ( !same(reading, ins->line) )
      return -1;
  }
  member.at[parse->items] = at;
  return inv_peep_abort_window_rank(parse, &member);
}

/* the code's own tests, for peep's inverse: the window an instruction opens, whether a
   state's case takes the line (its instruction with `texts`), the texts an opening patches */
int inv_peepins_opens(const char *instruction)
{
  return opens(instruction);
}

int inv_peepins_takes(int state, const char *line, const char *instruction, const char *texts)
{
  return takes_line(state, line) || takes_instruction(state, instruction, texts);
}

void inv_peepins_patch(int kind, const char *instruction, char *texts)
{
  patch_from(kind, instruction, texts);
}
