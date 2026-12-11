/* An indexed address's 8-byte push through a register opt_freq loaded with a global's address (the generating direction,
   Phase 12 task 12; lossy_rules.md: the assembler's folded displacement).

   The truth: genblk 004479d4 and codexp 00421c63 themselves.  A child prints each function's code with a marker around
   every codexp call (an action, as test_real_declared_split.c does); the temporary loads' notes ("; A5 <- (temp 2) =
   _vals+0 (Loading)") give the core's TEMP homes (inv_split_calls_homes), a variable's note ends one.  The lines are
   taken as A0's code shows them: the assembler folds a displacement's terms ("0+4(A5,D7.L*8)" assembled
   "4(A5,D7.L*8)").  Two pushes through one indexed address 4 bytes apart (MOVE.L <d+4>(An,Xn...),-(A7) then
   MOVE.L <d>(An,Xn...),-(A7)) are one 8-byte push's halves when one action printed both (inst 0044db64's one call):
   inv_split_calls_emissions must keep them in one emission and inv_codexp_generate must give that emission a
   preimage; in two actions (two arguments, split_calls 00459663) the split must end between them.  The input's
   `@expect halves_wrong <n>` is the most wrong pairs, `@expect halves_checked <n>` the least checked (exit 1 otherwise).
   Usage: test_real_indexed_halves OPTIONS INPUT (synthetic-indexed-halves.i) */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
extern char *__cdecl format_number_ih(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

#define IH_LINES 4000
static char code[IH_LINES][INV_LINE];
static int marking, checked, wrong, wanted_wrong = -1, wanted_checked = -1;
static int unknown_mode;   /* (`@expect halves_unknown any`: one push's halves kept with no homes too, the core's prepass) */
static InvHomes homes;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* codexp: in the capture child, a marker line around the call (an action).  O(the call) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  int r;
  if ( !marking )
    return codexp_real(rule, node);
  lib_fputs("\001codexp\n", asm_output);
  r = codexp_real(rule, node);
  lib_fputs("\001end\n", asm_output);
  return r;
}

/* (a line as A0's code shows it: an operand token's trailing "<a>+<b>" before its "(" (the edit's "+4" after the
   displacement: "0+4(A5,D7.L*8)", "%-_998-8+4(A7)") folded into one number as the assembler evaluates it, spelled as the
   compiler spells numbers (format_number 0048f510): "4(A5,D7.L*8)", "%-_998-4(A7)"; strtol, memrchr.  O(line)) */
static void fold(char *line)
{
  char out[INV_LINE], number[32], *paren, *b_end;
  const char *start, *plus, *a;
  for ( paren = strchr(line, '('); paren; paren = strchr(paren + 1, '(') )
  {
    long va, vb, sum;
    for ( start = paren; start > line && start[-1] != '\t' && start[-1] != ','; --start )
      ;
    if ( !(plus = memrchr(start, '+', (unsigned int)(paren - start))) || (vb = strtol(plus + 1, &b_end, 0), b_end != paren) || b_end == plus + 1 )
      continue;
    for ( a = plus; a > start && strchr("0123456789abcdefABCDEFx", a[-1]); --a )
      ;
    if ( a == plus || (a > start && a[-1] != '-' && a[-1] != '+') )
      continue;
    if ( a > start )
      --a;   /* (its sign) */
    va = strtol(a, 0, 0), sum = va + vb;
    format_number_ih(number, (unsigned int)(sum < 0 ? -sum : sum), 0);
    snprintf(out, sizeof(out), "%.*s%s%s%s", (int)(a - line), line, sum < 0 ? "-" : a > start ? "+" : "", number, paren);
    snprintf(line, INV_LINE, "%s", out);
    paren = strchr(line + (a - line), '(');
  }
}

/* (a push of an indexed address "\tMOVE.L\t<d>(An,Xn...),-(A7)" or of a register's displacement "<d>(An)" (a member
   through a loaded structure pointer, split_calls_loaded_halves): d and the text after it, else 0.  O(line)) */
static int indexed_push(const char *line, long *d, const char **rest)
{
  char *after;
  if ( strncmp(line, "\tMOVE.L\t", 8) || !strstr(line, ",-(A7)") )
    return 0;
  *d = line[8] == '(' ? 0 : strtol(line + 8, &after, 0);
  if ( line[8] == '(' )
    after = (char *)line + 8;   /* ("(An)": displacement 0) */
  if ( (after == line + 8 && line[8] != '(') || after[0] != '(' || after[1] != 'A' || (after[3] != ',' && !(after[3] == ')' && after[2] != '7')) )
    return 0;
  *rest = after;
  return 1;
}
/* (a store of a frame slot "\tMOVE.L\t%-_998<d>(A7),<destination>": d and the destination, else 0.  O(line)) */
static int frame_store(const char *line, long *d, char *destination)
{
  char *after;
  if ( strncmp(line, "\tMOVE.L\t%-_998", 14) )
    return 0;
  *d = strtol(line + 14, &after, 0);
  return after != line + 14 && !strncmp(after, "(A7),", 5) && sscanf(after + 5, "%63[^\n]", destination) == 1;
}
/* (whether b pushes the half 4 bytes below a's through the same indexed address, or stores the half 4 bytes above a's
   frame slot to a's destination plus 4 (an 8-byte assignment's "MOVE.L $r,$l" / "MOVE.L $r:x4,$l:x4").  O(line)) */
static int halves_shape(const char *a, const char *b)
{
  long da, db;
  const char *ra, *rb;
  char ta[64], tb[64], plus[72];
  if ( indexed_push(a, &da, &ra) && indexed_push(b, &db, &rb) && da == db + 4 && !strcmp(ra, rb) )
    return 1;
  if ( !frame_store(a, &da, ta) || !frame_store(b, &db, tb) || db != da + 4 )
    return 0;
  snprintf(plus, sizeof(plus), "4%s", ta);
  return !strcmp(plus, tb);   /* (the destination "(A0)" edited "4(A0)") */
}

/* (a note's homes: a temporary load's TEMP of the symbol, a variable's register note ends it; a frame note
   "; %-_998-8(A7) <- num" (a local's) or "; %+4(A7) <- i" (a parameter's) the frame home.  O(line)) */
static void note(const char *line)
{
  char reg[4], name[64], *end;
  int r, k, offset = 0, entries[8];
  if ( !strncmp(line, "\t\t\t\t; %", 7) )
  {
    long at = !strncmp(line + 7, "-_998", 5) ? strtol(line + 12, &end, 0) : strtol(line + 7, &end, 0);
    if ( !strncmp(end, "(A7) <- ", 8) && sscanf(end + 8, "%63s", name) == 1 && inv_ccm_symbol_text_entries(name, entries, 8) > 0 )
      inv_repl_auto_homes_note(&homes, 3, (int)at, entries[0]);
    return;
  }
  if ( sscanf(line, "\t\t\t\t; %3[DA0-7] <- (temp %d) = _%63[^+ ]+%d", reg, &k, name, &offset) == 4 )
  {
    InvTree t;
    r = (reg[0] == 'A') * 8 + reg[1] - '0';
    t.count = 0;
    if ( inv_ccm_symbol_text_entries(name, entries, 8) > 0 && (t.root = inv_inst_tree_add(&t, 12, 4, entries[0], -1, -1)) >= 0 )
      t.node[t.root].value2 = offset, inv_repl_auto_homes_temporary(&homes, r, &t);
  }
  else if ( sscanf(line, "\t\t\t\t; %3[DA0-7] <- %63s", reg, name) == 2 )
  {
    r = (reg[0] == 'A') * 8 + reg[1] - '0';
    homes.temp[r] = 0;
    if ( inv_ccm_symbol_text_entries(name, entries, 8) > 0 )
      homes.reg[r] = entries[0];   /* (a variable's register: its home, as the core's HOME rows give it) */
  }
  else if ( sscanf(line, "\t\t\t\t; dead <- %63s", name) == 1 && inv_ccm_symbol_text_entries(name, entries, 8) > 0 )
    for ( r = 0; r < 16; ++r )
      if ( homes.reg[r] == entries[0] )
        homes.reg[r] = 0;   /* (its binding's end) */
}

/* (the emission ends of the lines: one at `cut` wanted (two arguments) or none (one push's halves).  O(the split)) */
static int split_ends_at(char (*lines)[INV_LINE], int n, int cut, const InvHomes *known)
{
  int ends[64], roles[64], c, j;
  inv_split_calls_homes = known;
  c = inv_split_calls_emissions(lines, n, 0, 0, ends, roles, 64);
  inv_split_calls_homes = 0;
  for ( j = 0; j < c && ends[j] != cut; ++j )
    ;
  return j < c;
}

/* (a wrong pair said with its lines.  O(lines)) */
static void wrong_pair(const char *why, char (*lines)[INV_LINE], int n)
{
  int j;
  ++wrong, say("WRONG HALVES: "), say(why), say("\n");
  for ( j = 0; j < n; ++j )
    say("    "), say(lines[j]);
}

/* the function's actions, each pair of halves' shape checked: in one action one emission with a preimage, in two
   consecutive actions two emissions.  O(lines + pairs x the split and the generation) */
static void check(int n)
{
  static char lines[64][INV_LINE], gen[64][INV_LINE], single[INV_LINE];
  static InvGenTree trees[INV_GEN_TREES];
  int k, open = -1, m = 0, previous = 0, j;
  inv_repl_auto_homes_clear(&homes);
  for ( k = 0; k < n; ++k )
  {
    if ( code[k][0] == 1 )
    {
      if ( code[k][1] == 'c' )
        open = k + 1, m = 0;
      else if ( open >= 0 )
      {
        for ( j = 0; j + 1 < m; ++j )
          if ( halves_shape(lines[j], lines[j + 1]) )
          {
            InvGenState state;
            int g, total, q;
            ++checked;
            if ( split_ends_at(lines, m, j + 1, &homes) )
              wrong_pair("one push's halves split", lines, m);
            if ( unknown_mode && split_ends_at(lines, m, j + 1, 0) )
              wrong_pair("one push's halves split with no homes (the core's prepass: eight_byte_register_object unknown)", lines, m);
            for ( q = 0; q < m; ++q )
              snprintf(gen[q], INV_LINE, "%.*s", (int)strcspn(lines[q], "\n"), lines[q]), inv_lines_register_placeholders(gen[q]);
            memset(&state, 0, sizeof(state));
            state.known = 1, state.blocked = 1u << 15, state.wanted = -1;
            if ( !(g = inv_codexp_generate(gen, m, -1, &state, trees, INV_GEN_TREES, &total)) )
              wrong_pair("one push's halves without a preimage", lines, m);
          }
        if ( previous && m == 1 && halves_shape(single, lines[0]) )
        {
          char pair[2][INV_LINE];
          snprintf(pair[0], INV_LINE, "%s", single), snprintf(pair[1], INV_LINE, "%s", lines[0]);
          ++checked;
          if ( !split_ends_at(pair, 2, 1, &homes) )
            wrong_pair("two arguments joined", pair, 2);
        }
        previous = m == 1;
        if ( previous )
          snprintf(single, INV_LINE, "%s", lines[0]);
        open = -1;
      }
      continue;
    }
    if ( code[k][0] == '\t' && code[k][1] == '\t' )
      note(code[k]);
    else if ( open >= 0 && code[k][0] == '\t' && code[k][1] != '.' && strncmp(code[k], "\tSECTION", 8) && strncmp(code[k], "\tDC.", 4) && m < 64 )
      inv_lines_register_names(code[k]), fold(code[k]), snprintf(lines[m++], INV_LINE, "%s", code[k]);
    else if ( open < 0 && code[k][0] != '\n' && !(code[k][0] == '_' && code[k][1] == '8') && code[k][0] != '\t' )
      previous = 0;   /* (a label or a section between the actions) */
  }
}

/* genblk: the code with its markers from a child's run, then the real run.  O(the function) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("indexed-halves.s");
  int pid = fork(), status = -1, n = 0;
  FILE *in;
  if ( pid == 0 )
  {
    inv_inst_child_begin();
    marking = 1;
    asm_output = lib_fopen(path, "w");
    genblk_real(first_block);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  in = status == 0 ? lib_fopen(path, "r") : 0;
  while ( in && n < IH_LINES && lib_fgets(code[n], INV_LINE, in) )
    ++n;
  if ( in )
    lib_fclose(in);
  if ( n )
    check(n);
  return genblk_real(first_block);
}

/* (the input's `@expect halves_wrong <n>` and `@expect halves_checked <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect halves_wrong ")) )
      wanted_wrong = (int)strtol(at + 21, 0, 10);
    else if ( (at = strstr(line, "@expect halves_checked ")) )
      wanted_checked = (int)strtol(at + 23, 0, 10);
    else if ( strstr(line, "@expect halves_unknown any") )
      unknown_mode = 1;
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[160];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "indexed halves: %d pairs checked, %d wrong\n", checked, wrong);
  say(text);
  if ( (wanted_wrong >= 0 && wrong > wanted_wrong) || (wanted_checked >= 0 && checked < wanted_checked) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  on_exit(report, 0);
  read_expectations(argv[2]);
  compile[0] = "cc68000", compile[1] = argv[1], compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
