/* Inverse of peep_abort_window (0048212e), from its code: the window peepins holds is
   printed back as it came, by peep_window_state:

     0                 a newline when a label was dangling (peep_label_dangling)
     1, 4, 10, 20      the held line, its stage (newline_after_last)
     2, 5, 7, 11       the line, the first stage (0, 0), a tab and the text awaited in the
                       first state, the second stage (0, newline_after_last)
     3, 6, 8           the same with a third stage after a tab and the second text
     others            nothing

   peep_label_dangling, peep_window_state are 0 after it; it returns the last stage's
   peep_put_stage value (0 for the states without one).

   A window prints a sequence of items (a line, stages, texts) with no marks between
   them, so its preimages are the parses of the text by that sequence.  inv_peep_abort_window_parse
   counts them for every position and item from the right (count[k][i][flag]: the parses
   of text[i..n) by items k.., flag the previous item's value, a stage's newline before),
   with prefix sums, in O(16 n) per item: a stage's three families (as inv_peep_put_stage)
   have their free ends at fixed places (the comments' newlines, the label's first
   newline, at most 16 label characters: peeplab, the only writer of a label, keeps no
   more; comments at most 511: their half of the buffer).  inv_peep_abort_window_member gives the
   parse of a rank, inv_peep_abort_window_rank the rank of a parse (-1: none), each O(n) per item.

   inv_peep_abort_window: the parses of `text` as the window of `state` (-1: the states
   the switch does not name) printed with the window texts `texts` (the ten at
   DAT_004b4760, 16 bytes each, as the forward read them), the given newline_after_last
   and dangling flag; their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

static double prefix_0[INV_WINDOW_TEXT + 2], prefix_1[INV_WINDOW_TEXT + 2], plain_0[INV_WINDOW_TEXT + 2], plain_1[INV_WINDOW_TEXT + 2];
static double after_sums[2][INV_WINDOW_TEXT + 2], first_sums[INV_WINDOW_TEXT + 2];
static int next_newline[INV_WINDOW_TEXT + 1], next_tab[INV_WINDOW_TEXT + 1];
static int comment_end[INV_WINDOW_TEXT + 1], octal_run[INV_WINDOW_TEXT + 2], next_blank[INV_WINDOW_TEXT + 1];

static int at_most(int a, int b)
{
  return a < b ? a : b;
}

/* the sum over [a, b] of a prefix array (0 when empty) */
static double sum(const double *prefix, int a, int b)
{
  return b < a ? 0 : prefix[b + 1] - prefix[a];
}

static int matches(const char *text, int n, int i, const char *t)
{
  int m = (int)strlen(t);
  return i + m <= n && !memcmp(text + i, t, m);
}

#define length_of(t) ((int)strlen(t))

/* the next newline and tab at or after each position */
static void scan(const InvWindowParse *parse)
{
  const char *t = parse->text;
  int i, n = parse->n;
  for ( i = n, next_newline[n] = next_tab[n] = next_blank[n] = n; i-- > 0; )
  {
    next_newline[i] = t[i] == '\n' ? i : next_newline[i + 1], next_tab[i] = t[i] == '\t' ? i : next_tab[i + 1];
    next_blank[i] = t[i] == '\t' || t[i] == ' ' || t[i] == '\n' ? i : next_blank[i + 1];
  }
  /* a comment line from i (blanks, then ';', to its newline): its end after the newline */
  for ( i = n, octal_run[n] = octal_run[n + 1] = 0, comment_end[n] = -1; i-- > 0; )
  {
    int k = i;
    octal_run[i] = t[i] >= '0' && t[i] <= '7' ? octal_run[i + 1] + 1 : 0;
    while ( k < n && (t[k] == ' ' || t[k] == '\t') )
      ++k;
    comment_end[i] = k < n && t[k] == ';' && next_newline[k] < n ? next_newline[k] + 1 : -1;
  }
}

/* the ends e of a stage's label from s, a range [*low, *high] */
static void label_ends(const InvWindowParse *parse, const InvWindowItem *item, int s, int *low, int *high)
{
  const char *t = parse->text;
  int n = parse->n;
  if ( !item->statement_labels )
  {
    *low = s + 1, *high = at_most(at_most(next_newline[s], s + 16), n);
    return;
  }
  /* "_8" or "_9", then octal digits (is_statement_label: longer than 2) */
  if ( s + 3 <= n && t[s] == '_' && (t[s + 1] == '8' || t[s + 1] == '9') && octal_run[s + 2] )
    *low = s + 3, *high = at_most(s + 2 + octal_run[s + 2], s + 16);
  else
    *low = 1, *high = 0;
}

double inv_peep_abort_window_parse(InvWindowParse *parse)
{
  const char *text = parse->text;
  int n = parse->n, k, i, f;
  scan(parse);
  for ( i = 0; i <= n; ++i )
    for ( f = 0; f < 2; ++f )
      parse->count[parse->items][i][f] = parse->value >= 0 && f != parse->value ? 0 : parse->accept ? parse->accept[i] : i == n;
  for ( k = parse->items - 1; k >= 0; --k )
  {
    const InvWindowItem *item = &parse->item[k];
    double (*next)[2] = parse->count[k + 1], (*here)[2] = parse->count[k];
    /* the next item's counts summed: all, and those starting after a character that is not
       a newline (comments printed last end so) */
    for ( i = 0, prefix_0[0] = prefix_1[0] = plain_0[0] = plain_1[0] = 0; i <= n; ++i )
    {
      int plain = i >= 1 && text[i - 1] != '\n';
      prefix_0[i + 1] = prefix_0[i] + next[i][0], prefix_1[i + 1] = prefix_1[i] + next[i][1];
      plain_0[i + 1] = plain_0[i] + (plain ? next[i][0] : 0), plain_1[i + 1] = plain_1[i] + (plain ? next[i][1] : 0);
    }
    if ( item->kind == INV_WINDOW_STAGE )
    {
      int a3 = item->newline_after != 0, a2, least = item->comments_least, some = least > 1 ? least : 1, low, high;
      int bare = item->labelled != 1, labelled = item->labelled != 0;   /* (the families allowed) */
      /* the label after comments ending at c (text[c - 1] a newline): its ends, summed */
      for ( a2 = 0; a2 < 2; ++a2 )
        for ( i = 0, after_sums[a2][0] = 0; i <= n; ++i )
        {
          double w = 0;
          int s = i + a2;
          if ( i >= 1 && text[i - 1] == '\n' && s <= n && (!a2 || (i < n && text[i] == '\n')) )
          {
            label_ends(parse, item, s, &low, &high);
            if ( a3 )
            {
              int e = next_newline[s];
              if ( e < n && e >= low && e <= high )
                w = next[e + 1][0];
            }
            else
              w = sum(prefix_1, low, high);
          }
          after_sums[a2][i + 1] = after_sums[a2][i] + w;
        }
      /* the label first ending at e (no newline after it), then comments e .. j */
      for ( i = 0, first_sums[0] = 0; i <= n; ++i )
        first_sums[i + 1] = first_sums[i] + (least ? 0 : next[i][1]) + (item->comment_lines ? 0 : sum(plain_1, i + some, at_most(n, i + 511)));
      for ( i = 0; i <= n; ++i )
        for ( f = 0; f < 2; ++f )
        {
          int a = item->newline_before ? f : 0, s = i + a;
          double total = 0;
          if ( !item->comment_lines )
          {
            if ( bare )
              total = sum(prefix_0, i + least, at_most(n, i + 511));                           /* no label */
            if ( labelled && i + some <= at_most(n, i + 511) )
              total += after_sums[a][at_most(n, i + 511) + 1] - after_sums[a][i + some];      /* after comments */
          }
          else
          {
            /* whole comment lines: their ends, a chain bounded by the 511 characters */
            int j;
            for ( j = i; j >= 0 && j - i <= 511; j = comment_end[j] )
            {
              if ( bare && j - i >= least )
                total += next[j][0];
              if ( labelled && j > i && j - i >= least )
                total += after_sums[a][j + 1] - after_sums[a][j];
            }
          }
          if ( labelled && (!a || (i < n && text[i] == '\n')) )
          {
            label_ends(parse, item, s, &low, &high);
            if ( a3 )
            {
              int e = next_newline[s];
              if ( e < n && e >= low && e <= high )
                total += (least ? 0 : next[e + 1][0]) + (item->comment_lines ? 0 : sum(plain_0, e + 1 + some, at_most(n, e + 1 + 511)));
            }
            else
              total += sum(first_sums, low, high);
          }
          here[i][f] = total;
        }
    }
    else
      for ( i = 0; i <= n; ++i )
        for ( f = 0; f < 2; ++f )
        {
          double total = 0;
          if ( item->kind == INV_WINDOW_LINE )
            total = sum(prefix_0, i + item->least, at_most(n, i + item->max));
          else if ( item->kind == INV_WINDOW_FIELD )
          {
            int s = i + (item->dangling != 0);
            if ( !item->dangling || (i < n && text[i] == '\n') )
              total = (item->least ? 0 : next[s][0])
                      + (s < n && text[s] == ';' ? 0 : sum(prefix_1, s + (item->least > 1 ? item->least : 1), at_most(next_blank[s], s + item->max)));   /* (a label: no blank, not a comment) */
          }
          else if ( item->kind == INV_WINDOW_TEXT )
            total = matches(text, n, i, item->text) ? next[i + length_of(item->text)][0] : 0;
          else if ( item->kind == INV_WINDOW_REST )
            total = n - i <= item->max ? (item->weight ? item->weight[i] : 1) * next[n][0] : 0;
          here[i][f] = total;
        }
  }
  return parse->count[0][0][0];
}

/* the alternatives of item k at position i, flag f, in rank order: the end, the flag after,
   the parses after it, the stage pair */
typedef struct
{
  int end, flag;
  double count;
  InvPeepStage stage;
} Alternative;

static void part(char *to, const char *from, int length)
{
  memcpy(to, from, length);
  to[length] = 0;
}

/* take(alternative) for each in order until it returns nonzero: 1 stopped, 0 not */
static int alternatives(const InvWindowParse *parse, int k, int i, int f, int (*take)(const Alternative *, void *), void *context)
{
  const InvWindowItem *item = &parse->item[k];
  const char *text = parse->text;
  double (*next)[2] = parse->count[k + 1];
  int n = parse->n, j, c, e;
  Alternative a;
  a.stage.comments[0] = a.stage.label[0] = 0;
  if ( item->kind == INV_WINDOW_STAGE )
  {
    int a2 = item->newline_before ? f : 0, a3 = item->newline_after != 0, s, least = item->comments_least, low, high;
    /* no label */
    for ( j = i; j >= 0 && j <= at_most(n, i + 511) && item->labelled != 1; j = item->comment_lines ? comment_end[j] : j + 1 )
    {
      if ( j - i < least )
        continue;
      part(a.stage.comments, text + i, j - i), a.stage.label[0] = 0;
      a.end = j, a.flag = 0, a.count = next[j][0];
      if ( a.count > 0 && take(&a, context) )
        return 1;
    }
    if ( !item->labelled )
      return 0;
    /* the label after comments ending at c */
    for ( c = item->comment_lines ? comment_end[i] : i + (least > 1 ? least : 1); c >= 0 && c <= at_most(n, i + 511);
          c = item->comment_lines ? comment_end[c] : c + 1 )
    {
      s = c + a2;
      if ( c - i < least || text[c - 1] != '\n' || s > n || (a2 && (c >= n || text[c] != '\n')) )
        continue;
      label_ends(parse, item, s, &low, &high);
      for ( e = low; e <= high; ++e )
      {
        if ( a3 && (e != next_newline[s] || e >= n) )
          continue;
        part(a.stage.comments, text + i, c - i), part(a.stage.label, text + s, e - s);
        a.end = e + a3, a.flag = !a3, a.count = next[a.end][a.flag];
        if ( a.count > 0 && take(&a, context) )
          return 1;
      }
    }
    /* the label first, then comments not ending with a newline */
    s = i + a2;
    if ( a2 && (i >= n || text[i] != '\n') )
      return 0;
    label_ends(parse, item, s, &low, &high);
    for ( e = low; e <= high; ++e )
    {
      int b = e + a3;
      if ( a3 && (e != next_newline[s] || e >= n) )
        continue;
      for ( j = b + least; j <= at_most(n, b + 511); ++j )
      {
        if ( j > b && item->comment_lines )
          break;               /* (whole lines end with a newline: none printed last) */
        if ( j > b && text[j - 1] == '\n' )
          continue;
        part(a.stage.label, text + s, e - s), part(a.stage.comments, text + b, j - b);
        a.end = j, a.flag = !a3, a.count = next[j][a.flag];
        if ( a.count > 0 && take(&a, context) )
          return 1;
      }
    }
    return 0;
  }
  if ( item->kind == INV_WINDOW_LINE )
    for ( j = i + item->least; j <= at_most(n, i + item->max); ++j )
    {
      a.end = j, a.flag = 0, a.count = next[j][0];
      if ( a.count > 0 && take(&a, context) )
        return 1;
    }
  else if ( item->kind == INV_WINDOW_FIELD )
  {
    int s = i + (item->dangling != 0);
    if ( !item->dangling || (i < n && text[i] == '\n') )
      for ( j = s + item->least; j <= at_most(next_blank[s], s + item->max); ++j )
      {
        if ( j > s && text[s] == ';' )
          break;
        a.end = j, a.flag = j > s, a.count = next[j][a.flag];
        if ( a.count > 0 && take(&a, context) )
          return 1;
      }
  }
  else if ( item->kind == INV_WINDOW_TEXT )
  {
    if ( matches(text, n, i, item->text) )
    {
      a.end = i + length_of(item->text), a.flag = 0, a.count = next[a.end][0];
      if ( a.count > 0 && take(&a, context) )
        return 1;
    }
  }
  else if ( item->kind == INV_WINDOW_REST && n - i <= item->max )
  {
    a.end = n, a.flag = 0, a.count = (item->weight ? item->weight[i] : 1) * next[n][0];
    if ( a.count > 0 && take(&a, context) )
      return 1;
  }
  return 0;
}

typedef struct
{
  double rank;
  const InvWindowMember *member;
  int k;
  Alternative chosen;
} Walk;

static int take_by_rank(const Alternative *a, void *context)
{
  Walk *w = context;
  if ( w->rank < a->count )
  {
    w->chosen = *a;
    return 1;
  }
  w->rank -= a->count;
  return 0;
}

void inv_peep_abort_window_member(const InvWindowParse *parse, double rank, InvWindowMember *out)
{
  int k, i = 0, f = 0;
  Walk w;
  scan(parse);
  w.rank = rank;
  out->at[0] = 0, out->weight_rank = 0;
  for ( k = 0; k < parse->items; ++k )
  {
    if ( !alternatives(parse, k, i, f, take_by_rank, &w) )
    {
      out->at[k + 1] = -1;
      return;
    }
    out->stage[k] = w.chosen.stage;
    i = w.chosen.end, f = w.chosen.flag, out->at[k + 1] = i;
  }
  out->weight_rank = w.rank;         /* (the rank within the end's weight) */
}

static int same_stage(const InvPeepStage *a, const InvPeepStage *b)
{
  return !strcmp(a->comments, b->comments) && !strcmp(a->label, b->label);
}

static int take_member(const Alternative *a, void *context)
{
  Walk *w = context;
  if ( a->end == w->member->at[w->k + 1] && same_stage(&a->stage, &w->member->stage[w->k]) )
  {
    w->chosen = *a;
    return 1;
  }
  w->rank += a->count;
  return 0;
}

double inv_peep_abort_window_rank(const InvWindowParse *parse, const InvWindowMember *member)
{
  int k, i = 0, f = 0;
  Walk w;
  double rank = 0;
  scan(parse);
  w.member = member;
  for ( k = 0; k < parse->items; ++k )
  {
    w.k = k, w.rank = 0;
    if ( member->at[k] != i || !alternatives(parse, k, i, f, take_member, &w) )
      return -1;
    rank += w.rank;          /* (the alternatives before, each with its parses after) */
    if ( parse->item[k].kind == INV_WINDOW_REST && !parse->accept )
      rank += member->weight_rank;
    i = w.chosen.end, f = w.chosen.flag;
  }
  if ( parse->accept )
    return rank + member->weight_rank;
  return i == parse->n ? rank : -1;
}

/* the switch's cases: the stages printed, the texts before the second and third (their
   places in the block of ten) */
static const struct
{
  int state, stages;
  int texts[2];
} abort_cases[] = {
  {1, 1, {0, 0}},
  {2, 2, {INV_TEXT_2, 0}},
  {3, 3, {INV_TEXT_2, INV_TEXT_3}},
  {4, 1, {0, 0}},
  {5, 2, {INV_TEXT_5, 0}},
  {6, 3, {INV_TEXT_2, INV_TEXT_6}},
  {7, 2, {INV_TEXT_7, 0}},
  {8, 3, {INV_TEXT_7, INV_TEXT_8}},
  {10, 1, {0, 0}},
  {11, 2, {INV_TEXT_11, 0}},
  {20, 1, {0, 0}},
};
#define ABORT_CASES ((int)(sizeof(abort_cases) / sizeof(abort_cases[0])))

/* the stages a state holds (0: state 0 and the states the switch does not name); its last
   is the one peeplab, peepcmts and peepcmtc feed */
int inv_peep_window_stages(int state)
{
  int c;
  for ( c = 0; c < ABORT_CASES; ++c )
    if ( abort_cases[c].state == state )
      return abort_cases[c].stages;
  return 0;
}

/* "\t" and a window text, as the forward prints them (fputc 9, fputs) */
void inv_peep_tab_text(const char *texts, int place, char *out)
{
  int q;
  out[0] = '\t';
  for ( q = 0; q < 15 && texts[place + q]; ++q )
    out[q + 1] = texts[place + q];
  out[q + 1] = 0;
}

void inv_peep_abort_window_item(InvWindowItem *item, int kind)
{
  item->kind = kind, item->text = 0, item->newline_before = item->newline_after = 0, item->labelled = -1, item->comments_least = 0;
  item->comment_lines = item->statement_labels = 0, item->dangling = 0, item->least = 0, item->max = 0, item->weight = 0;
}
#define clear_item inv_peep_abort_window_item

int inv_peep_abort_items(int newline_after_last, int dangling, const char *texts, int state, InvWindowParse *parse)
{
  int c, k, items = 0;
  for ( c = 0; c < ABORT_CASES && abort_cases[c].state != state; ++c )
    ;
  if ( c == ABORT_CASES )
  {
    /* state 0: the dangling label's newline; the others: nothing */
    if ( state == 0 && dangling )
      clear_item(&parse->item[items], INV_WINDOW_TEXT), parse->item[items++].text = "\n";
    return parse->items = items;
  }
  clear_item(&parse->item[items], INV_WINDOW_LINE), parse->item[items++].max = 255;
  for ( k = 0; k < abort_cases[c].stages; ++k )
  {
    if ( k )
    {
      inv_peep_tab_text(texts, abort_cases[c].texts[k - 1], parse->tab_text[k - 1]);
      clear_item(&parse->item[items], INV_WINDOW_TEXT), parse->item[items++].text = parse->tab_text[k - 1];
    }
    clear_item(&parse->item[items], INV_WINDOW_STAGE);
    parse->item[items++].newline_after = k == abort_cases[c].stages - 1 ? newline_after_last : 0;
  }
  return parse->items = items;
}

double inv_peep_abort_window(const char *text, int newline_after_last, int dangling, const char *texts, int state, int value, InvWindowParse *parse)
{
  parse->text = text, parse->n = length_of(text), parse->value = value, parse->accept = 0;
  if ( parse->n > INV_WINDOW_TEXT )
    return 0;
  /* (no stage: the value is 0) */
  if ( !inv_peep_abort_items(newline_after_last, dangling, texts, state, parse) || !inv_peep_window_stages(state) )
    parse->value = value > 0 ? 2 : -1;
  return inv_peep_abort_window_parse(parse);
}

/* the window of a parse: its line (or field) and stages, the value of its last stage */
void inv_peep_window_of(const InvWindowParse *parse, const InvWindowMember *member, int state, InvPeepWindow *out)
{
  int k, s = 0, q;
  out->state = state, out->line[0] = 0, out->result = 0;
  for ( k = 0; k < 3; ++k )
    out->stage[k].comments[0] = out->stage[k].label[0] = 0;
  for ( k = 0; k < parse->items; ++k )
    if ( parse->item[k].kind == INV_WINDOW_LINE || parse->item[k].kind == INV_WINDOW_FIELD )
    {
      int from = member->at[k] + (parse->item[k].kind == INV_WINDOW_FIELD && parse->item[k].dangling);
      for ( q = from; q < member->at[k + 1]; ++q )
        out->line[q - from] = parse->text[q];
      out->line[member->at[k + 1] - from] = 0;
    }
    else if ( parse->item[k].kind == INV_WINDOW_STAGE && s < 3 )
    {
      out->stage[s++] = member->stage[k];
      out->result = member->stage[k].label[0] && !parse->item[k].newline_after;
    }
}

/* a window's places in a parse (from its pieces' printed lengths: the line or field, the
   stages, the texts) up to the first rest item, whose index it returns (items: none) */
int inv_peep_window_places(const InvWindowParse *parse, const InvPeepWindow *window, InvWindowMember *member)
{
  int k, at = 0, flag = 0, s = 0;
  for ( k = 0; k < parse->items; ++k )
  {
    const InvWindowItem *item = &parse->item[k];
    member->at[k] = at;
    member->stage[k].comments[0] = member->stage[k].label[0] = 0;
    if ( item->kind == INV_WINDOW_REST )
      break;
    if ( item->kind == INV_WINDOW_LINE )
      at += length_of(window->line), flag = 0;
    else if ( item->kind == INV_WINDOW_FIELD )
      at += (item->dangling != 0) + length_of(window->line), flag = window->line[0] != 0;
    else if ( item->kind == INV_WINDOW_TEXT )
      at += length_of(item->text), flag = 0;
    else
    {
      const InvPeepStage *stage = &window->stage[s++];
      int l = length_of(stage->label);
      member->stage[k] = *stage;
      at += length_of(stage->comments) + (l ? (item->newline_before && flag) + l + (item->newline_after != 0) : 0);
      flag = l && !item->newline_after;
    }
  }
  member->at[k < parse->items ? k : parse->items] = at;
  member->weight_rank = 0;
  if ( k < parse->items )
    member->at[parse->items] = parse->n;
  return k;
}

/* the rank of a window (no rest item) in its parse, -1: none */
double inv_peep_window_rank(const InvWindowParse *parse, const InvPeepWindow *window)
{
  static InvWindowMember member;
  inv_peep_window_places(parse, window, &member);
  return inv_peep_abort_window_rank(parse, &member);
}
