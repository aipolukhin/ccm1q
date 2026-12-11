/* inv_statement_if_generate and inv_codexp_condition_negation on the real functions of a compilation (the generating
   direction, the structured form 2026-11-10), the capture of test_real_while.c (whose head follows).

   The truth: the input's `@expect shapes <function> if=<n> else=<m> do=<d>` comments, the function (its last genblk,
   current_function_symbol's) holding n ifs (m with an else) and d do loops written as such; `@expect switches <function>
   <n>`: n switches whose bodies inv_statement_switch_generate closes (the dispatch inv_emit_switch_generate's); `@expect negation <opcode>
   <opcode>`: an if's condition tree whose root is the first gets the second (inv_codexp_condition_negation on a tree
   of that root over a variable and a constant: a comparison's inverted relation, an LNOT's operand); `@expect choose
   named`: the ifs whose then part holds a label named from before them taken (inv_statement_if_choose).
   Usage: test_real_if OPTIONS INPUT [d]

   ---- test_real_while.c's head:
   inv_statement_while_generate on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: statement 00411a57's loop entries.  A while's (ccm1q_prepare_node_record 004147b4) and a for's
   (ccm1q_set_node_record 00408cb8) entry block gets exit 7 (+0x24), or 2 when the condition tests or contains a call;
   genblk 004479d4 prints exits 2 and 7 alike (its lines 683-690: emit_jump_to_label 00450010 of BRA and the target
   block's (+0x28) emission label (+0xc)).  add_preheader 0046a850 (its lines 70-85) puts a preheader after an outside
   predecessor jumping into a loop (exit 2, or 7 falling into the loop): the predecessor exit 1, the preheader exit 2
   to the header; such a preheader after an exit 7 entry is an entry too.  The blocks with exit 7 when genblk begins
   (word 0 the next) and those preheaders, and the label
   text gensym 004057f5 gives each jump emit_jump_to_label prints to one's target: the loops' test labels.  genblk's
   code of each function goes into a scratch file and becomes SDS debug records's statements as in test_real_block_copy.c (a
   source line's first statement label, an internal label, after a branch); inv_statement_while_generate's loops on
   them give their test statements' labels.  A loop the inverse finds whose label is no exit 7 entry's test is a call
   condition's (exit 2: the test statement calls) or wrong (exit 1); an entry's loop it leaves (its test or body
   labelled for another branch too: a continue, a goto) is counted.  synthetic-while.i's w8 is a goto loop whose
   entry (exit 2) opt_tail 0047d3a0 merged with the body's tail: its lines are no loop's shape.
   Usage: test_real_while OPTIONS INPUT [d] */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "tree_probe.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl debug_line_wanted_real(int line_symbol) __asm__("FUN_0047b536_real");
extern int __cdecl emit_pending_label_real(int current_label, int pending, int statement_label) __asm__("FUN_004478f9_real");
extern void __cdecl emit_jump_to_label_real(int condition, unsigned int label_number, char *suffix) __asm__("FUN_00450010_real");
extern char *__cdecl gensym_while(unsigned int label_number) __asm__("FUN_004057f5");
extern int __cdecl add_preheader_real(int *first_block, int *loop_record) __asm__("FUN_0046a850_real");
extern int __cdecl is_statement_label_test(unsigned char *text, int length) __asm__("FUN_00467187");
extern void __cdecl codexp_real(void *rule, void *tree) __asm__("FUN_00421c63_real");
extern void __cdecl emit_conditional_branch_real(void *tree, unsigned int label, char *source) __asm__("FUN_0045008c_real");
extern void __cdecl emit_folded_exit_real(int symbol, void *tree, unsigned int label, char *source) __asm__("FUN_004500de_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

#define WHILE_ENTRIES 256
static int dump, capturing;
static int functions, entries, found, calls, left, wrong;
static const unsigned char *entry_block[WHILE_ENTRIES];
static int entry_count, test_count, preheader_count;
static char tests[WHILE_ENTRIES][64];
static const unsigned char *preheader[WHILE_ENTRIES];

/* add_preheader: a preheader put after an exit 7 entry of the loop (header loop_record[3]) is the entry.  O(blocks)
   besides the call */
int __cdecl add_preheader_wrapper(int *first_block, int *loop_record) __asm__("FUN_0046a850");
int __cdecl add_preheader_wrapper(int *first_block, int *loop_record)
{
  static const unsigned char *sevens[WHILE_ENTRIES];
  const unsigned char *b, *made;
  int n = 0, k;
  for ( b = (const unsigned char *)first_block; b && n < WHILE_ENTRIES; b = *(const unsigned char *const *)b )
    if ( b[36] == 7 && *(const int *)(b + 40) == loop_record[3] )
      sevens[n++] = b;
  made = (const unsigned char *)add_preheader_real(first_block, loop_record);
  for ( k = 0; made && made[36] == 2 && k < n && preheader_count < WHILE_ENTRIES; ++k )
    if ( sevens[k][36] == 1 && *(const unsigned char *const *)sevens[k] == made )
    {
      preheader[preheader_count++] = made;
      break;
    }
  return (int)made;
}

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* a jump genblk prints: its label's text when it is an exit 7 entry's target's.  O(entries) besides the call */
void __cdecl emit_jump_to_label_wrapper(int condition, unsigned int label_number, char *suffix) __asm__("FUN_00450010");
void __cdecl emit_jump_to_label_wrapper(int condition, unsigned int label_number, char *suffix)
{
  int k;
  for ( k = 0; capturing && k < entry_count && test_count < WHILE_ENTRIES; ++k )
    if ( *(const unsigned char *const *)(entry_block[k] + 40) && *(const unsigned int *)(*(const unsigned char *const *)(entry_block[k] + 40) + 12) == label_number )
    {
      snprintf(tests[test_count++], 64, "_%s", gensym_while(label_number));   /* (emit_branch puts the "_") */
      break;
    }
  emit_jump_to_label_real(condition, label_number, suffix);
}

/* debug_line_wanted: the statement labels' markers (test_real_block_copy.c).  O(1) besides the call */
static int asked[64], asked_count;
int __cdecl debug_line_wanted_wrapper(int line_symbol) __asm__("FUN_0047b536");
int __cdecl debug_line_wanted_wrapper(int line_symbol)
{
  if ( line_symbol )
    asked[asked_count++ & 63] = line_symbol;
  return debug_line_wanted_real(line_symbol);
}
/* emit_pending_label: a statement label's marker with its line symbol's line.  O(1) besides the call */
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label) __asm__("FUN_004478f9");
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label)
{
  if ( capturing && pending && pending != current_label && statement_label )
  {
    char row[64];
    int k, line = -1;
    for ( k = 0; k < 64 && k < asked_count && line < 0; ++k )
      if ( *(const int *)(asked[(asked_count - 1 - k) & 63] + 12) == pending )
        line = *(const unsigned short *)(asked[(asked_count - 1 - k) & 63] + 18);
    snprintf(row, sizeof(row), "\001stmt %d\n", line);
    lib_fputs(row, asm_output);
  }
  return emit_pending_label_real(current_label, pending, statement_label);
}

/* codexp, emit_conditional_branch and emit_folded_exit as genblk calls them (its expression actions, its conditional
   exits: genblk.c 391, 457, 698, 708): the tree read (tree_probe.h, the forward's own) into the pool and its marker in the
   scratch file before the code ("\001tree K", "\001cond K"), the calls nested in one none.  O(the tree) besides the call */
#define IF_TREES 8192
static InvTree *tree_pool;
static int tree_count, probing;
static void tree_marker(const char *kind, const void *node)
{
  char row[32];
  if ( !capturing || probing || tree_count >= IF_TREES || (!tree_pool && !(tree_pool = calloc(IF_TREES, sizeof(InvTree)))) )
    return;
  tree_probe_read(node, &tree_pool[tree_count]);
  snprintf(row, sizeof(row), "\001%s %d\n", kind, tree_count++);
  lib_fputs(row, asm_output);
}
/* (an expression action's (or the return's) tree marked.  O(the tree) besides the call) */
void __cdecl codexp_wrapper(void *rule, void *tree) __asm__("FUN_00421c63");
void __cdecl codexp_wrapper(void *rule, void *tree)
{
  int was = probing;
  tree_marker("tree", tree), probing = 1;
  codexp_real(rule, tree);
  probing = was;
}
/* (a conditional exit's condition marked.  O(the tree) besides the call) */
void __cdecl emit_conditional_branch_wrapper(void *tree, unsigned int label, char *source) __asm__("FUN_0045008c");
void __cdecl emit_conditional_branch_wrapper(void *tree, unsigned int label, char *source)
{
  int was = probing;
  tree_marker("cond", tree), probing = 1;
  emit_conditional_branch_real(tree, label, source);
  probing = was;
}
/* (a folded exit's condition marked.  O(the tree) besides the call) */
void __cdecl emit_folded_exit_wrapper(int symbol, void *tree, unsigned int label, char *source) __asm__("FUN_004500de");
void __cdecl emit_folded_exit_wrapper(int symbol, void *tree, unsigned int label, char *source)
{
  int was = probing;
  tree_marker("cond", tree), probing = 1;
  emit_folded_exit_real(symbol, tree, label, source);
  probing = was;
}

#define IF_LINES 20000
#define IF_STATEMENTS 2048
static char raw[IF_LINES][INV_LINE], code[IF_LINES][INV_LINE];
static int first[IF_STATEMENTS + 1], successors[2 * IF_STATEMENTS], loop_test[IF_STATEMENTS];
static int if_join[IF_STATEMENTS], else_join[IF_STATEMENTS], do_head[IF_STATEMENTS], if_last[IF_STATEMENTS], ever_head[IF_STATEMENTS];
static int for_init[IF_STATEMENTS], for_step[IF_STATEMENTS], source_line[IF_STATEMENTS];
static char step_whole[IF_STATEMENTS];
static char start_label[IF_STATEMENTS][2][24];   /* (a statement's first labels: an internal one, a statement label) */
static int stmt_last[IF_STATEMENTS], stmt_cond[IF_STATEMENTS], stmt_count[IF_STATEMENTS];   /* (its last expression's and
                                                                                          its condition's trees, the count) */
/* (each function's statements kept for its for loops at the end: their count, the whiles, the do loops, the first labels,
   the trees) */
static struct { char name[64]; int n; int *loop_test, *do_head, *count; char (*start)[2][24]; char (*label)[64]; const InvTree **last, **cond; } kept[256];
static int kept_count;
static FILE *all_output;
static char test_only[IF_STATEMENTS];
/* (a statement its condition alone, as the core's rows say it (one CCOND row): here its lines compares, tests and
   register loads ending in the conditional branch.  O(the statement's lines)) */
static int condition_alone(int from, int to)
{
  int q, cc;
  char label[64];
  for ( q = from; q < to; ++q )
  {
    const char *m = code[q] + 1;
    const char *comma = strrchr(m, ',');
    if ( q + 1 == to ? !inv_lines_branch(code[q], &cc, label) || cc == 11
                     : strncmp(m, "CMP", 3) && strncmp(m, "TST", 3) && strncmp(m, "BTST", 4)
                       && (strncmp(m, "MOVE", 4) || !comma || (comma[1] != 'A' && comma[1] != 'D' && comma[1] != '&')) )
      return 0;   /* (a register's load the core's TEMP row, no statement of its own) */
  }
  return to > from;
}
static char labels[IF_STATEMENTS][64];
static int failures, expect_count, checked, result_count;
enum { KINDS = 9 };   /* (the counted kinds: switches, chains, whiles, fors, goto chains, for loops, their steps, break ends,
                          do loops' || / && tests) */
static struct { char name[64], shapes[64]; int count[KINDS]; } results[256];   /* (a function's shapes: its last genblk's) */
static InvStatementSwitch stt_switches[16];
static InvSwitchGen switch_gen;
extern int current_function_symbol_if __asm__("DAT_004bd6a8");
static struct { char check[32], name[64], text[160]; } expects[128];
static int choose_named;   /* (`@expect choose named`: the structuring's named-if choices taken, check's) */

/* the input's `@expect` comments.  O(the input's lines) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *in = lib_fopen(path, "r");
  const char *at;
  while ( in && expect_count < 128 && lib_fgets(line, sizeof(line), in) )
    if ( (at = strstr(line, "@expect ")) )
    {
      char *end = strstr(line, "*/");
      if ( end )
        *end = 0;
      if ( sscanf(at + 8, "%31s %63s %159[^\n]", expects[expect_count].check, expects[expect_count].name, expects[expect_count].text) >= 2 )
        ++expect_count;
    }
  if ( in )
    lib_fclose(in);
}

/* the function's statements, the inverse's ifs and do loops against the expectation of its ordinal.  O(lines +
   statements log statements + expectations) */
static void check(int count)
{
  InvOwnerInput in;
  int k, s = -1, n = 0, symbol = -1, sym, data = 0, start = 1, cc, q, ifs = 0, elses = 0, dos = 0, chains = 0, whiles = 0, fors = 0, gotos = 0;
  int tree[64], cond[64], trees = 0;   /* (the trees' markers before the next code line: its statement's) */
  char pending[64] = "", statement_label[24] = "", label[64], row[INV_LINE + 64], name[64];
  for ( k = 0; k < count && n < IF_LINES - 1; ++k )
  {
    char *l = raw[k];
    if ( l[0] == 1 )
    {
      if ( sscanf(l + 1, "stmt %d", &sym) == 1 && sym >= 0 )
        start |= sym != symbol, symbol = sym;
      else if ( trees < 64 && sscanf(l + 1, "tree %d", &tree[trees]) == 1 )
        cond[trees++] = 0;
      else if ( trees < 64 && sscanf(l + 1, "cond %d", &tree[trees]) == 1 )
        cond[trees++] = 1;
      continue;
    }
    if ( strstr(l, "\tSECTION\t") )
    {
      data = !strstr(l, "\tSECTION\tcode");
      continue;
    }
    if ( data || l[0] == '.' )
      continue;
    if ( l[0] == '_' )
    {
      int length = (int)strcspn(l, "\t");
      if ( !is_statement_label_test((unsigned char *)l, length) )
        snprintf(pending, sizeof(pending), "%.*s", length, l), start = 1;
      else
        snprintf(statement_label, sizeof(statement_label), "%.*s", length, l);
      l += length;
    }
    if ( l[0] != '\t' || l[strspn(l, "\t")] == ';' )
      continue;
    if ( (start || pending[0]) && s < IF_STATEMENTS - 2 )
    {
      first[++s] = n, snprintf(labels[s], 64, "%s", pending), start = 0;
      snprintf(start_label[s][0], 24, "%s", pending), snprintf(start_label[s][1], 24, "%s", statement_label);
      pending[0] = statement_label[0] = 0, stmt_last[s] = stmt_cond[s] = -1, stmt_count[s] = 0;
    }
    for ( q = 0; s >= 0 && q < trees; ++q )
      if ( cond[q] )
        stmt_cond[s] = tree[q];
      else
        stmt_last[s] = tree[q], ++stmt_count[s];
    trees = 0;
    if ( strstr(l, "\t;") )
      *strstr(l, "\t;") = 0;   /* (the listing's comment after the operands: `BRA _24 ; default`) */
    snprintf(code[n++], INV_LINE, "%s\n", l);
    start |= inv_lines_branch(l, &cc, label);
  }
  ++functions;
  if ( s < 0 )
    return;
  first[s + 1] = n;
  memset(&in, 0, sizeof(in));
  in.lines = n, in.line = code, in.statements = s + 1, in.first = first, in.successors = successors;
  inv_lines_statement_flow(code, first, s + 1, (const char (*)[64])labels, successors);
  inv_statement_while_generate(&in, (const char (*)[64])labels, loop_test);
  for ( q = 0; q <= s; ++q )
    test_only[q] = (char)condition_alone(first[q], first[q + 1]);
  inv_statement_if_generate(&in, (const char (*)[64])labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
  if ( choose_named )
  {
    /* (`@expect choose named`: each if whose then part holds a label named from before it (the structuring's choices,
       inv_statement_if_choices) taken, as the core's printing takes it where the gotos are fewer (inv_statement_if_choose)) */
    static int kind[64], statement[64];
    static char taken[64], named[IF_STATEMENTS];
    int c, m = inv_statement_if_choices(kind, statement, taken, 64);
    memset(named, 0, sizeof(named));
    for ( c = 0; c < m; ++c )
      named[statement[c]] = kind[c] == 2;
    inv_statement_if_choose(0, named);
    inv_statement_if_generate(&in, (const char (*)[64])labels, loop_test, test_only, if_join, else_join, do_head, if_last, ever_head);
    inv_statement_if_choose(0, 0);
  }
  for ( q = 0; q <= s; ++q )
    ifs += if_join[q] >= 0, elses += else_join[q] >= 0, dos += do_head[q] >= 0, chains += if_last[q] >= 0 && if_join[q] != -2, whiles += loop_test[q] >= 0,
    fors += ever_head[q] >= 0, gotos += if_join[q] == -2;
  snprintf(name, sizeof(name), "%s", current_function_symbol_if ? (const char *)(current_function_symbol_if + 48) : "?");
  snprintf(row, sizeof(row), "if=%d else=%d do=%d", ifs, elses, dos);
  for ( k = 0; k < result_count && strcmp(results[k].name, name); ++k )
    ;
  if ( k == result_count && result_count < 256 )
    ++result_count;
  if ( k < 256 )
  {
    /* (the switches: each dispatch as the core reads it, inv_emit_switch_generate, its cases' statements by their labels;
       the default's the dispatch's closing jump's target, else where it falls) */
    int w = 0, c, j;
    for ( q = 0; q <= s && w < 16; ++q )
      if ( inv_emit_switch_generate(&in, (const char (*)[64])labels, q, &switch_gen) > 0 && switch_gen.cases <= INV_SWITCH_CASES )
      {
        int last = q + switch_gen.statements - 1;
        stt_switches[w].s = q, stt_switches[w].k = switch_gen.statements, stt_switches[w].cases = switch_gen.cases;
        for ( c = 0; c < switch_gen.cases; ++c )
          for ( stt_switches[w].case_statement[c] = switch_gen.case_[c].label[0] ? -1 : q + switch_gen.statements, j = 0;   /* (-1 a label no
                                                                                  statement begins, the exit: the core's) */
                switch_gen.case_[c].label[0] && j <= s; ++j )
            if ( !strcmp(labels[j], switch_gen.case_[c].label) )
              stt_switches[w].case_statement[c] = j;
        stt_switches[w].default_statement = switch_gen.default_label[0] ? -2 : -1;   /* (-2: a label no statement begins, the
                                                                                    exit; none named: the inverse's) */
        for ( j = 0; switch_gen.default_label[0] && j <= s; ++j )
          if ( !strcmp(labels[j], switch_gen.default_label) )
            stt_switches[w].default_statement = j;
        ++w, q = last;
      }
    results[k].count[1] = chains, results[k].count[2] = whiles, results[k].count[3] = fors, results[k].count[4] = gotos;
    for ( results[k].count[8] = 0, q = 0; q <= s; ++q )
      results[k].count[8] += do_head[q] >= 0 && inv_statement_do_test_first(&in, do_head[q], q, test_only) < q;   /* (`@expect dochains`) */
    if ( kept_count < 256 && (kept[kept_count].loop_test = malloc(sizeof(int) * (unsigned int)(s + 1)))
         && (kept[kept_count].start = malloc(sizeof(start_label[0]) * (unsigned int)(s + 1)))
         && (kept[kept_count].label = malloc(sizeof(labels[0]) * (unsigned int)(s + 1)))
         && (kept[kept_count].do_head = malloc(sizeof(int) * (unsigned int)(s + 1))) && (kept[kept_count].count = malloc(sizeof(int) * (unsigned int)(s + 1)))
         && (kept[kept_count].last = calloc((unsigned int)(s + 1), sizeof(InvTree *))) && (kept[kept_count].cond = calloc((unsigned int)(s + 1), sizeof(InvTree *))) )
    {
      for ( q = 0; q <= s; ++q )
        kept[kept_count].last[q] = stmt_last[q] >= 0 ? &tree_pool[stmt_last[q]] : 0, kept[kept_count].cond[q] = stmt_cond[q] >= 0 ? &tree_pool[stmt_cond[q]] : 0;
      memcpy(kept[kept_count].do_head, do_head, sizeof(int) * (unsigned int)(s + 1)), memcpy(kept[kept_count].count, stmt_count, sizeof(int) * (unsigned int)(s + 1));
      /* (the for loops at the end, from the `.S` records the compiler writes after the function) */
      snprintf(kept[kept_count].name, 64, "%s", name), kept[kept_count].n = s + 1;
      memcpy(kept[kept_count].loop_test, loop_test, sizeof(int) * (unsigned int)(s + 1));
      memcpy(kept[kept_count].start, start_label, sizeof(start_label[0]) * (unsigned int)(s + 1));
      memcpy(kept[kept_count].label, labels, sizeof(labels[0]) * (unsigned int)(s + 1)), ++kept_count;
    }
    results[k].count[0] = w ? inv_statement_switch_generate(&in, (const char (*)[64])labels, stt_switches, w) : 0;
    for ( results[k].count[7] = 0, c = 0; c < w; ++c )
      results[k].count[7] += stt_switches[c].end >= 0 && stt_switches[c].default_jump < 0 && stt_switches[c].default_statement == stt_switches[c].end;
      /* (`@expect breakends <function> <n>`: n switches whose default is a break at their end, the end past the cases'
         merged tails: statement_switch_tail_end) */
    for ( c = 0; dump && c < w; ++c )
    {
      char text[160];
      snprintf(text, sizeof(text), "SWITCH %s at %d k %d cases %d (first %d) default %d end %d\n", name, stt_switches[c].s, stt_switches[c].k,
               stt_switches[c].cases, stt_switches[c].case_statement[0], stt_switches[c].default_statement, stt_switches[c].end), say(text);
      for ( j = 0; j <= s; ++j )
        snprintf(text, sizeof(text), "   stmt %d label [%s] succ %d %d first line %s", j, labels[j], successors[2 * j], successors[2 * j + 1], code[first[j]]), say(text);
    }
    snprintf(results[k].name, 64, "%s", name), snprintf(results[k].shapes, 64, "%s", row);
  }
  if ( dump )
  {
    snprintf(row, sizeof(row), "FUNCTION %d: if=%d else=%d do=%d\n", functions, ifs, elses, dos), say(row);
    for ( k = 0; k < n; ++k )
      say("    "), say(code[k]);
  }
}

/* genblk: its code into the scratch file, read back and checked.  O(the function's code) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("if.s");
  FILE *saved = asm_output, *in;
  int r, n = 0;
  asm_output = lib_fopen(path, "w");
  capturing = 1;
  r = genblk_real(first_block);
  capturing = 0;
  lib_fclose(asm_output);
  asm_output = saved;
  if ( !all_output )
    all_output = lib_fopen(inv_inst_scratch_path("if-all.s"), "w");   /* (what the compiler writes after the code, its `.S`
                                                                         records among it: for_loops') */
  if ( all_output )
    asm_output = all_output;
  in = lib_fopen(path, "r");
  while ( in && n < IF_LINES && lib_fgets(raw[n], INV_LINE, in) )
    raw[n][strcspn(raw[n], "\n")] = 0, ++n;
  if ( in )
    lib_fclose(in);
  check(n);
  return r;
}

/* the negation expectations: a tree of the root opcode over a variable and a constant, its if condition's root.
   O(expectations) */
static void negations(void)
{
  int k;
  for ( k = 0; k < expect_count; ++k )
  {
    InvTree x, c;
    int op = (int)strtol(expects[k].name, 0, 10), want = (int)strtol(expects[k].text, 0, 10), v, l, got;
    char text[128];
    if ( strcmp(expects[k].check, "negation") )
      continue;
    x.count = 0;
    v = inv_inst_tree_add(&x, OP_VARIABLE, 4, 0, -1, -1);
    l = inv_inst_tree_add(&x, OP_CONST, 4, 3, -1, -1);
    x.root = op == OP_LNOT ? inv_inst_tree_add(&x, OP_LNOT, 4, 1, v, -1) : inv_inst_tree_add(&x, op, 4, 0, v, l);
    got = inv_codexp_condition_negation(&x, &c) ? c.node[c.root].opcode : -1;
    ++checked;
    if ( got != want )
      snprintf(text, sizeof(text), "negation %d: %d, expected %d\n", op, got, want), say(text), ++failures;
  }
}

/* the shapes expectations against each function's last genblk: `shapes` the ifs, elses and do loops, each other kind its
   count (kinds[]).  O(expectations x functions) */
static void shapes(void)
{
  static const char *const kinds[KINDS] = {"switches", "chains", "whiles", "fors", "gotochains", "forloops", "forsteps", "breakends",
                                             "dochains"};
  int k, q, c;
  char text[512];
  for ( k = 0; k < expect_count; ++k )
  {
    for ( c = 0; c < KINDS && strcmp(expects[k].check, kinds[c]); ++c )
      ;
    if ( c == KINDS && strcmp(expects[k].check, "shapes") )
      continue;
    for ( q = 0; q < result_count && strcmp(results[q].name, expects[k].name); ++q )
      ;
    ++checked;
    if ( c < KINDS )
    {
      if ( q == result_count || results[q].count[c] != (int)strtol(expects[k].text, 0, 10) )
        snprintf(text, sizeof(text), "%s: %d %s, expected %s\n", expects[k].name, q < result_count ? results[q].count[c] : -1, kinds[c],
                 expects[k].text), say(text), ++failures;
      continue;
    }
    if ( q == result_count || strcmp(results[q].shapes, expects[k].text) )
      snprintf(text, sizeof(text), "%s: %s, expected %s\n", expects[k].name, q < result_count ? results[q].shapes : "none",
               expects[k].text), say(text), ++failures;
  }
}

/* the kept functions' for loops (inv_statement_for_generate) on SDS debug records's marks as the linker makes them from the
   compiler's `.S` records (what it writes after each function's code, kept in a scratch file, read once): a statement
   record (kind 0x1000xx) per statement label with its source line, each line's first record a mark; a statement's line
   its first label's mark (bsearch), -1 none.  O(records + statements x log marks) */
typedef struct { char function[64], label[24]; int line; } ForRecord;
static int by_record_label(const void *a, const void *b)
{
  return strcmp(((const ForRecord *)a)->label, ((const ForRecord *)b)->label);
}
/* (the for loops above.  O(records + statements x log marks)) */
static void for_loops(void)
{
  static char line[512], label[64], function[64];
  static unsigned char seen[1 << 16];
  enum { RECORDS = 16384 };
  ForRecord *record = calloc(RECORDS, sizeof(ForRecord)), *mark = calloc(RECORDS, sizeof(ForRecord)), key, *hit;
  FILE *in;
  int f, s, q, k, records = 0, marks, kind, number;
  if ( all_output )
    lib_fclose(all_output), all_output = 0;
  in = lib_fopen(inv_inst_scratch_path("if-all.s"), "r");
  while ( in && record && lib_fgets(line, sizeof(line), in) )
    if ( !strncmp(line, "\t.S\t", 4) && sscanf(line + 4, "%63[^,],%i,%i", label, &kind, &number) == 3 )
    {
      if ( kind == 0x10 )
        snprintf(function, sizeof(function), "%s", label + (label[0] == '_'));
      else if ( (kind & 0x100000) && records < RECORDS && number > 0 && number < (int)sizeof(seen) )
        snprintf(record[records].function, 64, "%s", function), snprintf(record[records].label, 24, "%s", label), record[records++].line = number;
    }
  if ( in )
    lib_fclose(in);
  for ( f = 0; record && mark && f < kept_count; ++f )
  {
    InvOwnerInput input;
    int *source = calloc((unsigned int)kept[f].n + 1, sizeof(int)), *init = calloc((unsigned int)kept[f].n + 1, sizeof(int));
    int *step = calloc((unsigned int)kept[f].n + 1, sizeof(int));
    char *whole = calloc((unsigned int)kept[f].n + 1, 1);
    for ( marks = q = 0; source && q < records; ++q )
      if ( !strcmp(record[q].function, kept[f].name) && !seen[record[q].line] )
        seen[record[q].line] = 1, mark[marks++] = record[q];   /* (the line's first record: its mark) */
    for ( q = 0; q < marks; ++q )
      seen[mark[q].line] = 0;
    qsort(mark, (unsigned int)marks, sizeof(ForRecord), by_record_label);
    for ( s = 0; source && init && step && whole && s < kept[f].n; ++s )
      for ( source[s] = -1, k = 0; k < 2 && source[s] < 0; ++k )
        if ( kept[f].start[s][k][0] && (snprintf(key.label, 24, "%s", kept[f].start[s][k]), hit = bsearch(&key, mark, (unsigned int)marks, sizeof(ForRecord), by_record_label)) )
          source[s] = hit->line;
    memset(&input, 0, sizeof(input));
    input.statements = kept[f].n, input.source_line = source;
    for ( q = 0; q < result_count && strcmp(results[q].name, kept[f].name); ++q )
      ;
    if ( q < result_count && source && init && step && whole )
    {
      results[q].count[5] = inv_statement_for_generate(&input, (const char (*)[64])kept[f].label, kept[f].loop_test, kept[f].do_head, kept[f].last,
                                                       kept[f].cond, kept[f].count, init, step, whole);
      for ( results[q].count[6] = 0, s = 0; s < kept[f].n; ++s )
        results[q].count[6] += step[s] >= 0;
    }
    free(source), free(init), free(step), free(whole);
  }
  free(record), free(mark);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[256];
  (void)status, (void)argument;
  for_loops();
  shapes();
  negations();
  snprintf(text, sizeof(text), "if: %d functions, %d expectations checked, %d failed\n", functions, checked, failures);
  say(text);
  if ( failures || !checked )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  int k;
  on_exit(report, 0);
  dump = argc > 3 && argv[3][0] == 'd';
  read_expectations(argv[2]);
  for ( k = 0; k < expect_count; ++k )
    choose_named |= !strcmp(expects[k].check, "choose") && !strcmp(expects[k].name, "named");
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
