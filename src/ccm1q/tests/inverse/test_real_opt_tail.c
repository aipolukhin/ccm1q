/* inv_opt_tail_generate on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The compiler is linked with split_tail 0047d9bd, redirect_tail 0047dae9, genblk 004479d4, debug_line_wanted
   0047b536 and emit_pending_label 004478f9 wrapped.  opt_tail 0047d3a0's own decisions are the truth (its passes
   over the function before its code, genblk, the merges since the function before): each split_tail call a merge (its new branch point: the block the first predecessor falls into), each redirect_tail call
   one more predecessor jumping there.  genblk's code of the function goes into a scratch file, a marker line before
   each statement label emit_pending_label prints with its line symbol's source line (the short at +18; the symbol is
   the one debug_line_wanted was asked about whose +12 genblk set to that label); the statements are SDS debug records's blocks: they start at a new source line's label (the debug records keep
   a line's first), at an internal label (a branch target) and
   after a branch (decomp_e2e's items), the string sections' data and the comments left out.  inv_opt_tail_generate
   then gives the tails: each one a labelled statement with its predecessors, one falling into it and the others
   jumping.  Checked per function: a tail found is one of opt_tail's merges (a merge with as many redirected
   predecessors as the tail has jumping ones, each merge taken once), or, when the function has no merge left, a join
   opt_tail did not make (a conditional expression's arms each pushing an argument: the same code as an if / else of
   the calls merged, e.g. synthetic-tail.i's conditional_argument and if_else_put); any other tail is wrong (exit 1).
   A merge the inverse leaves (a tail without an argument's push before it: an assignment's) is counted, not an error
   (the original compiler trace opt_tail).  The input's `@expect blocks <n>`: n tails found spanning more than one
   statement (the block split_tail made, SDS debug records's line marks inside it: tail_end); `@expect tails <n>`: n tails found,
   inv_opt_tail_generate_jumps's where inv_opt_tail_generate finds none (merges without a push); `@expect nested <n>`: n
   tails found after the first round, the core's rounds (its tail_unmerge: inv_opt_tail_generate_rows over the
   statements' rows, the flow again, at most 8 rounds): a nested merge's outer tail, its jump into an inner tail the
   round before took back (opt_tail_nested_tails); `@expect conds <n>`: n conditional branches into a tail after the
   rounds, each a copy of the tail (inv_opt_tail_generate_conds: fold_branches' fold after opt_tail's merge);
   `@expect dangling <n>`: n jumps after the rounds into a statement left without code (an emptied tail's); `@expect
   empty <n>`: n copies of a tail into a statement without lines; `@expect threaded <n>`: n jumps after the rounds moved
   past emptied tails (inv_opt_tail_thread_flow, the core's last pass); `@expect joins <n>`: n joins of statement's
   constructs (inv_statement_joins) over the flow the core's structure stages read after that; `@expect threads <n>`:
   n emptied tails given the place a jump to them goes (inv_opt_tail_generate_rows' thread, the core's CTHREAD rows);
   `@expect goto_tails <n>`: n tails the goto tail reading took (inv_opt_tail_reading 5, tail_goto_reading: not the
   constructs' check's);
   `@expect copy_splits <n>`: n ".S" rows after the rounds (a copy's next statement, opt_tail_copy_statements), each
   an emission's end of inv_split_calls_emissions over its statement's lines (the variables' registers the notes
   name declared; split_calls_junction_root), none not.
   Usage: test_real_opt_tail OPTIONS INPUT [d] (d: print each function's statements). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl split_tail_real(int block, int merge_action) __asm__("FUN_0047d9bd_real");
extern int __cdecl redirect_tail_real(int block, int merge_action, int branch_block) __asm__("FUN_0047dae9_real");
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl debug_line_wanted_real(int line_symbol) __asm__("FUN_0047b536_real");
extern int __cdecl emit_pending_label_real(int current_label, int pending, int statement_label) __asm__("FUN_004478f9_real");
extern int __cdecl is_statement_label_test(unsigned char *text, int length) __asm__("FUN_00467187");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

#define TAIL_MERGES 64
static int dump, capturing;
static int merge_block[TAIL_MERGES], merge_redirects[TAIL_MERGES], merges;
static int functions, merged_functions, merges_total, tails_total, tails_matched, merges_left, wrong, joins, printed, blocks, wanted_blocks = -1;
static int wanted_copy_splits = -1, copy_splits, copy_unsplit;   /* (`@expect copy_splits <n>`) */
static int wanted_goto_tails = -1, goto_tails;   /* (`@expect goto_tails <n>`) */
static int wanted_tails = -1, wanted_nested = -1, nested, wanted_conds = -1, conds, wanted_dangling = -1, dangling, wanted_empty = -1, empty, wanted_threaded = -1, threaded, wanted_constructs = -1, constructs, wanted_threads = -1, threads;
static char round_thread[4096][64];

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* split_tail: a merge's new branch point.  O(1) besides the call */
int __cdecl split_tail_wrapper(int block, int merge_action) __asm__("FUN_0047d9bd");
int __cdecl split_tail_wrapper(int block, int merge_action)
{
  int branch = split_tail_real(block, merge_action);
  if ( merges < TAIL_MERGES )
    merge_block[merges] = branch, merge_redirects[merges++] = 0;
  return branch;
}
/* redirect_tail: one more predecessor jumping to a branch point.  O(merges) */
int __cdecl redirect_tail_wrapper(int block, int merge_action, int branch_block) __asm__("FUN_0047dae9");
int __cdecl redirect_tail_wrapper(int block, int merge_action, int branch_block)
{
  int k;
  for ( k = 0; k < merges; ++k )
    if ( merge_block[k] == branch_block )
      ++merge_redirects[k];
  return redirect_tail_real(block, merge_action, branch_block);
}
/* debug_line_wanted: the line symbols asked about, the last 64 kept (genblk gives a line action's symbol its label at
   +12 and prints that label later).  O(1) besides the call */
static int asked[64], asked_count;
int __cdecl debug_line_wanted_wrapper(int line_symbol) __asm__("FUN_0047b536");
int __cdecl debug_line_wanted_wrapper(int line_symbol)
{
  if ( line_symbol )
    asked[asked_count++ & 63] = line_symbol;
  return debug_line_wanted_real(line_symbol);
}
/* a statement label: a marker with its line symbol first.  O(1) besides the call */
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label) __asm__("FUN_004478f9");
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label)
{
  if ( capturing && pending && pending != current_label && statement_label )
  {
    char row[64];
    int k, line = -1;
    for ( k = 0; k < 64 && k < asked_count && line < 0; ++k )
      if ( *(const int *)(asked[(asked_count - 1 - k) & 63] + 12) == pending )
        line = *(const unsigned short *)(asked[(asked_count - 1 - k) & 63] + 18);   /* (the symbol of this label: its line, +18) */
    snprintf(row, sizeof(row), "\001stmt %d\n", line);
    lib_fputs(row, asm_output);
  }
  return emit_pending_label_real(current_label, pending, statement_label);
}

#define TAIL_LINES 20000
#define TAIL_STATEMENTS 2048
static char raw[TAIL_LINES][INV_LINE], code[TAIL_LINES][INV_LINE];
static int first[TAIL_STATEMENTS + 1], successors[2 * TAIL_STATEMENTS], tail_of[TAIL_STATEMENTS], tail_end[TAIL_STATEMENTS];
static int source_lines[TAIL_STATEMENTS], round_lines[TAIL_STATEMENTS];   /* (a statement's own mark's line, SDS debug records's: -1 none) */
static char labels[TAIL_STATEMENTS][64];

/* (the core's tail_unmerge on the statements: their rows (a RESET and LABEL before a labelled one, STMT, its lines as
   L rows, END), inv_opt_tail_generate_rows, the rows read back into the statements; the count of statements, -1 no
   memory.  O(lines + statements)) */
static char row_line[TAIL_LINES][INV_LINE + 2], row_mark[4 * TAIL_STATEMENTS][80];
static int tail_round_rows(int statements, int lines)
{
  char **rows = malloc(sizeof(char *) * (unsigned int)(lines + 4 * statements + 1)), **out = malloc(sizeof(char *) * (unsigned int)(2 * (lines + 4 * statements) + 1));
  int k, q, c = 0, m = 0, o, s = -1, n = 0;
  if ( !rows || !out )
    return free(rows), free(out), -1;
  memcpy(round_lines, source_lines, sizeof(int) * (unsigned int)statements);
  for ( q = 0; q < statements; ++q )
  {
    if ( labels[q][0] )
      rows[c++] = "RESET", snprintf(row_mark[m], 80, "LABEL %s", labels[q]), rows[c++] = row_mark[m++];
    snprintf(row_mark[m], 80, "STMT %d", q), rows[c++] = row_mark[m++];
    for ( k = first[q]; k < first[q + 1]; ++k )
      snprintf(row_line[k], INV_LINE + 2, "L %.*s", (int)strcspn(code[k], "\n"), code[k]), rows[c++] = row_line[k];
    rows[c++] = "END";
  }
  o = inv_opt_tail_generate_rows(rows, c, statements, tail_of, tail_end, out, round_thread);
  for ( k = 0; k < o && n < TAIL_LINES - 1; ++k )
    if ( !strncmp(out[k], "LABEL ", 6) )
      snprintf(raw[0], 64, "%s", out[k] + 6);   /* (the next statement's label; raw[0] a scratch row here) */
    else if ( !strncmp(out[k], "STMT ", 5) && s < TAIL_STATEMENTS - 2 )
      first[++s] = n, snprintf(labels[s], 64, "%s", k > 0 && !strncmp(out[k - 1], "LABEL ", 6) ? raw[0] : ""),
      source_lines[s] = round_lines[strtol(out[k] + 5, 0, 10) % TAIL_STATEMENTS];   /* (the STMT row's statement's line) */
    else if ( out[k][0] == 'L' && out[k][1] == ' ' && s >= 0 )
      snprintf(raw[1 + n], INV_LINE, "%s\n", out[k] + 2), ++n;
  for ( k = 0; k < n; ++k )
    memcpy(code[k], raw[1 + k], INV_LINE);
  first[s + 1] = n;
  free(rows), free(out);
  return s + 1;
}

/* (`@expect copy_splits`: each statement holding a copy's ".S" rows after the rounds split by inv_split_calls_emissions
   (its lines without its closing branch, the variables' registers of the notes "; A1 <- cram_p" in raw[0 .. count)
   declared): a ".S" an emission's end, its line before the last of an emission, counted, else unsplit.  O(lines x
   the split)) */
static void copy_statement_splits(int count, int statements)
{
  static char lines[256][INV_LINE];
  unsigned int declared = 0;
  int k, q, n, j, c, cc, ends[256], roles[256];
  char reg[4], name[64], label[64];
  for ( k = 0; k < count; ++k )
    if ( raw[k][0] != 1 && sscanf(raw[k], "\t\t\t\t; %3[DA0-7] <- %63s", reg, name) == 2 && strcmp(name, "dead") && strcmp(name, "unused")
         && name[0] != '(' && (reg[0] == 'D' || reg[0] == 'A') )
      declared |= 1u << ((reg[0] == 'A') * 8 + reg[1] - '0');
  for ( q = 0; q < statements; ++q )
  {
    for ( n = 0, k = first[q]; k < first[q + 1] && n < 256; ++k )
      memcpy(lines[n++], code[k], INV_LINE);
    cc = -1;
    if ( n && inv_lines_branch(lines[n - 1], &cc, label) )
      --n;
    for ( k = 0; k < n && strncmp(lines[k], ".S", 2); ++k )
      ;
    if ( k == n )
      continue;
    c = inv_split_calls_emissions(lines, n, declared, cc >= 0 && cc != 11, ends, roles, 256);
    for ( k = 0; k < n; ++k )
      if ( !strncmp(lines[k], ".S", 2) )
      {
        for ( j = 0; j < c && ends[j] != k; ++j )
          ;
        if ( j < c )
          ++copy_splits;
        else
          ++copy_unsplit, say("COPY STATEMENT NOT SPLIT: a \".S\" inside an emission\n");
      }
  }
}

/* the function's statements as SDS debug records's blocks, inv_opt_tail_generate, its tails against opt_tail's merges, round by
   round as the core takes them back.  O(rounds x (lines + statements x merges)) */
static void check(int count)
{
  InvOwnerInput in;
  int k, s = -1, n = 0, symbol = -1, sym, q, data = 0, start = 1, cc, used[TAIL_MERGES] = {0}, found = 0, unmade = 0, round, mark = -1;
  int unmade_tail[TAIL_MERGES], unmade_jumping[TAIL_MERGES];
  char pending[64] = "", label[64], row[INV_LINE + 64];
  for ( k = 0; dump > 1 && k < count; ++k )
    say("  | "), say(raw[k][0] == 1 ? raw[k] + 1 : raw[k]), say("\n");   /* (diagnostics, dd: the captured lines) */
  for ( k = 0; k < count && n < TAIL_LINES - 1; ++k )
  {
    char *l = raw[k];
    if ( l[0] == 1 )
    {
      if ( sscanf(l + 1, "stmt %d", &sym) == 1 && sym >= 0 )
        mark = sym != symbol ? sym : mark, start |= sym != symbol, symbol = sym;   /* (a label of no line symbol: the same
                                                                                       statement; a new line its mark) */
      continue;
    }
    if ( strstr(l, "\tSECTION\t") )
    {
      data = !strstr(l, "\tSECTION\tcode");   /* (a string's data: no code line) */
      continue;
    }
    if ( data )
      continue;
    if ( l[0] == '_' )
    {
      /* a label: an internal one ("_<digits>", a branch target) starts a statement; a statement label not */
      int length = (int)strcspn(l, "\t");
      if ( !is_statement_label_test((unsigned char *)l, length) )
        snprintf(pending, sizeof(pending), "%.*s", length, l), start = 1;
      l += length;
    }
    if ( l[0] != '\t' || l[strspn(l, "\t")] == ';' )
      continue;   /* (a label alone, a comment) */
    if ( (start || pending[0]) && s < TAIL_STATEMENTS - 2 )
      first[++s] = n, snprintf(labels[s], 64, "%s", pending), pending[0] = 0, start = 0, source_lines[s] = mark, mark = -1;
    if ( strstr(l, "\t;") )
      *strstr(l, "\t;") = 0;   /* (the listing's comment after the operands: `BEQ _4 ; case 1`, as the core's lines have none) */
    snprintf(code[n++], INV_LINE, "%s\n", l);
    start |= inv_lines_branch(l, &cc, label);   /* (after a branch a block of its own) */
  }
  ++functions;
  merged_functions += merges > 0, merges_total += merges;
  if ( s < 0 )
    return;
  first[s + 1] = n;
  memset(&in, 0, sizeof(in));
  in.lines = n, in.line = code, in.statements = s + 1, in.first = first, in.successors = successors, in.source_line = source_lines;
  memset(round_thread, 0, sizeof(round_thread));
  for ( round = 0; round < 8; ++round )
  {
    int round_found = 0;
    if ( round )
    {
      /* (the tails back in the rows, the statements and their flow again: the core's next round) */
      int statements = tail_round_rows(s + 1, n);
      if ( statements <= 0 )
        break;
      s = statements - 1, n = first[statements];
      in.lines = n, in.statements = statements;
    }
    inv_lines_statement_flow(code, first, s + 1, (const char (*)[64])labels, successors);
    if ( inv_opt_tail_generate(&in, (const char (*)[64])labels, tail_of, tail_end) <= 0 )
      inv_opt_tail_generate_jumps(&in, (const char (*)[64])labels, tail_of, tail_end);   /* (the core's next: merges without a push) */
    for ( q = 0; q <= s; ++q )
    {
      /* (a tail: its jumping and falling predecessors; matched with a merge of as many redirects) */
      int jumping = 0, falling = 0, p, m;
      for ( p = 0; p <= s; ++p )
        if ( tail_of[p] == q )
        {
          int bra = first[p + 1] > first[p] && inv_lines_branch(code[first[p + 1] - 1], &cc, label) && cc == 11;
          jumping += bra, falling += !bra;   /* (a fall past an earlier round's emptied statements too) */
        }
      if ( !jumping && !falling )
        continue;
      falling += jumping && inv_opt_tail_kept(q);   /* (a kept tail: its falling predecessor the block's own) */
      goto_tails += inv_opt_tail_reading(q) == 5;   /* (tail_goto_reading's) */
      ++found, ++tails_total, blocks += tail_end[q] > q, ++round_found, nested += round > 0;
      for ( p = 0; p <= s; ++p )
        empty += tail_of[p] == q && first[p] == first[p + 1];   /* (a copy into a statement without lines: an emptied tail's) */
      for ( m = 0; m < merges && (used[m] || merge_redirects[m] != jumping || falling != 1); ++m )
        ;
      if ( m < merges )
        used[m] = 1, ++tails_matched;
      else if ( unmade < TAIL_MERGES )
        unmade_tail[unmade] = q, unmade_jumping[unmade++] = jumping;   /* (judged below: its conditional predecessors' copies
                                                    too, a join opt_tail did not make, or a wrong one) */
      if ( (m == merges || dump) && printed++ < 12 )
      {
        snprintf(row, sizeof(row), "FUNCTION %d: tail S%d (%s) with %d jumping and %d falling predecessors: %s; opt_tail's merges %d\n", functions, q,
                 labels[q], jumping, falling, m < merges ? "one of opt_tail's merges" : "no merge of opt_tail's", merges);
        say(row);
      }
    }
    if ( !round_found )
      break;
  }
  for ( k = 0; k < 4096; ++k )
    threads += round_thread[k][0] != 0;   /* (the emptied tails' places, the core's CTHREAD rows) */
  for ( q = 0; q <= s; ++q )
  {
    /* (a jump after the rounds into a statement left without code, an emptied tail's: its jump not taken where the
       tail went, inv_opt_tail_generate_rows) */
    int t = successors[2 * q + 1], k2, code_lines = 0;
    for ( k2 = t >= 0 ? first[t] : 0; t >= 0 && k2 < first[t + 1]; ++k2 )
      code_lines += code[k2][0] == '\t';
    dangling += t >= 0 && first[q + 1] > first[q] && inv_lines_branch(code[first[q + 1] - 1], &cc, label) && cc == 11 && !code_lines;
  }
  {
    /* (the conditional predecessors' copies after the rounds, inv_opt_tail_generate_conds: the core's CTAILIF rows) */
    threaded += inv_opt_tail_thread_flow(&in, successors);   /* (the core's last pass: the jumps past emptied tails) */
    static int cond_of[TAIL_STATEMENTS], copy_to[TAIL_STATEMENTS];
    static int flow[2 * TAIL_STATEMENTS];
    InvStatementJoin *join = 0;
    int made_joins;
    if ( inv_opt_tail_generate_conds(&in, (const char (*)[64])labels, cond_of, tail_end, copy_to) <= 0 )
      memset(cond_of, 0xff, sizeof(cond_of));
    /* (the constructs' joins over the flow the core's structure stages read: each copy's branch where its end goes) */
    memcpy(flow, successors, sizeof(int) * 2u * (unsigned int)(s + 1));
    for ( q = 0; q <= s; ++q )
      if ( cond_of[q] >= 0 )
        flow[2 * q + 1] = copy_to[q];
    in.successors = flow, made_joins = inv_statement_joins(&in, (const char (*)[64])labels, &join), in.successors = successors, free(join);
    constructs += made_joins > 0 ? made_joins : 0;
    for ( k = 0; k < unmade; )
    {
      /* (a tail no merge matched by its jumps: its conditional predecessors' copies redirects too (each then part a
         block of the jump, folded by the next round's opt_fold), the forward's merge of them all; opt_tail_group_check) */
      int m, c = 0;
      for ( q = 0; q <= s; ++q )
        c += cond_of[q] == unmade_tail[k];
      for ( m = 0; c && m < merges && (used[m] || merge_redirects[m] != unmade_jumping[k] + c); ++m )
        ;
      if ( c && m < merges )
        used[m] = 1, ++tails_matched, unmade_tail[k] = unmade_tail[unmade - 1], unmade_jumping[k] = unmade_jumping[--unmade];
      else
        ++k;
    }
    if ( 1 )
      for ( q = 0; q <= s; ++q )
        if ( cond_of[q] >= 0 )
        {
          ++conds;
          snprintf(row, sizeof(row), "FUNCTION %d: S%d's conditional branch a copy of S%d .. S%d, its end to S%d\n", functions, q, cond_of[q],
                   tail_end[cond_of[q]], copy_to[q]);
          if ( dump )
            say(row);
        }
  }
  {
    /* (a tail no merge gives: wrong when a merge of the function is left unmatched -- the tail should have been that
       one -- else a join opt_tail did not make: a conditional expression's arms pushing an argument, the same code as
       the merged calls of an if / else, the original compiler trace */
    int m, left = 0;
    for ( m = 0; m < merges; ++m )
      left += !used[m];
    merges_left += left;
    if ( unmade && left )
      wrong += unmade;
    else
      joins += unmade;
  }
  if ( wanted_copy_splits >= 0 )
    copy_statement_splits(count, s + 1);
  for ( q = 0; dump && q <= s; ++q )
  {
    /* (diagnostics: the statements, their labels, flow and tails) */
    snprintf(row, sizeof(row), "S%d label %s next %d branch %d tail %d end %d\n", q, labels[q][0] ? labels[q] : "-", successors[2 * q], successors[2 * q + 1],
             tail_of[q], tail_end[q]);
    say(row);
    for ( k = first[q]; k < first[q + 1]; ++k )
      say("    "), say(code[k]);
  }
}

/* genblk: the function's code into the scratch file, read back and checked; the merges reset.  O(the function's
   code) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("opt_tail.s");
  FILE *saved = asm_output, *in;
  int r, n = 0;
  asm_output = lib_fopen(path, "w");
  capturing = 1;
  r = genblk_real(first_block);
  capturing = 0;
  lib_fclose(asm_output);
  asm_output = saved;
  in = lib_fopen(path, "r");
  while ( in && n < TAIL_LINES && lib_fgets(raw[n], INV_LINE, in) )
    raw[n][strcspn(raw[n], "\n")] = 0, ++n;
  if ( in )
    lib_fclose(in);
  check(n);
  merges = 0;
  return r;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[512];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "opt_tail: %d functions, %d with merges (%d merges); tails found %d (%d blocks of more than one statement): opt_tail's "
           "merges %d, joins it did not make %d, wrong %d; merges left merged %d\n", functions, merged_functions, merges_total, tails_total, blocks,
           tails_matched, joins, wrong, merges_left);
  say(text);
  if ( wanted_blocks >= 0 && blocks != wanted_blocks )
    snprintf(text, sizeof(text), "blocks %d, expected %d\n", blocks, wanted_blocks), say(text);
  if ( wanted_tails >= 0 && tails_total != wanted_tails )
    snprintf(text, sizeof(text), "tails %d, expected %d\n", tails_total, wanted_tails), say(text);
  if ( wanted_nested >= 0 && nested != wanted_nested )
    snprintf(text, sizeof(text), "nested tails %d, expected %d\n", nested, wanted_nested), say(text);
  if ( wanted_conds >= 0 && conds != wanted_conds )
    snprintf(text, sizeof(text), "conditional tails %d, expected %d\n", conds, wanted_conds), say(text);
  if ( wanted_dangling >= 0 && dangling != wanted_dangling )
    snprintf(text, sizeof(text), "jumps into emptied tails %d, expected %d\n", dangling, wanted_dangling), say(text);
  if ( wanted_threads >= 0 && threads != wanted_threads )
    snprintf(text, sizeof(text), "emptied tails' places %d, expected %d\n", threads, wanted_threads), say(text);
  if ( wanted_constructs >= 0 && constructs != wanted_constructs )
    snprintf(text, sizeof(text), "constructs' joins %d, expected %d\n", constructs, wanted_constructs), say(text);
  if ( wanted_threaded >= 0 && threaded != wanted_threaded )
    snprintf(text, sizeof(text), "jumps threaded past emptied tails %d, expected %d\n", threaded, wanted_threaded), say(text);
  if ( wanted_empty >= 0 && empty != wanted_empty )
    snprintf(text, sizeof(text), "copies into emptied tails %d, expected %d\n", empty, wanted_empty), say(text);
  if ( wanted_goto_tails >= 0 && goto_tails != wanted_goto_tails )
    snprintf(text, sizeof(text), "goto tails %d, expected %d\n", goto_tails, wanted_goto_tails), say(text);
  if ( wanted_copy_splits >= 0 && (copy_splits != wanted_copy_splits || copy_unsplit) )
    snprintf(text, sizeof(text), "copies' statements split %d (unsplit %d), expected %d\n", copy_splits, copy_unsplit, wanted_copy_splits), say(text);
  if ( wrong || (wanted_blocks >= 0 && blocks != wanted_blocks) || (wanted_tails >= 0 && tails_total != wanted_tails)
       || (wanted_nested >= 0 && nested != wanted_nested) || (wanted_conds >= 0 && conds != wanted_conds)
       || (wanted_dangling >= 0 && dangling != wanted_dangling) || (wanted_empty >= 0 && empty != wanted_empty)
       || (wanted_threaded >= 0 && threaded != wanted_threaded) || (wanted_constructs >= 0 && constructs != wanted_constructs)
       || (wanted_threads >= 0 && threads != wanted_threads) || (wanted_copy_splits >= 0 && (copy_splits != wanted_copy_splits || copy_unsplit))
       || (wanted_goto_tails >= 0 && goto_tails != wanted_goto_tails) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  char line[256], *at;
  FILE *expectations = lib_fopen(argv[2], "r");
  while ( expectations && lib_fgets(line, sizeof(line), expectations) )
    if ( (at = strstr(line, "@expect blocks ")) )
      wanted_blocks = (int)strtol(at + 15, 0, 10);   /* (the input's expectations) */
    else if ( (at = strstr(line, "@expect tails ")) )
      wanted_tails = (int)strtol(at + 14, 0, 10);
    else if ( (at = strstr(line, "@expect nested ")) )
      wanted_nested = (int)strtol(at + 15, 0, 10);
    else if ( (at = strstr(line, "@expect conds ")) )
      wanted_conds = (int)strtol(at + 14, 0, 10);
    else if ( (at = strstr(line, "@expect dangling ")) )
      wanted_dangling = (int)strtol(at + 17, 0, 10);
    else if ( (at = strstr(line, "@expect empty ")) )
      wanted_empty = (int)strtol(at + 14, 0, 10);
    else if ( (at = strstr(line, "@expect threaded ")) )
      wanted_threaded = (int)strtol(at + 17, 0, 10);
    else if ( (at = strstr(line, "@expect joins ")) )
      wanted_constructs = (int)strtol(at + 14, 0, 10);
    else if ( (at = strstr(line, "@expect threads ")) )
      wanted_threads = (int)strtol(at + 16, 0, 10);
    else if ( (at = strstr(line, "@expect goto_tails ")) )
      wanted_goto_tails = (int)strtol(at + 19, 0, 10);
    else if ( (at = strstr(line, "@expect copy_splits ")) )
      wanted_copy_splits = (int)strtol(at + 20, 0, 10);
  if ( expectations )
    lib_fclose(expectations);
  on_exit(report, 0);
  dump = argc > 3 && argv[3][0] == 'd' ? 1 + (argv[3][1] == 'd') : 0;
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
