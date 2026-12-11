/* inv_genblk_generate_home_notes on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: genblk 004479d4 itself.  A child prints each function's code with genblk's comments (as
   test_real_block_entry.c does); the home notes "; Rn <- var" (action kind 10, class 1: genblk at 520-532, whose
   backend_invalidate_register_mask drops the register's reuse entries) are the truth, each before the statement it
   belongs to.  From the code alone (the comments dropped, as the decompiler has SDS debug records's code): the statements (a
   statement label "_8<octal>" starts one), their flow (inv_lines_statement_flow), the registers live at each
   (inv_lines_statement_lives), and the variables' registers (SDS debug records's register records: here the notes' registers);
   the notes inv_genblk_generate_home_notes gives each statement from the registers live there and not at the one
   before that a variable's binding holds there (the core's owners webs; here the truth's: opt_freq's temporaries by
   genblk's "(temp N)" comments, variable_registers).  The input's `@expect home_notes <n>`: at least n notes found, and a note it gives where genblk printed none
   is wrong (exit 1).  `@expect kept_jumps <n>`: at least n statements a lone jump after a conditional branch over it
   (opt_fold's unfolded jump, inv_opt_fold_generate_kept_jump) gives a statement of no code.
   Usage: test_real_home_notes OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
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

#define HN_LINES 20000
#define HN_STATEMENTS 4096
static char raw[HN_LINES][INV_LINE], code[HN_LINES][INV_LINE], labels[HN_STATEMENTS][64];
static int first[HN_STATEMENTS + 1], successors[2 * HN_STATEMENTS];
static unsigned int live[HN_STATEMENTS], def[HN_STATEMENTS], truth[HN_STATEMENTS], variables[HN_STATEMENTS], line_temporary[HN_LINES];
static int functions, notes_truth, notes_found, wrong, wanted = -1, kept_jumps, wanted_kept = -1;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* a register's number from its name ("D0".."D7", "A0".."A7"), -1 another.  O(1) */
static int register_number(const char *name)
{
  if ( (name[0] == 'D' || name[0] == 'A') && name[1] >= '0' && name[1] <= '7' && !(name[2] >= '0' && name[2] <= '9') )
    return (name[0] == 'A' ? 8 : 0) + name[1] - '0';
  return -1;
}

/* the function's code into statements (a label at a line's start opens one when the open one has code: a statement
   label "_8<octal>", or an internal one, the statement's label then; an instruction after it on the same line the
   statement's first), the notes "; Rn <- var" into truth[] of the statement of the next instruction (genblk prints a
   life's note before or after the statement's label); the notes' registers the homes.  O(lines) */
static int split(int n, InvHomes *homes)
{
  int k, s = -1, m = 0;
  unsigned int pending = 0, temporary = 0;
  for ( k = 0; k < n; ++k )
  {
    char *note = strstr(raw[k], "; "), *arrow, *at;
    int r;
    if ( note && (arrow = strstr(note, " <- ")) && arrow - note == 4 && (r = register_number(note + 2)) >= 0 )
    {
      if ( strstr(arrow, "(temp ") )
        temporary |= 1u << r;   /* (opt_freq's load, the next line: no variable's binding) */
      else
      {
        /* (the variable's entry, as the core's HOME rows give it: its name after the arrow) */
        char name[64];
        int e[8];
        snprintf(name, sizeof(name), "%.*s", (int)strcspn(arrow + 4, " \t\n"), arrow + 4);
        pending |= 1u << r, homes->reg[r] = inv_ccm_symbol_text_entries(name, e, 8) > 0 ? e[0] : 1;
      }
      continue;
    }
    if ( raw[k][strspn(raw[k], "\t ?")] == ';' )
      continue;   /* (another comment: "; dead <- var", a statement's text) */
    if ( raw[k][0] == '_' )
    {
      int length = (int)strcspn(raw[k], "\t\n");
      if ( (s < 0 || first[s] < m) && s + 1 < HN_STATEMENTS )
        first[++s] = m, labels[s][0] = 0, truth[s] = 0;
      if ( raw[k][1] != '8' )
        snprintf(labels[s], 64, "%.*s", length, raw[k]);
      memmove(raw[k], raw[k] + length, strlen(raw[k] + length) + 1);
    }
    if ( s >= 0 && raw[k][0] == '\t' && raw[k][1] != ';' && raw[k][1] != '.' && m < HN_LINES )
    {
      snprintf(code[m], INV_LINE, "%s", raw[k]);
      if ( (at = strstr(code[m], "\t;")) )
        strcpy(at, "\n");   /* (a line's comment: "; return") */
      line_temporary[m] = temporary, temporary = 0;
      ++m, truth[s] |= pending, pending = 0;
    }
  }
  first[s + 1] = m;
  return s + 1;
}

/* the registers a variable's binding holds at each statement (the truth's: a register the statement touches whose
   first touching line neither loads it as opt_freq's temporary nor reads it holding one, along the lines in order).
   O(lines) */
static void variable_registers(int statements)
{
  unsigned int holds = 0, rd, wr, rp, wp;
  int s, q, load, call;
  for ( s = 0; s < statements; ++s )
  {
    unsigned int seen = 0;
    variables[s] = 0;
    for ( q = first[s]; q < first[s + 1]; ++q )
    {
      if ( inv_split_calls_line_registers(code[q], &rd, &wr, &rp, &wp, &load, &call) < 0 )
        continue;
      variables[s] |= ((rd & ~holds) | (wr & ~rd & ~line_temporary[q])) & ~seen;
      seen |= rd | wr, holds = (holds & ~wr) | (line_temporary[q] & wr);
    }
  }
}

/* genblk: the code from a child's run, its notes against the ones the lives give.  O(the function) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("home-notes.s");
  int pid = fork(), status = -1, n = 0, statements, s;
  static InvHomes homes;
  FILE *in;
  if ( pid == 0 )
  {
    inv_inst_child_begin();
    asm_output = lib_fopen(path, "w");
    genblk_real(first_block);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  in = lib_fopen(path, "r");
  while ( in && n < HN_LINES && lib_fgets(raw[n], INV_LINE, in) )
    inv_lines_register_names(raw[n++]);
  if ( in )
    lib_fclose(in);
  memset(&homes, 0, sizeof(homes));
  statements = split(n, &homes);
  variable_registers(statements);
  ++functions;
  if ( statements > 0 && inv_lines_statement_flow(code, first, statements, (const char (*)[64])labels, successors) >= 0
       && inv_lines_statement_lives(code, first, statements, successors, live, def) >= 0 )
    for ( s = 0; s < statements; ++s )
    {
      unsigned int noted = inv_genblk_generate_home_notes(s > 0 ? live[s - 1] : 0, live[s], variables[s], &homes);
      static InvTree kept;
      /* (opt_fold's unfolded jump: its block's statement of no code, `@expect kept_jumps <n>`) */
      kept_jumps += inv_opt_fold_generate_kept_jump(successors, (const char (*)[64])labels, statements, s, live[s], &homes, &kept);
      if ( getenv("HN_STATEMENTS") )
      {
        /* (diagnostics: each statement's label, notes, lives and code) */
        char text[160];
        int g;
        snprintf(text, sizeof(text), "S%d %s notes %x live %x variables %x noted %x\n", s, labels[s], truth[s], live[s], variables[s], noted), say(text);
        for ( g = first[s]; g < first[s + 1]; ++g )
          say("    "), say(code[g]);
      }
      notes_truth += __builtin_popcount(truth[s]), notes_found += __builtin_popcount(noted & truth[s]);
      if ( noted & ~truth[s] )
      {
        char text[200];
        ++wrong;
        snprintf(text, sizeof(text), "WRONG HOME NOTE: statement %d registers %x noted, genblk's %x\n", s, noted, truth[s]);
        say(text);
      }
    }
  return genblk_real(first_block);
}

/* (the input's `@expect home_notes <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect home_notes ")) )
      wanted = (int)strtol(at + 19, 0, 10);
    else if ( (at = strstr(line, "@expect kept_jumps ")) )
      wanted_kept = (int)strtol(at + 19, 0, 10);
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[200];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "home notes: %d functions, %d notes, %d found, %d wrong; unfolded jumps' statements %d\n", functions, notes_truth,
           notes_found, wrong, kept_jumps);
  say(text);
  if ( wrong || (wanted >= 0 && notes_found < wanted) || (wanted_kept >= 0 && kept_jumps < wanted_kept) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  read_expectations(argv[2]);
  on_exit(report, 0);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
