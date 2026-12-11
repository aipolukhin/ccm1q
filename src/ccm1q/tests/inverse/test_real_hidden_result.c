/* inv_codexp_generate's preimages of a call's emission run through codexp 00421c63 itself (the generating direction,
   Phase 12 task 12).

   The truth: the forward.  At each statement's codexp call (no wanted rule) a child prints the statement's lines; the
   wrapper splits them as the core does (inv_split_calls_emissions), generates each emission with a call
   (inv_codexp_generate, the registers as the stream's placeholders) and runs codexp on each preimage (inv_gen_to_tree,
   inv_inst_tree_nodes) in a child whose report_diagnostic hook (DAT_004b58e0) ends it: a preimage the forward stops with
   a message (crunch 00421eaf "bad non-register return": a bare call whose result is in memory; inst 0044db64 "coding":
   no rule, e.g. an assignment of a call's result in memory typed otherwise) is refused.  The core takes an emission's
   first preimage the printer prints, so the first must be taken.  The input's `@expect hidden_refused <n>` is the most
   refused preimages, `@expect hidden_first_refused <n>` the most emissions whose first preimage is refused (exit 1 above
   either), `@expect hidden_generated <n>` the least call emissions with a preimage the forward takes (exit 1 below it),
   `@expect hidden_kind_wrong <n>` the most statements whose last emission's first taken preimage, an assignment, has
   another type than the truth's root (codexp's own node as a tree, inv_inst_tree_of_node with exact types).  A
   preimage with no tree of kinds is not run and not counted; an emission with none taken is said (NONE TAKEN).
   `@expect frame_shifts <n>`: the statement's own tree run again from an allocation 8 bytes down (a statement's frame
   start the core's ADVANCE does not know, allocate_frame_slot 00434378's) writes lines differing from the code's only
   in the temporaries' offsets, one shift throughout (inv_allocate_frame_slot_shift); at least n statements with such a
   difference, none other (exit 1).
   Usage: test_real_hidden_result OPTIONS INPUT (synthetic-hidden-result.i); HR_DEBUG=1 says each run tree's kinds */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int registers_taken_hr __asm__("DAT_004bdc24");
extern int allocation_size_hr __asm__("DAT_004bdc20");
extern int (__cdecl *message_hook_hr)(int) __asm__("DAT_004b58e0");
extern char message_text_hr[] __asm__("DAT_004beaa0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
int on_exit(void (*function)(int, void *), void *argument);
unsigned int alarm(unsigned int seconds);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);
char *getenv(const char *name);

#define HR_LINES 128
#define HR_REFUSED 3
static int emissions, generated, refused, first_refused, kind_wrong, wanted_refused = -1, wanted_first = -1, wanted_generated = -1, wanted_kind = -1;
static int shifted, unshifted, wanted_shifts = -1;   /* (`@expect frame_shifts <n>`) */
static int last_kind;   /* (the root kind of the last tree forward_takes ran) */

static void say(const char *s)
{
  write(2, s, strlen(s));
}

static void say(const char *s);
/* (the child's message, its text said: report_diagnostic's hook ends the run.  O(the text)) */
static int __cdecl stop_at_message(int flags)
{
  (void)flags;
  say("  message: "), say(message_text_hr[0] && message_text_hr[0] < 32 ? message_text_hr + 1 : message_text_hr), say("\n");
  _exit(HR_REFUSED);
  return 0;
}

/* codexp on one preimage in a child: 1 the forward took it, 0 it stopped with a message (or failed), -1 no run (no
   tree of kinds).  O(the run) */
static int forward_takes(const InvGenTree *g)
{
  static InvTree t;
  InvNode *node;
  int pid, status = -1;
  t.count = 0;
  if ( (t.root = inv_gen_to_tree(g, g->root, &t)) < 0 || !(node = inv_inst_tree_nodes(&t)) )
    return -1;   /* (no tree of kinds: no run, not counted) */
  last_kind = t.node[t.root].kind;
  if ( getenv("HR_DEBUG") )
  {
    static char row[1200];
    inv_inst_tree_text(&t, t.root, row, sizeof(row)), say("  kinds "), say(row), say("\n");
  }
  if ( (pid = fork()) == 0 )
  {
    alarm(5);
    message_hook_hr = stop_at_message;
    asm_output = lib_fopen(inv_inst_scratch_path("hidden-run.s"), "w");
    codexp_real(0, node);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  return !((status & 0x7f) == 0 && (status >> 8 & 0xff) == HR_REFUSED);
}

/* (a code line of a run's text, its registers named: a tab, no directive, note, section switch or DC, no literal's data
   (between a SECTION other than code and the next).  1 a line in *line.  O(the line)) */
static int code_line(char *line, int *data)
{
  if ( !strncmp(line, "\tSECTION\t", 9) )
    return *data = strncmp(line + 9, "code", 4) != 0, 0;
  if ( *data || line[0] != '\t' || line[1] == '.' || line[1] == ';' || !strncmp(line, "\tDC.", 4) )
    return 0;
  line[strcspn(line, "\n")] = 0, inv_lines_register_names(line);
  return 1;
}

/* the statement's own tree (codexp's node) run in a child from an allocation 8 bytes down: 1 when its lines differ from
   the code's (want, n lines) only by one shift of the frame offsets (inv_allocate_frame_slot_shift), 0 when alike,
   -1 otherwise.  O(the run and its lines) */
static int frame_shift_run(void *rule, InvNode *node, char (*want)[INV_LINE], int n)
{
  static char got[INV_LINE + 8];
  FILE *f;
  int pid, status = -1, q = 0, shift = 0, k, data = 0, differ = 0;
  if ( (pid = fork()) == 0 )
  {
    inv_inst_child_begin();
    allocation_size_hr -= 8;
    asm_output = lib_fopen(inv_inst_scratch_path("frame-shift.s"), "w");
    codexp_real(rule, node);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  if ( status != 0 || !(f = lib_fopen(inv_inst_scratch_path("frame-shift.s"), "r")) )
    return -1;
  while ( lib_fgets(got, INV_LINE, f) )
  {
    if ( !code_line(got, &data) )
      continue;
    if ( q >= n )
      differ = -1;
    else if ( strcmp(got, want[q]) )
    {
      if ( (k = inv_allocate_frame_slot_shift(got, want[q])) && (!shift || k == shift) )
        shift = k, differ = differ < 0 ? -1 : 1;
      else
        differ = -1;
      if ( differ < 0 && getenv("HR_DEBUG") )
        say("  SHIFT? got ["), say(got), say("] want ["), say(want[q]), say("]\n");
    }
    ++q;
  }
  lib_fclose(f);
  return q == n ? differ : -1;
}

/* codexp: the statement's lines from a child's run, each call emission's preimages through the forward, then the real
   call.  O(the emissions x the preimages x a run) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  static char raw[HR_LINES][INV_LINE], code[HR_LINES][INV_LINE];
  static InvGenTree trees[INV_GEN_TREES];
  const char *path = inv_inst_scratch_path("hidden-result.s");
  int pid, status = -1, n = 0, k, e, count, from, total, g, q, taken, first, run;
  int ends[HR_LINES], roles[HR_LINES];
  FILE *f;
  static InvTree truth;
  int root = -1, reason = 0, exact = inv_inst_tree_of_node_exact_types;
  if ( rule )
    return codexp_real(rule, node);
  truth.count = 0, truth.root = -1;
  inv_inst_tree_of_node_exact_types = 1;
  if ( inv_inst_tree_of_node(node, &truth, &root, &reason) )
    truth.root = root;
  inv_inst_tree_of_node_exact_types = exact;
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
  while ( f && n < HR_LINES && lib_fgets(raw[n], INV_LINE, f) )
    if ( raw[n][0] == '\t' && raw[n][1] != '.' && raw[n][1] != ';' && strncmp(raw[n], "\tSECTION", 8) )
      raw[n][strcspn(raw[n], "\n")] = 0, inv_lines_register_names(raw[n]), ++n;
  if ( f )
    lib_fclose(f);
  count = n ? inv_split_calls_emissions(raw, n, 0, 0, ends, roles, HR_LINES) : 0;
  for ( e = 0, from = 0; e < count; from = ends[e++] )
  {
    InvGenState state;
    int calls = 0, m = 0;
    for ( k = from; k < ends[e]; ++k )
      calls += !strncmp(raw[k], "\tBSR\t", 5) || !strncmp(raw[k], "\tJSR\t", 5);
    if ( !calls )
      continue;
    for ( k = from; k < ends[e]; ++k )
      snprintf(code[m], INV_LINE, "%s", raw[k]), inv_lines_register_placeholders(code[m++]);
    memset(&state, 0, sizeof(state));
    state.known = 1, state.blocked = (unsigned int)registers_taken_hr | 1u << 15, state.wanted = -1;
    g = inv_codexp_generate(code, m, -1, &state, trees, INV_GEN_TREES, &total);
    for ( q = taken = 0, first = -1; q < g; ++q )
      if ( (run = forward_takes(&trees[q])) > 0 )
        taken += first < 0 ? (first = q, 1) : 1;
      else if ( !run )
      {
        first_refused += first < 0;
        first = q;
        static char row[1200];
        ++refused, say("REFUSED: ");
        inv_gen_tree_text(&trees[q], trees[q].root, row, sizeof(row)), say(row), say("\n");
      }
    ++emissions, generated += taken > 0;
    if ( !taken )
    {
      say("NONE TAKEN:\n");
      for ( k = 0; k < m; ++k )
        say("   "), say(code[k]), say("\n");
    }
    if ( taken && e + 1 == count && truth.root >= 0 && truth.node[truth.root].opcode == OP_ASSIGN && trees[first].node[trees[first].root].opcode == 51 )
    {
      /* (the assignment of the call's value: the first taken preimage of the statement's last emission typed as the
         truth's root) */
      forward_takes(&trees[first]);
      if ( inv_inst_kind_signature(last_kind) != inv_inst_kind_signature(truth.node[truth.root].kind) )
      {
        char row[160];
        snprintf(row, sizeof(row), "WRONG KIND: the assignment %x, the truth's %x\n", (unsigned int)last_kind, (unsigned int)truth.node[truth.root].kind);
        ++kind_wrong, say(row);
      }
    }
  }
  if ( wanted_shifts >= 0 && n )
  {
    /* (the code's own lines, data aside, against the shifted run's) */
    static char code_only[HR_LINES][INV_LINE];
    int m = 0, data = 0, d;
    for ( k = 0; k < n; ++k )
      if ( snprintf(code_only[m], INV_LINE, "%s", raw[k]), code_line(code_only[m], &data) )
        ++m;
    d = frame_shift_run(rule, node, code_only, m);
    shifted += d > 0, unshifted += d < 0;
  }
  return codexp_real(rule, node);
}

/* (the input's `@expect hidden_refused <n>`, `@expect hidden_first_refused <n>`, `@expect hidden_generated <n>`.
   O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect hidden_refused ")) )
      wanted_refused = (int)strtol(at + 23, 0, 10);
    else if ( (at = strstr(line, "@expect hidden_first_refused ")) )
      wanted_first = (int)strtol(at + 29, 0, 10);
    else if ( (at = strstr(line, "@expect hidden_kind_wrong ")) )
      wanted_kind = (int)strtol(at + 26, 0, 10);
    else if ( (at = strstr(line, "@expect hidden_generated ")) )
      wanted_generated = (int)strtol(at + 25, 0, 10);
    else if ( (at = strstr(line, "@expect frame_shifts ")) )
      wanted_shifts = (int)strtol(at + 21, 0, 10);
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[256];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "call emissions: %d, %d with a preimage codexp takes; %d preimages refused with a message, %d of them an emission's first; %d assignments typed otherwise; frame shifts %d, %d otherwise\n",
           emissions, generated, refused, first_refused, kind_wrong, shifted, unshifted);
  say(row);
  if ( (wanted_refused >= 0 && refused > wanted_refused) || (wanted_first >= 0 && first_refused > wanted_first)
       || (wanted_generated >= 0 && generated < wanted_generated) || (wanted_kind >= 0 && kind_wrong > wanted_kind)
       || (wanted_shifts >= 0 && (shifted < wanted_shifts || unshifted)) )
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
