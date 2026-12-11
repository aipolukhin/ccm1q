/* inv_codexp_generate on the codexp calls that read a register the reuse list tracks (the generating direction, Phase 12
   task 12).

   The truth: codexp 00421c63 itself.  At each call the wrapper reads the compiler's reuse list
   (inv_codexp_read_reuse_list), a child prints the call's lines (the code with its registers' names), and the parent
   keeps the reused values of the registers the lines read before writing them, as the core does.  find_reused_register
   00484db6 claims such a register (busy for the expression: inv_find_reused_register_claimed), so the generation
   starts with it busy; the lines must have a preimage.  The input's `@expect reused_generated <n>` is the least number
   of such calls with one, `@expect reused_resolved <n>` of such calls with a preimage reading the reused registers'
   values in their places, `@expect reused_root <opcode>`: some such call with a preimage of that root (crunch's split of
   a compound assignment whose left is reused, inv_crunch_split_compound_fold), `@expect reused_register <r> <q>`: some
   call reads register r, the list's value of it register q read (inv_codexp_read_reuse_list: a register's first entry, the one load's reuse_register_matches 00485536
   compares), `@expect reused_calls <n>`: at least n calls read a reused register (a helper's call its operand's:
   split_calls_helper_operand), `@expect reused_destinations <n>`: at least n calls assign a reused register again and
   no preimage assigns to the value it held (crunch_destination_unreused) (exit 1 otherwise).  A drop region's lines (.++ ... .+-, crunch's spills) are not read:
   the final code the core reads has none.
   Usage: test_real_reuse_busy OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int registers_taken_rb __asm__("DAT_004bdc24");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);
char *getenv(const char *name);

#define RB_LINES 64
static int reused_calls, reused_generated, wanted_generated = -1, reused_resolved, wanted_resolved = -1;
static int wanted_register = -1, wanted_value = -1, register_values;   /* (`@expect reused_register <r> <register>`) */
static int wanted_root = -1, roots_found;   /* (`@expect reused_root <opcode>`) */
static int wanted_calls = -1;   /* (`@expect reused_calls <n>`: codexp calls reading a reused register, a helper's operand too) */
static int wanted_destinations = -1, destination_calls, destination_wrong;   /* (`@expect reused_destinations <n>`) */

/* (an assignment (51) below i whose destination is v's tree: 1.  O(nodes x v's nodes)) */
static int assigns_value(const InvGenTree *t, int i, const InvGenTree *v)
{
  if ( i < 0 )
    return 0;
  if ( t->node[i].opcode == 51 && t->node[i].left >= 0 && inv_gen_same(t, t->node[i].left, v, v->root, 1) )
    return 1;
  return assigns_value(t, t->node[i].left, v) || assigns_value(t, t->node[i].right, v);
}

/* (a register leaf of the mask in the subtree: 1.  O(nodes)) */
static int reads_registers(const InvGenTree *t, int i, unsigned int mask)
{
  if ( i < 0 )
    return 0;
  if ( t->node[i].opcode == 10 && t->node[i].value >= 0 && t->node[i].value < 16 && (mask >> t->node[i].value & 1) )
    return 1;
  return reads_registers(t, t->node[i].left, mask) || reads_registers(t, t->node[i].right, mask);
}

static void say(const char *s)
{
  write(2, s, strlen(s));
}

/* codexp: the lines of a child's run, generated with the reused registers busy, then the real call.  O(the call's
   lines x the generation's cost) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  static char raw[RB_LINES][INV_LINE], code[RB_LINES][INV_LINE];
  static InvGenTree trees[INV_GEN_TREES];
  const char *path = inv_inst_scratch_path("reuse-busy.s");
  unsigned int read, written, parts, wparts, incoming = 0, done = 0;
  int pid, status = -1, n = 0, m = 0, k, r, load, call, total, g, reused = 0, dropping = 0;
  FILE *f;
  inv_codexp_read_reuse_list();
  if ( (pid = fork()) == 0 )
  {
    inv_inst_child_begin();
    asm_output = lib_fopen(path, "w");
    codexp_real(rule, node);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  f = status == 0 ? lib_fopen(path, "r") : 0;
  while ( f && n < RB_LINES && lib_fgets(raw[n], INV_LINE, f) )
    if ( !strncmp(raw[n], ".++", 3) || !strncmp(raw[n], ".+-", 3) )
      dropping = raw[n][2] == '+';   /* (begin_drop_region 00466670's region: crunch's spill the final code drops, as
                                        the core's lines have it) */
    else if ( raw[n][0] == '\t' && raw[n][1] != '.' && raw[n][1] != ';' && !dropping )
      inv_lines_register_names(raw[n]), ++n;
  if ( f )
    lib_fclose(f);
  for ( k = 0; k < n; ++k )
  {
    snprintf(code[m], INV_LINE, "%.*s", (int)strcspn(raw[k], "\n"), raw[k]);
    if ( inv_split_calls_line_registers(code[m], &read, &written, &parts, &wparts, &load, &call) >= 0 )
      incoming |= read & ~done, done |= written;
    inv_lines_register_placeholders(code[m++]);
  }
  unsigned int reused_mask = 0;
  for ( r = 0; r < 24; ++r )
    if ( r >= 16 || !(incoming >> r & 1) )
      inv_codexp_cached_set[r] = 0;
    else
      reused |= inv_codexp_cached_set[r], reused_mask |= inv_codexp_cached_set[r] ? 1u << r : 0;
  if ( m && reused && getenv("RB_DUMP") )
  {
    /* (diagnostics: the reused registers' values the lines read) */
    static char row[700];
    for ( r = 0; r < 16; ++r )
      if ( inv_codexp_cached_set[r] )
      {
        int at = snprintf(row, sizeof(row), "REUSED %d ", r);
        inv_inst_tree_text(&inv_codexp_cached[r], inv_codexp_cached[r].root, row + at, sizeof(row) - (unsigned int)at - 2);
        say(row), say("\n");
      }
  }
  if ( m && reused )
  {
    InvGenState state;
    memset(&state, 0, sizeof(state));
    state.known = 1, state.blocked = (unsigned int)registers_taken_rb | 1u << 15, state.wanted = -1;
    state.busy = inv_find_reused_register_claimed();
    inv_gen_reuse = 1;
    g = inv_codexp_generate(code, m, rule ? ((const InvRule *)rule)->opcode_aux_06 : -1, &state, trees, INV_GEN_TREES, &total);
    inv_gen_reuse = 0;
    ++reused_calls, reused_generated += g > 0;
    for ( k = 0; k < g && reads_registers(&trees[k], trees[k].root, reused_mask); ++k )
      ;
    reused_resolved += k < g;   /* (a preimage with the reused registers' values in their places) */
    if ( wanted_destinations >= 0 )
    {
      /* (`@expect reused_destinations`: a reused register the lines assign again, its value no preimage's assignment
         destination: crunch_node_operands 004250d5 crunches an assignment's left with request flag 16, find_reused_register
         00484db6 no search) */
      unsigned int rewritten = 0;
      int j, hit = 0;
      for ( j = 0; j < m; ++j )
        if ( inv_split_calls_line_registers(code[j], &read, &written, &parts, &wparts, &load, &call) >= 0 )
          rewritten |= written & reused_mask;
      for ( r = 0; r < 16 && !hit; ++r )
        if ( rewritten >> r & 1 )
        {
          InvGenTree v;
          if ( inv_gen_reused_value(r, 0, &v) < 0 )
            continue;
          ++destination_calls;
          for ( k = 0; k < g; ++k )
            if ( assigns_value(&trees[k], trees[k].root, &v) )
            {
              ++destination_wrong, hit = 1, say("WRONG REUSED DESTINATION: a preimage assigns to the value a reused register held\n");
              break;
            }
        }
    }
    for ( k = 0; wanted_root >= 0 && k < g; ++k )
      if ( trees[k].root >= 0 && trees[k].node[trees[k].root].opcode == wanted_root )
      {
        ++roots_found;
        break;
      }
    if ( wanted_register >= 0 && wanted_register < 16 && (reused_mask >> wanted_register & 1) )
    {
      const InvTree *v = &inv_codexp_cached[wanted_register];
      register_values += v->root >= 0 && v->node[v->root].opcode == 10 && v->node[v->root].value == wanted_value;
    }
    if ( !g )
    {
      say("NO PREIMAGE with a reused register:\n");
      for ( k = 0; k < m; ++k )
        say("   "), say(code[k]), say("\n");
    }
  }
  memset(inv_codexp_cached_set, 0, sizeof(inv_codexp_cached_set));
  return codexp_real(rule, node);
}

/* (the input's `@expect reused_generated <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect reused_generated ")) )
      wanted_generated = (int)strtol(at + 25, 0, 10);
    else if ( (at = strstr(line, "@expect reused_resolved ")) )
      wanted_resolved = (int)strtol(at + 24, 0, 10);
    else if ( (at = strstr(line, "@expect reused_root ")) )
      wanted_root = (int)strtol(at + 20, 0, 10);
    else if ( (at = strstr(line, "@expect reused_calls ")) )
      wanted_calls = (int)strtol(at + 21, 0, 10);
    else if ( (at = strstr(line, "@expect reused_destinations ")) )
      wanted_destinations = (int)strtol(at + 29, 0, 10);
    else if ( (at = strstr(line, "@expect reused_register ")) )
    {
      char *end;
      wanted_register = (int)strtol(at + 24, &end, 10), wanted_value = (int)strtol(end, 0, 10);
    }
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[200];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "reused registers: %d codexp calls read one, %d with a preimage, %d with one reading their values\n", reused_calls,
           reused_generated, reused_resolved);
  say(row);
  if ( wanted_register >= 0 )
    snprintf(row, sizeof(row), "register %d read as register %d's value: %d calls\n", wanted_register, wanted_value, register_values), say(row);
  if ( wanted_root >= 0 )
    snprintf(row, sizeof(row), "a preimage's root opcode %d: %d calls\n", wanted_root, roots_found), say(row);
  if ( (wanted_generated >= 0 && reused_generated < wanted_generated) || (wanted_resolved >= 0 && reused_resolved < wanted_resolved)
       || (wanted_register >= 0 && !register_values) || (wanted_root >= 0 && !roots_found) || (wanted_calls >= 0 && reused_calls < wanted_calls)
       || (wanted_destinations >= 0 && (destination_calls < wanted_destinations || destination_wrong)) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place.  O(the compilation) */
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
