/* Inverse of peep (004667cf), from its code.  peep reads the temporary stream line by line
   (fgets, 256) and prints the final text:

     "\n"                      nothing
     '.' lines                 compiler comment markers: nothing, and nothing for any
                               other line between a start and an end marker
     '!' text                  the pending label flushed, the window printed
                               (peeplab(NULL)), the text without its newline; raw open
     '='                       raw open: a newline, raw closed; else nothing
     '?' line                  as a tab line, its registers substituted
     raw open                  ';' lines nothing (others: an internal error)
     ';' comment               peepcmts: into the window's last stage, or printed as is
     a label at column 0       the pending label flushed; outside the code section the
                               line as is; else peeplab(label): a statement label into
                               the window, or the window printed (peep_abort_window(1));
                               alone on its line and not kept: it becomes the pending
                               label; with an instruction: as below
     an instruction            "\tREGION\t" lines: flushed, peeplab("") prints the window,
                               the line as is, the code section switched by its name;
                               outside the code section: flushed, as is; a pending label
                               is merged in front of it; its registers substituted, then
                               peepins (the window machine)
   and at the end a raw newline, the pending label, peep_finish (the window printed).

   The inverse describes the inputs compactly: a lattice over the final text.  A node is a
   position and the control state the code keeps between lines (the code section, raw
   open, peep_label_dangling, and after a window was printed what its closing line must
   be: an instruction peepins' default branch takes, not the window state's case, a raw
   line or the end (peep_abort_window(0)); a label line closing it or a region directive
   (peep_abort_window(1)); a flusher after a pending label printed).  An edge is the lines
   printing the next piece: a comment, an instruction printed as is, a pending label
   merged into its instruction or flushed alone, a raw line with its '=', a region
   directive, a line outside the code section, the end, and a window episode: the line
   that opens a window (peepins' openings) held with its stages until the window is
   printed (inv_peep_abort_window's items: the comments whole comment lines, the labels
   statement labels, the window texts patched from the opening instruction; one parse
   for all the ends, weighted by the inputs after each end) or rewritten (DBF, TST.L,
   the copy back: the prefix's items, the rewrite's text, the branch line).  inv_peep
   counts the inputs from each node from the right; inv_peep_member gives the input of
   a rank, in its normal form:

     the droppable lines left out (empty lines, compiler comment blocks, '=' with raw
       closed, comments with raw open): any number may stand where they print nothing;
     a pending label right before the line that consumes it (merged or flushed): it may
       stand before the comment lines printed meanwhile;
     a window's stored label after its stage's comments (it may stand anywhere among
       them, or in front of the next transition line's instruction);
     the lines whose text is not printed (a transition, a rewritten window's lines) as a
       tab and the instruction (any blanks or label field before it);
     one raw line per raw output line; register names where the code may have written
       placeholders (inv_peep_subst_registers_sites gives them).

   Not inverted: lines longer than 255 characters (read in pieces), a comment that does
   not fit its window stage (peepcmts' full branch), a statement label stored from the
   window's closing line itself, the W2 DBF rewrite opened by a closing line. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *peep_region_directive __asm__("PTR_s_REGION_004ae7c8");
extern char *peep_code_section_name __asm__("DAT_004be5e0");
extern char peep_texts_live[160] __asm__("DAT_004b4760");

enum { E_COMMENT = 1, E_PLAIN, E_MERGE, E_FLUSH, E_RAW_LINE, E_RAW_END, E_REGION, E_OUTSIDE, E_END, E_ABORTED, E_COPY_BACK, E_DBF_BNE, E_DBF_BEQ, E_TST_L };
enum { CLOSE_NONE, CLOSE_DEFAULT, CLOSE_LABEL, CLOSE_FLUSHER };

#define F_CODE 1u
#define F_RAW 2u
#define F_DANGLING 4u
#define F_TAKEN 32u
#define F_STORED (1u << 27)   /* (DEFAULT: the closing line's statement label went into the window's last stage) */
#define F_FINAL 0xffffffffu
#define CLOSE_OF(f) (((f) >> 3) & 3u)
#define STATE_OF(f) (((f) >> 6) & 31u)
#define X_OF(f) ((int)(((f) >> 11) & 255u))
#define Y_OF(f) ((int)(((f) >> 19) & 255u))
#define START_FLAGS flags_of(1, 0, 0, CLOSE_NONE, 0, 0, 0, 0)
#define EPISODE_LIMIT 1900
#define EPISODE_ENDS 64

extern int lib_printf_trace(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int flush_trace(void) __asm__("FUN_004952c8");
char *getenv(const char *name);
static int peep_trace;   /* INV_PEEP_TRACE: the nodes built, the members' edges */

static unsigned int flags_of(int code, int raw, int dangling, int close, int taken, int state, int x, int y)
{
  return (code ? F_CODE : 0) | (raw ? F_RAW : 0) | (dangling ? F_DANGLING : 0) | ((unsigned int)close << 3) | (taken ? F_TAKEN : 0)
         | ((unsigned int)state << 6) | ((unsigned int)(unsigned char)x << 11) | ((unsigned int)(unsigned char)y << 19);
}

static int at_most(int a, int b)
{
  return a < b ? a : b;
}

/* --- the text's lines ----------------------------------------------------------------- */

static const char *text;
static int n;

/* the end of the line from p (after its newline), -1 when it has none */
static int line_end(int p)
{
  const char *nl = p < n ? memchr(text + p, '\n', n - p) : 0;
  return nl ? (int)(nl - text) + 1 : -1;
}

/* the start of the line holding position p - 1 */
static int line_start(int p)
{
  const char *nl = p > 1 ? memrchr(text, '\n', p - 1) : 0;
  return nl ? (int)(nl - text) + 1 : 0;
}

static int blank(char c)
{
  return c == ' ' || c == '\t';
}

/* a comment line: blanks, then ';' (peep: the first character not a blank) */
static int comment_line(int p, int e)
{
  while ( p < e && blank(text[p]) )
    ++p;
  return p < e && text[p] == ';';
}

/* a label at column 0 (peep scans it to a blank or the newline): its length, 0 none */
static int label_length(int p, int e)
{
  int k = p;
  if ( p >= e || blank(text[p]) || text[p] == '\n' || text[p] == ';' )
    return 0;
  while ( k < e && !blank(text[k]) && text[k] != '\n' )
    ++k;
  return k - p;
}

/* the statement label a stage printed at p ("_8" or "_9", octal digits; what follows it
   may be glued on): its length, 0 none */
static int statement_prefix(int p)
{
  int k = p + 2;
  if ( p + 3 > n || text[p] != '_' || (text[p + 1] != '8' && text[p + 1] != '9') )
    return 0;
  while ( k < n && text[k] >= '0' && text[k] <= '7' && k - p < 16 )
    ++k;
  return k - p > 2 ? k - p : 0;
}

static int statement_label(int p, int length)
{
  int digit;
  return length <= 16 && inv_statement_label_number(text + p, length, &digit) >= 0;
}

/* the instruction of the line [p, e), after its label field and blanks, with its
   newline and the NUL the code's comparisons read */
static char instruction_copy[512];
static const char *instruction_of(int p, int e)
{
  int k = p + label_length(p, e), length;
  while ( k < e && blank(text[k]) )
    ++k;
  length = at_most(e - k, 510);
  memcpy(instruction_copy, text + k, length);
  instruction_copy[length] = 0;
  return instruction_copy;
}

/* the line itself, ended */
static char line_copy[512];
static const char *line_of(int p, int e)
{
  int length = at_most(e - p, 510);
  memcpy(line_copy, text + p, length);
  line_copy[length] = 0;
  return line_copy;
}

static int region_line(int p, int e)
{
  int k = p, length = (int)strlen(peep_region_directive);
  while ( k < e && blank(text[k]) )
    ++k;
  /* (peep compares from the character before the instruction) */
  return k > p && k - 1 + length <= e && !strncmp(text + k - 1, peep_region_directive, length);
}

static int region_to_code(int p, int e)
{
  int k = p, length = (int)strlen(peep_region_directive), name = (int)strlen(peep_code_section_name);
  while ( k < e && blank(text[k]) )
    ++k;
  return k - 1 + length + name < e && !strncmp(text + k - 1 + length, peep_code_section_name, name) && text[k - 1 + length + name] == '\n';
}

/* the window texts an opening of `kind` patches from its registers (W2's MOVE.W window:
   y, its 4 -> 7 move's) */
static void texts_for(int kind, int x, int y, char *texts)
{
  char instruction[32];
  memcpy(texts, peep_texts_live, 160);
  if ( kind == 4 )
    memcpy(instruction, "SUBQ.W\t#--1,D?\n", 16), instruction[13] = (char)x;
  else
    memcpy(instruction, kind == 10 ? "MOVE.L\tD?,A?\n" : kind == 1 ? "MOVE.W\tD?,D?\n" : "MOVE.L\tD?,D?\n", 14), instruction[8] = (char)x, instruction[11] = (char)y;
  inv_peepins_patch(kind, instruction, texts);
  if ( kind == 4 && y )
    texts[INV_TEXT_7 + 11] = texts[INV_TEXT_8 + 11] = (char)y;
}

static int kind_of_state(int state)
{
  return state == 1 || state == 2 || state == 3 || state == 6 ? 1 : state == 4 || state == 5 || state == 7 || state == 8 ? 4 : state == 10 || state == 11 ? 10 : 20;
}

/* --- the lattice ------------------------------------------------------------------------ */

static InvPeep *L;

static int target_counter = -1, node_counter = -1;   /* (the counter of the nodes edges reach: the node's own, but past a BEQ) */

static int node_at(int pos, unsigned int flags)
{
  int k, counter = flags == F_FINAL ? -1 : target_counter;
  for ( k = L->head[pos]; k >= 0; k = L->node[k].next )
    if ( L->node[k].flags == flags && L->node[k].counter == counter )
      return k;
  if ( L->nodes == L->capacity_nodes )
    L->capacity_nodes *= 2, L->node = realloc(L->node, sizeof(InvPeepNode) * L->capacity_nodes);
  k = L->nodes++;
  L->node[k].pos = pos, L->node[k].flags = flags, L->node[k].counter = counter, L->node[k].next = L->head[pos], L->node[k].first_edge = -1, L->node[k].edges = 0;
  L->node[k].count = 0;
  L->head[pos] = k;
  return k;
}

static InvPeepEdge *new_edge(int kind, int at)
{
  InvPeepEdge *e;
  if ( L->edges == L->capacity_edges )
    L->capacity_edges *= 2, L->edge = realloc(L->edge, sizeof(InvPeepEdge) * L->capacity_edges);
  e = &L->edge[L->edges++];
  memset(e, 0, sizeof(*e));
  e->kind = kind, e->at = at, e->to = -1;
  return e;
}

static InvPeepEdge *add_edge(int kind, int at, int end, unsigned int flags, double count)
{
  InvPeepEdge *e;
  if ( count <= 0 || end <= at )
    return 0;
  e = new_edge(kind, at);
  e->end = end, e->count = count, e->to = node_at(end, flags);
  return e;
}

static void add_end(InvPeepEdge *e, int pos, unsigned int flags)
{
  if ( L->end_count == L->capacity_ends )
    L->capacity_ends *= 2, L->end_node = realloc(L->end_node, sizeof(int) * L->capacity_ends), L->end_pos = realloc(L->end_pos, sizeof(int) * L->capacity_ends);
  if ( !e->ends )
    e->ends_at = L->end_count;
  L->end_pos[L->end_count] = pos, L->end_node[L->end_count] = node_at(pos, flags), ++L->end_count, ++e->ends;
}

/* whether peepins' default branch reaches the instruction line [p, e) in the window state
   a DEFAULT node keeps (the state's case does not take it) */
static int not_taken(unsigned int flags, int p, int e)
{
  char texts[160], line[512];
  int state = (int)STATE_OF(flags);
  texts_for(kind_of_state(state), X_OF(flags), Y_OF(flags), texts);
  memcpy(line, line_of(p, e), 512);
  return !inv_peepins_takes(state, line, instruction_of(p, e), texts);
}

/* a label closing a window by peeplab: not a statement label, or its stage label taken */
static int label_closes(unsigned int flags, int p, int length)
{
  return !statement_label(p, length) || (flags & F_TAKEN);
}

/* --- window episodes ---------------------------------------------------------------- */

static InvWindowParse episode_parse;
static double episode_accept[INV_WINDOW_TEXT + 1];
static double group_scale;   /* (log10: a group's count is its weighted parses times 10^this) */

#define NONE_LOG (-1e300)
#define LN10 2.302585092994045684

/* log10(10^a + 10^b) (log-sum-exp) */
static double log_add(double a, double b)
{
  double most = a > b ? a : b, least = a > b ? b : a;
  if ( least <= NONE_LOG )
    return most;
  return most + log1p(exp((least - most) * LN10)) / LN10;
}

/* the items of an episode's print, constrained as peep feeds windows */
static int episode_items(const InvPeepEdge *e, const char *texts, InvWindowParse *parse)
{
  int rewrite = e->kind != E_ABORTED, items, k, last = -1;
  items = rewrite ? inv_peep_prefix_items(e->field_dangling, texts, e->state, parse) : inv_peep_abort_items(e->a1, 0, texts, e->state, parse);
  for ( k = 0; k < items; ++k )
  {
    InvWindowItem *item = &parse->item[k];
    if ( item->kind == INV_WINDOW_STAGE )
      item->comment_lines = item->statement_labels = 1, last = k;
    else if ( item->kind == INV_WINDOW_LINE )
      item->least = item->max = e->y_length;
    else if ( item->kind == INV_WINDOW_FIELD && (e->variant & 4) )
      item->max = 0;   /* (the SUBQ line closing a window: indented, no field) */
    else if ( item->kind == INV_WINDOW_FIELD && (e->variant & 8) )
      item->least = item->max = e->y_length;   /* (its field the label that flushed or closed) */
  }
  if ( last >= 0 )
    parse->item[last].labelled = e->labelled;
  if ( e->kind == E_DBF_BNE || e->kind == E_DBF_BEQ || e->kind == E_TST_L )
  {
    /* the rewrite's text (TST.L: then stage 11 and the branch line) */
    inv_peep_abort_window_item(&parse->item[items], INV_WINDOW_TEXT);
    memcpy(parse->tab_text[2], e->kind == E_TST_L ? texts + INV_REWRITE_11 : text + e->dbf_at, e->kind == E_TST_L ? 16 : 8);
    parse->tab_text[2][e->kind == E_TST_L ? 16 : 8] = 0;
    parse->item[items++].text = parse->tab_text[2];
    if ( e->kind == E_TST_L )
    {
      inv_peep_abort_window_item(&parse->item[items], INV_WINDOW_STAGE);
      parse->item[items].comment_lines = parse->item[items].statement_labels = 1, ++items;
      inv_peep_abort_window_item(&parse->item[items], INV_WINDOW_LINE);
      parse->item[items].least = parse->item[items].max = e->a1, ++items;   /* (the branch line's length) */
    }
  }
  return parse->items = items;
}

/* the parses of an edge's print: a single edge from y_at to its end; a group from y_at
   to each end, weighted by the inputs after it (counts: the nodes' so far) */
static double episode_count(const InvPeepEdge *e, int reached)
{
  char texts[160];
  int limit = e->end, k;
  texts_for(kind_of_state(e->state), e->x, e->y, texts);
  episode_items(e, texts, &episode_parse);
  episode_parse.value = -1, episode_parse.accept = 0;
  if ( e->to < 0 )
  {
    /* a group's ends: weighted by the inputs after them over their greatest (reached: 0 or
       1, the member's local choice) */
    double most = NONE_LOG;
    for ( k = 0, limit = e->y_at; k < e->ends; ++k )
    {
      double c = L->node[L->end_node[e->ends_at + k]].count;
      limit = limit > L->end_pos[e->ends_at + k] ? limit : L->end_pos[e->ends_at + k];
      most = c > most ? c : most;
    }
    if ( limit - e->y_at > INV_WINDOW_TEXT || most <= NONE_LOG )
      return 0;
    for ( k = 0; k <= limit - e->y_at; ++k )
      episode_accept[k] = 0;
    for ( k = 0; k < e->ends; ++k )
    {
      double c = L->node[L->end_node[e->ends_at + k]].count;
      episode_accept[L->end_pos[e->ends_at + k] - e->y_at] = c <= NONE_LOG ? 0 : reached ? 1 : exp((c - most) * LN10);
    }
    episode_parse.accept = episode_accept;
    group_scale = most;
  }
  else if ( e->kind == E_DBF_BNE || e->kind == E_DBF_BEQ )
    limit = e->dbf_at + 8;
  if ( limit - e->y_at > INV_WINDOW_TEXT || limit < e->y_at )
    return 0;
  episode_parse.text = text + e->y_at, episode_parse.n = limit - e->y_at;
  return inv_peep_abort_window_parse(&episode_parse);
}

/* the ends a window print from y_end (after its opening line) can have: line starts while
   the lines can be a window's (comment lines, window texts, after a statement label at a
   line start), and after a statement label at a line start */
static int episode_ends(int from, const char *texts, int *ends)
{
  static const int places[] = {INV_TEXT_2, INV_TEXT_3, INV_TEXT_5, INV_TEXT_7, INV_TEXT_8, INV_TEXT_6, INV_TEXT_11, INV_REWRITE_11};
  int count = 0, p = from, e, q;
  while ( p <= n && p - from <= EPISODE_LIMIT && count < EPISODE_ENDS - 2 )
  {
    int label = p < n ? statement_prefix(p) : 0, at, windowish;
    ends[count++] = p;
    if ( label )
      ends[count++] = p + label;
    if ( p == n || (e = line_end(p)) < 0 )
      break;
    at = p + label;
    windowish = comment_line(at, e) || at == e || (label && at == e - 1);   /* (a stage label, its newline) */
    for ( q = 0; q < 8 && !windowish; ++q )
    {
      char tab_text[24];
      int length;
      inv_peep_tab_text(texts, places[q], tab_text);
      length = (int)strlen(tab_text);
      windowish = e - at >= length && (!memcmp(text + at, tab_text, length)
                                       || (places[q] == INV_TEXT_7 && !memcmp(text + at, tab_text, 12) && !memcmp(text + at + 13, tab_text + 13, length - 13)));
    }
    if ( !windowish )
      break;
    p = e;
  }
  return count;
}

/* W2's MOVE.W window register y: where the text from p holds its "\tMOVE.W\tDx,Dy\n" */
static int move_registers(int from, int to, int x, int *ys)
{
  char texts[160], tab_text[24];
  int q, count = 0, length;
  texts_for(4, x, '?', texts);
  inv_peep_tab_text(texts, INV_TEXT_7, tab_text);
  length = (int)strlen(tab_text);
  for ( q = from; q + length <= to && count < 16; ++q )
    if ( !memcmp(text + q, tab_text, 12) && !memcmp(text + q + 13, tab_text + 13, length - 13) )
    {
      int w, seen = 0;
      for ( w = 0; w < count; ++w )
        seen |= ys[w] == text[q + 12];
      if ( !seen )
        ys[count++] = text[q + 12];
    }
  return count;
}

static void episode_edge_fields(InvPeepEdge *e, int state, int merged, int y_at, int y_length, int x, int y, int labelled, int a1)
{
  e->state = state, e->variant = merged, e->y_at = y_at, e->y_length = y_length, e->x = x, e->y = y, e->labelled = labelled, e->a1 = a1;
}

/* the rewrites of the window opened by [y_at, y_end) in `state` */
static void rewrite_edges(int p, int state, int merged, int y_at, int y_end, int x, int y, const char *texts)
{
  int labelled, t, limit = at_most(n, y_end + 2000);
  char rewrite_text[24];
  int length, tst = state == 11;
  memcpy(rewrite_text, texts + (tst ? INV_REWRITE_11 : INV_REWRITE), 16), rewrite_text[16] = 0;
  length = (int)strlen(rewrite_text);
  for ( t = y_end; t + length <= limit; ++t )
  {
    if ( memcmp(text + t, rewrite_text, length) )
      continue;
    for ( labelled = 0; labelled < 2; ++labelled )
    {
      InvPeepEdge probe, *e;
      int after = t + length, tail = line_end(after);
      memset(&probe, 0, sizeof(probe));
      episode_edge_fields(&probe, state, merged, y_at, y_end - y_at, x, y, labelled, 0);
      if ( tst )
      {
        /* stage 11, then the branch line peepins printed */
        int ends[EPISODE_ENDS], count = episode_ends(after, texts, ends), r;
        for ( r = 0; r < count; ++r )
        {
          int b = ends[r], be = b < n ? line_end(b) : -1;
          if ( be < 0 || be - b > 255 )
            continue;   /* (the branch line may follow stage 11's open label on its line) */
          if ( !inv_peepins_takes(11, line_of(b, be), line_of(b, be), texts) )
            continue;
          probe.kind = E_TST_L, probe.end = be, probe.dbf_at = t, probe.to = 0, probe.a1 = be - b;
          if ( (e = add_edge(E_TST_L, p, be, flags_of(1, 0, labelled, CLOSE_NONE, 0, 0, 0, 0), episode_count(&probe, 0))) )
            *e = (InvPeepEdge){E_TST_L, e->to, e->count, p, be, state, merged, y_at, y_end - y_at, x, y, labelled, be - b, t, 0, 0, 0};
        }
        continue;
      }
      if ( tail < 0 )
        continue;
      probe.kind = E_DBF_BNE, probe.end = tail, probe.dbf_at = t, probe.to = 0;
      {
        double c = episode_count(&probe, 0);
        unsigned int number;
        int first = tail - after;
        char label_line[64];
        if ( (e = add_edge(E_DBF_BNE, p, tail, flags_of(1, 0, labelled, CLOSE_NONE, 0, 0, 0, 0), c)) )
          *e = (InvPeepEdge){E_DBF_BNE, e->to, e->count, p, tail, state, merged, y_at, y_end - y_at, x, y, labelled, 0, t, 0, 0, 0};
        /* BEQ: the internal label line, "\tBRA\t", the target, the label line again */
        if ( first < 62 )
        {
          memcpy(label_line, text + after, first), label_line[first] = 0;
          if ( inv_put_internal_label_line(label_line, &number) == 0 && tail + 5 <= n && !memcmp(text + tail, "\tBRA\t", 5) )
          {
            int t2 = line_end(tail), t3 = t2 >= 0 ? t2 + first : -1;
            /* (the rewrite takes internal_label_counter: the node's, or the first one fixes it) */
            if ( t3 >= 0 && t3 <= n && !memcmp(text + t2, label_line, first) && (node_counter < 0 || node_counter == (int)number) )
            {
              target_counter = (int)number + 1;
              if ( (e = add_edge(E_DBF_BEQ, p, t3, flags_of(1, 0, labelled, CLOSE_NONE, 0, 0, 0, 0), c)) )
                *e = (InvPeepEdge){E_DBF_BEQ, e->to, e->count, p, t3, state, merged, y_at, y_end - y_at, x, y, labelled, 0, t, 0, 0, 0};
              target_counter = node_counter;
            }
          }
        }
      }
    }
  }
}

/* episodes from node position p: the window opened by the line at y_at */
static void episodes(int p, unsigned int flags, int y_at)
{
  int close = (int)CLOSE_OF(flags), e = line_end(y_at), label, merged, k, x, y, kind;
  const char *instruction;
  if ( e < 0 )
    return;
  label = label_length(y_at, e);
  instruction = instruction_of(y_at, e);
  kind = inv_peepins_opens(instruction);
  if ( !kind || region_line(y_at, e) || (label && y_at + label + 1 == e) )
    return;
  if ( (close == CLOSE_FLUSHER && !label) || (close == CLOSE_DEFAULT && ((label && !(flags & F_STORED)) || !not_taken(flags, y_at, e)))
       || (close == CLOSE_LABEL && (!label || !label_closes(flags, y_at, label))) )
    return;
  x = kind == 4 ? instruction[13] : instruction[8];
  y = kind == 4 ? 0 : instruction[11];
  for ( merged = 0; merged < 1 + (label != 0 && close != CLOSE_DEFAULT); ++merged )
  {
    static const int states_1[] = {1, 2, 3, 6}, states_4[] = {4, 5, 7, 8}, states_10[] = {10, 11}, states_20[] = {20};
    const int *states = kind == 1 ? states_1 : kind == 4 ? states_4 : kind == 10 ? states_10 : states_20;
    int count = kind == 1 || kind == 4 ? 4 : kind == 10 ? 2 : 1, ys[16], y_count = kind == 4 ? move_registers(e, at_most(n, e + 2000), x, ys) : 0;
    for ( k = 0; k < count; ++k )
    {
      int s = states[k], yy, moves = kind == 4 && (s == 7 || s == 8);
      for ( yy = moves ? 0 : -1; yy < (moves ? y_count : 0); ++yy )
      {
        char texts[160];
        int ends[EPISODE_ENDS], ending, a1, labelled, yv = moves ? ys[yy] : y, q;
        texts_for(kind, x, yv, texts);
        ending = episode_ends(e, texts, ends);
        /* printed by peep_abort_window: a group of ends per closer kind */
        for ( a1 = 0; a1 < 2; ++a1 )
          for ( labelled = 0; labelled < 2; ++labelled )
          {
            InvPeepEdge *g = new_edge(E_ABORTED, p);
            episode_edge_fields(g, s, merged, y_at, e - y_at, x, yv, labelled, a1);
            for ( q = 0; q < ending; ++q )
            {
              int at = ends[q], qe = at < n ? line_end(at) : -1, ql = qe > 0 ? label_length(at, qe) : 0;
              add_end(g, at, a1 ? flags_of(1, 0, 0, CLOSE_LABEL, labelled, 0, 0, 0) : flags_of(1, 0, labelled, CLOSE_DEFAULT, 0, s, x, yv));
              /* the closing line's own statement label stored in the last stage, printed open
                 just before it (peeplab, then peepins' default branch) */
              if ( !a1 && labelled && ql && statement_label(at, ql) && at >= ql && !memcmp(text + at - ql, text + at, ql) && blank(text[at + ql]) )
                add_end(g, at, flags_of(1, 0, 1, CLOSE_DEFAULT, 0, s, x, yv) | F_STORED);
              /* (or the line opens W2 rewritten to DBF: its label the field, after the
                 dangling label's newline) */
              else if ( !a1 && labelled && at + 1 < n && text[at] == '\n' && (ql = statement_prefix(at + 1)) && at >= ql && !memcmp(text + at - ql, text + at + 1, ql) )
                add_end(g, at, flags_of(1, 0, 1, CLOSE_DEFAULT, 0, s, x, yv) | F_STORED);
            }
          }
        if ( s == 20 )
          for ( labelled = 0; labelled < 2; ++labelled )
          {
            InvPeepEdge *g = new_edge(E_COPY_BACK, p);
            episode_edge_fields(g, s, merged, y_at, e - y_at, x, y, labelled, 0);
            for ( q = 0; q < ending; ++q )
              add_end(g, ends[q], flags_of(1, 0, labelled, CLOSE_NONE, 0, 0, 0, 0));
          }
        if ( s == 3 || s == 6 || s == 11 )
          rewrite_edges(p, s, merged, y_at, e, x, yv, texts);
      }
    }
  }
}

/* the W2 DBF rewrites (states 5, 8) print the SUBQ line's label field only */
static void field_episodes_of(int p, unsigned int flags, int from, int field);

static void field_episodes(int p, unsigned int flags, int from)
{
  int close = (int)CLOSE_OF(flags), field, token, fe;
  if ( flags & F_STORED )
  {
    /* the SUBQ line's own label stored in the closed window: the field, after the newline
       (stage 4 prints no octal digit first) */
    if ( from < n && text[from] == '\n' && (field = statement_prefix(from + 1)) )
      field_episodes_of(p, flags, from, field);
    return;
  }
  if ( close != CLOSE_LABEL && close != CLOSE_FLUSHER )
  {
    field_episodes_of(p, flags, from, 0);
    return;
  }
  /* the SUBQ line's label flushed the pending label, or closed the window: the field is
     that label, its length where stage 4's print begins (a comment may follow at once) */
  fe = line_end(from);
  token = fe > 0 ? label_length(from, fe) : 0;
  for ( field = 1; field <= token; ++field )
    if ( close != CLOSE_LABEL || label_closes(flags, from, field) )
      field_episodes_of(p, flags, from, field);
}

static void field_episodes_of(int p, unsigned int flags, int from, int field)
{
  int close = (int)CLOSE_OF(flags), dangling = (flags & F_DANGLING) != 0, t, limit = at_most(n, from + 2000);
  for ( t = from; t + 8 <= limit; ++t )
  {
    int x, s, labelled, ys[16], y_count, yy;
    char instruction[32];
    if ( memcmp(text + t, "\tDBF\tD", 6) || text[t + 7] != ',' )
      continue;
    x = text[t + 6];
    memcpy(instruction, "SUBQ.W\t#--1,D?\n", 16), instruction[13] = (char)x;
    if ( close == CLOSE_DEFAULT )
    {
      char check[160];
      texts_for(kind_of_state((int)STATE_OF(flags)), X_OF(flags), Y_OF(flags), check);
      if ( inv_peepins_takes((int)STATE_OF(flags), "", instruction, check) )
        continue;
    }
    y_count = move_registers(from, t, x, ys);
    for ( s = 5; s <= 8; s += 3 )
      for ( yy = s == 8 ? 0 : -1; yy < (s == 8 ? y_count : 0); ++yy )
        for ( labelled = 0; labelled < 2; ++labelled )
        {
          InvPeepEdge probe, *e;
          int after = t + 8, tail = line_end(after);
          char texts[160];
          if ( tail < 0 )
            continue;
          texts_for(4, x, yy >= 0 ? ys[yy] : 0, texts);
          memset(&probe, 0, sizeof(probe));
          episode_edge_fields(&probe, s, (flags & F_STORED) ? 8 | 16 : close == CLOSE_DEFAULT ? 4 : field ? 8 : 0, from, field, x, yy >= 0 ? ys[yy] : 0, labelled, 0);
          probe.kind = E_DBF_BNE, probe.end = tail, probe.dbf_at = t, probe.to = 0, probe.field_dangling = close == CLOSE_DEFAULT && dangling;
          {
            double c = episode_count(&probe, 0);
            unsigned int number;
            int first = tail - after;
            char label_line[64];
            if ( (e = add_edge(E_DBF_BNE, p, tail, flags_of(1, 0, labelled, CLOSE_NONE, 0, 0, 0, 0), c)) )
            {
              int to = e->to;
              *e = probe, e->at = p, e->to = to, e->count = c, e->kind = E_DBF_BNE;
            }
            if ( first < 62 )
            {
              memcpy(label_line, text + after, first), label_line[first] = 0;
              if ( inv_put_internal_label_line(label_line, &number) == 0 && tail + 5 <= n && !memcmp(text + tail, "\tBRA\t", 5) )
              {
                int t2 = line_end(tail), t3 = t2 >= 0 ? t2 + first : -1;
                if ( t3 >= 0 && t3 <= n && !memcmp(text + t2, label_line, first) && (node_counter < 0 || node_counter == (int)number) )
                {
                  int to;
                  target_counter = (int)number + 1;
                  if ( (e = add_edge(E_DBF_BEQ, p, t3, flags_of(1, 0, labelled, CLOSE_NONE, 0, 0, 0, 0), c)) )
                    to = e->to, *e = probe, e->at = p, e->end = t3, e->to = to, e->count = c, e->kind = E_DBF_BEQ;
                  target_counter = node_counter;
                }
              }
            }
          }
        }
  }
}

/* --- the edges of a node -------------------------------------------------------------- */

static InvPeepEdge *line_edge(int kind, int at, int line_at, int end, unsigned int flags)
{
  InvPeepEdge *e = add_edge(kind, at, end, flags, 1);
  if ( e )
    e->y_at = line_at;
  return e;
}

static void edges_of(int k)
{
  int p = L->node[k].pos, close, q, qe, ql, pe, pl;
  unsigned int f = L->node[k].flags;
  int code = (f & F_CODE) != 0, raw = (f & F_RAW) != 0, dangling = (f & F_DANGLING) != 0;
  L->node[k].first_edge = L->edges;
  target_counter = L->node[k].counter;
  node_counter = L->node[k].counter;
  close = (int)CLOSE_OF(f);
  /* the end: a raw newline, peep_finish's dangling newline (state 0) */
  if ( close != CLOSE_LABEL )
  {
    int need = raw ? 1 : close != CLOSE_DEFAULT && dangling ? 1 : 0, r, ok = n - p == need;
    for ( r = p; ok && r < n; ++r )
      ok = text[r] == '\n';
    if ( ok )
    {
      InvPeepEdge *e = new_edge(E_END, p);
      e->end = n, e->count = 1, e->to = node_at(n + 1, F_FINAL);
    }
  }
  if ( raw || p >= n || (pe = line_end(p)) < 0 )
    goto done;
  pl = label_length(p, pe);
  /* printing no dangling newline: a comment (state 0: peepcmts returns 0), a line outside
     the code section (flushing), a statement label's line pending and flushed */
  if ( close == CLOSE_NONE && comment_line(p, pe) )
    line_edge(E_COMMENT, p, p, pe, f);
  if ( !code && (close == CLOSE_NONE || close == CLOSE_FLUSHER) && !comment_line(p, pe) && !region_line(p, pe) && pe > p + 1 )
    line_edge(E_OUTSIDE, p, p, pe, flags_of(0, 0, dangling, CLOSE_NONE, 0, 0, 0, 0));
  if ( code && close != CLOSE_DEFAULT && pl && p + pl + 1 == pe && (close == CLOSE_LABEL ? label_closes(f, p, pl) : !dangling || statement_label(p, pl)) )
    line_edge(E_FLUSH, p, p, pe, flags_of(1, 0, close != CLOSE_LABEL && statement_label(p, pl) ? dangling : 0, CLOSE_FLUSHER, 0, 0, 0, 0));
  if ( f & F_STORED )
  {
    field_episodes(p, f, p);
    /* the closing line: its label stored, its instruction by peepins' default branch */
    if ( pl && blank(text[p + pl]) && not_taken(f, p, pe) && !region_line(p, pe) )
    {
      if ( !inv_peepins_opens(instruction_of(p, pe)) )
        line_edge(E_PLAIN, p, p, pe, flags_of(1, 0, 0, CLOSE_NONE, 0, 0, 0, 0));
      else
        episodes(p, f, p);
    }
    goto done;
  }
  /* the others in state 0 print the dangling label's newline first (peep_abort_window in
     state 0, or the label's peeplab); after a window printed by the line's own call none */
  q = p;
  if ( (close == CLOSE_NONE || close == CLOSE_FLUSHER) && dangling )
  {
    if ( text[p] != '\n' )
      goto done;
    q = p + 1;
  }
  if ( (qe = line_end(q)) < 0 )
    goto done;
  ql = label_length(q, qe);
  /* a raw line and its '=' (peeplab(NULL) prints the window; flushing) */
  if ( close != CLOSE_LABEL && !(close == CLOSE_DEFAULT && ql) )
  {
    line_edge(E_RAW_LINE, p, q, qe, flags_of(code, 0, 0, CLOSE_NONE, 0, 0, 0, 0));
    if ( qe == n )
      line_edge(E_RAW_END, p, q, qe - 1, flags_of(code, 1, 0, CLOSE_NONE, 0, 0, 0, 0));
  }
  /* a region directive (flushing; peeplab("") prints the window: peep_abort_window(1)) */
  if ( close != CLOSE_DEFAULT && !ql && region_line(q, qe) )
    line_edge(E_REGION, p, q, qe, flags_of(region_to_code(q, qe), 0, 0, CLOSE_NONE, 0, 0, 0, 0));
  /* W2's DBF rewrites print the SUBQ line's label field only: whatever the line at q */
  if ( code )
    field_episodes(p, f, q);
  /* (an empty line prints nothing: peep skips it) */
  if ( !code || qe == q + 1 || comment_line(q, qe) || region_line(q, qe) || text[q] == '.' || text[q] == '!' || text[q] == '=' )
    goto done;
  /* another label's line flushed: its peep_abort_window(1) printed the newline */
  if ( q > p && ql && q + ql + 1 == qe && !statement_label(q, ql) )
    line_edge(E_FLUSH, p, q, qe, flags_of(1, 0, 0, CLOSE_FLUSHER, 0, 0, 0, 0));
  if ( ql && q + ql + 1 == qe )
    goto done;
  if ( !inv_peepins_opens(instruction_of(q, qe)) )
  {
    /* printed as is by peepins' default branch; the same line as a pending label merged
       into an instruction line */
    int ok = close == CLOSE_FLUSHER ? ql != 0 : close == CLOSE_DEFAULT ? !ql && not_taken(f, q, qe) : close == CLOSE_LABEL ? ql && label_closes(f, q, ql) : 1;
    if ( ok )
    {
      line_edge(E_PLAIN, p, q, qe, flags_of(1, 0, 0, CLOSE_NONE, 0, 0, 0, 0));
      /* (a comment line does not merge a pending label: peep prints it at once) */
      if ( ql && close != CLOSE_DEFAULT && blank(text[q + ql]) && !comment_line(q + ql, qe) )
        line_edge(E_MERGE, p, q, qe, flags_of(1, 0, 0, CLOSE_NONE, 0, 0, 0, 0));
    }
  }
  episodes(p, f, q);
done:
  L->node[k].edges = L->edges - L->node[k].first_edge;
}

/* log10 of the inputs through an edge (a group: its weighted parses, scaled back) */
static double edge_total(InvPeepEdge *e)
{
  double c;
  if ( e->to >= 0 )
    return e->count > 0 && L->node[e->to].count > NONE_LOG ? log10(e->count) + L->node[e->to].count : NONE_LOG;
  if ( !e->ends || (c = episode_count(e, 0)) <= 0 )
    return NONE_LOG;
  e->count = episode_count(e, 1);   /* (the member's local alternatives: the parses to ends reached) */
  return log10(c) + group_scale;
}

double inv_peep(const char *final_text, InvPeep *lattice)
{
  int pos, k, j;
  peep_trace = getenv("INV_PEEP_TRACE") != 0;
  text = final_text, n = (int)strlen(final_text), L = lattice;
  L->text = final_text, L->n = n;
  L->capacity_nodes = 1024, L->capacity_edges = 4096, L->capacity_ends = 4096, L->nodes = L->edges = L->end_count = 0;
  L->node = malloc(sizeof(InvPeepNode) * L->capacity_nodes), L->edge = malloc(sizeof(InvPeepEdge) * L->capacity_edges);
  L->end_node = malloc(sizeof(int) * L->capacity_ends), L->end_pos = malloc(sizeof(int) * L->capacity_ends);
  L->head = malloc(sizeof(int) * (n + 2));
  for ( pos = 0; pos <= n + 1; ++pos )
    L->head[pos] = -1;
  target_counter = -1;
  node_at(0, START_FLAGS);
  /* the nodes, position by position (every edge prints something) */
  for ( pos = 0; pos <= n; ++pos )
    for ( k = L->head[pos]; k >= 0; k = L->node[k].next )
    {
      if ( peep_trace )
        lib_printf_trace("node %d at %d flags %x, %d nodes %d edges\n", k, pos, L->node[k].flags, L->nodes, L->edges), flush_trace();
      edges_of(k);
    }
  /* log10 of the inputs from each node, from the right */
  for ( pos = n + 1; pos >= 0; --pos )
    for ( k = L->head[pos]; k >= 0; k = L->node[k].next )
    {
      InvPeepNode *node = &L->node[k];
      double total = node->flags == F_FINAL ? 0 : NONE_LOG;
      for ( j = 0; j < node->edges; ++j )
        total = log_add(total, edge_total(&L->edge[node->first_edge + j]));
      node->count = total;
    }
  for ( k = L->head[0]; k >= 0; k = L->node[k].next )
    if ( L->node[k].flags == START_FLAGS )
      return L->node[k].count;
  return NONE_LOG;
}

void inv_peep_free(InvPeep *lattice)
{
  free(lattice->node), free(lattice->edge), free(lattice->head), free(lattice->end_node), free(lattice->end_pos);
  lattice->node = 0, lattice->edge = 0, lattice->head = 0, lattice->end_node = lattice->end_pos = 0;
}

/* --- members --------------------------------------------------------------------------- */

static char *out;
static int out_used, out_max;

static void put(const char *from, int length)
{
  if ( length <= 0 || out_used + length >= out_max )
    return;
  memcpy(out + out_used, from, length), out_used += length;
  out[out_used] = 0;
}

static void put_text(const char *s)
{
  put(s, (int)strlen(s));
}

/* a stage's lines: its comment lines, then its label line */
static void put_stage(const InvPeepStage *stage)
{
  put_text(stage->comments);
  if ( stage->label[0] )
    put_text(stage->label), put("\n", 1);
}

/* a transition's line: a tab and the window text awaited */
static void put_transition(const char *texts, int place)
{
  char tab_text[24];
  inv_peep_tab_text(texts, place, tab_text);
  put_text(tab_text);
}

/* an episode's lines from its parse's member; the node its end reached, the rank left */
static int put_episode(const InvPeepEdge *e, double rank)
{
  static InvWindowMember member;
  static InvPeepWindow window;
  static const int path_1[] = {INV_TEXT_2, INV_TEXT_3}, path_6[] = {INV_TEXT_2, INV_TEXT_6}, path_5[] = {INV_TEXT_5, 0}, path_8[] = {INV_TEXT_7, INV_TEXT_8},
                   path_11[] = {INV_TEXT_11, 0};
  char texts[160];
  int s = e->state, k, stages = inv_peep_window_stages(s), to = e->to;
  const int *path = s == 1 || s == 2 || s == 3 ? path_1 : s == 6 ? path_6 : s == 4 || s == 5 ? path_5 : s == 7 || s == 8 ? path_8 : s == 10 || s == 11 ? path_11 : 0;
  texts_for(kind_of_state(s), e->x, e->y, texts);
  episode_count(e, 1);
  inv_peep_abort_window_member(&episode_parse, rank, &member);
  inv_peep_window_of(&episode_parse, &member, s, &window);
  if ( e->to < 0 )
  {
    /* the end reached: its node */
    int end = member.at[episode_parse.items] + e->y_at;
    for ( k = 0; k < e->ends; ++k )
      if ( L->end_pos[e->ends_at + k] == end )
        to = L->end_node[e->ends_at + k];
  }
  /* the opening line (a pending label merged in front of it: the label line first; W2's
     DBF: the SUBQ line from its field) */
  if ( (s == 5 || s == 8) && e->kind != E_ABORTED )
  {
    char instruction[32];
    memcpy(instruction, "SUBQ.W\t#--1,D?\n", 16), instruction[13] = (char)e->x;
    /* (a field: the label on its own line, merged as a pending label; a label the closed
       window stored stays on the line) */
    if ( window.line[0] )
      put_text(window.line), put((e->variant & 16) ? "\t" : "\n\t", (e->variant & 16) ? 1 : 2);
    else
      put("\t", 1);
    put_text(instruction);
  }
  else if ( e->variant & 1 )
  {
    int label = label_length(e->y_at, e->y_at + e->y_length);
    put(text + e->y_at, label), put("\n", 1), put(text + e->y_at + label, e->y_length - label);
  }
  else
    put(text + e->y_at, e->y_length);
  /* the stages and the transitions between them (an end reached STORED: the last stage's
     label is the closing line's own) */
  for ( k = 0; k < stages; ++k )
  {
    if ( k && path )
      put_transition(texts, path[k - 1]);
    if ( k == stages - 1 && to >= 0 && (L->node[to].flags & F_STORED) && L->node[to].flags != F_FINAL )
      put_text(window.stage[k].comments);
    else
      put_stage(&window.stage[k]);
  }
  /* the rewrites' own lines */
  if ( e->kind == E_COPY_BACK )
    put_transition(texts, INV_TEXT_20_END);
  else if ( e->kind == E_TST_L )
    put(text + e->end - e->a1, e->a1);
  else if ( e->kind == E_DBF_BNE || e->kind == E_DBF_BEQ )
  {
    int after = e->dbf_at + 8, tail = line_end(after);
    /* (the compare the prefix drops is the last transition, written above) */
    if ( e->kind == E_DBF_BNE )
      put("\tBNE\t", 5), put(text + after, tail - after);
    else
    {
      int t2 = line_end(tail);
      put("\tBEQ\t", 5), put(text + tail + 5, t2 - tail - 5);
    }
  }
  return to;
}

/* an edge's lines; the node it reaches */
static int put_edge(const InvPeepEdge *e, double rank)
{
  switch ( e->kind )
  {
    case E_COMMENT:
    case E_OUTSIDE:
    case E_PLAIN:
    case E_REGION:
    case E_FLUSH:
      put(text + e->y_at, e->end - e->y_at);
      return e->to;
    case E_MERGE:
    {
      int label = label_length(e->y_at, e->end);
      put(text + e->y_at, label), put("\n", 1), put(text + e->y_at + label, e->end - e->y_at - label);
      return e->to;
    }
    case E_RAW_LINE:
    case E_RAW_END:
    {
      int end = e->kind == E_RAW_LINE ? e->end - 1 : e->end;
      put("!", 1), put(text + e->y_at, end - e->y_at), put("\n", 1);
      if ( e->kind == E_RAW_LINE )
        put("=\n", 2);
      return e->to;
    }
    case E_END:
      return e->to;
    default:
      return put_episode(e, rank);
  }
}

int inv_peep_member(const InvPeep *lattice, unsigned int (*choose)(unsigned int count, void *context), void *context, char *input, int max)
{
  static int reached[4096];
  int k = -1, j;
  text = lattice->text, n = lattice->n, L = (InvPeep *)lattice;
  out = input, out_used = 0, out_max = max, input[0] = 0;
  for ( j = lattice->head[0]; j >= 0; j = lattice->node[j].next )
    if ( lattice->node[j].flags == START_FLAGS )
      k = j;
  if ( k < 0 || lattice->node[k].count <= NONE_LOG )
    return -1;
  L->member_counter = -1;
  while ( lattice->node[k].flags != F_FINAL )
  {
    const InvPeepNode *node = &lattice->node[k];
    int count = 0, chosen;
    InvPeepEdge *e;
    /* the edges that reach the end; one chosen, then within it */
    for ( j = 0; j < node->edges && count < 4096; ++j )
    {
      e = &lattice->edge[node->first_edge + j];
      if ( e->to >= 0 ? e->count > 0 && lattice->node[e->to].count > NONE_LOG : e->count > 0 )
        reached[count++] = node->first_edge + j;
    }
    if ( !count )
      return -1;
    e = &lattice->edge[reached[choose((unsigned int)count, context)]];
    if ( peep_trace )
      lib_printf_trace("member at node %d (pos %d): edge kind %d at %d end %d to %d count %g\n", k, node->pos, e->kind, e->at, e->end, e->to, e->count), flush_trace();
    if ( e->kind >= E_ABORTED )
    {
      double within = (double)choose(e->count < 4e9 ? (unsigned int)e->count : 4000000000u, context);
      chosen = put_episode(e, within);
      if ( e->to >= 0 )
        chosen = e->to;
    }
    else
      chosen = put_edge(e, 0);
    if ( chosen < 0 )
      return -1;
    /* (the first counter fixed along the path: the one before peep is its first BEQ's) */
    if ( L->member_counter < 0 && lattice->node[k].counter < 0 && lattice->node[chosen].counter >= 0 )
      L->member_counter = lattice->node[chosen].counter - 1;
    k = chosen;
  }
  return out_used;
}

/* one edge's lines with its local choice `choice` (of e->count for a window), the node it
   reaches: for walks a caller steers (e.g. along a known input) */
int inv_peep_edge(const InvPeep *lattice, int edge, unsigned int choice, char *lines, int max, int *to)
{
  InvPeepEdge *e = &lattice->edge[edge];
  text = lattice->text, n = lattice->n, L = (InvPeep *)lattice;
  out = lines, out_used = 0, out_max = max, lines[0] = 0;
  if ( e->kind >= E_ABORTED )
  {
    int reached = put_episode(e, (double)choice);
    *to = e->to >= 0 ? e->to : reached;
  }
  else
    *to = put_edge(e, 0);
  return out_used;
}
