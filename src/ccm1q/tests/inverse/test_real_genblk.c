/* inv_genblk on the real functions of a compilation.

   The compiler is linked with genblk and codexp wrapped.  For each genblk call a child
   of the compiler, as it is at that moment, prints the function's code into a scratch
   file with a marker line around every codexp call (the forward segmentation); the
   parent reads it, gives the lines without the markers to inv_genblk, compares the
   segmentation found with the markers', and then runs the real genblk.  Usage:
   test_real_genblk OPTIONS INPUT [d] (d: print each function's captured text). */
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
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);
int on_exit(void (*function)(int, void *), void *argument);
char *getenv(const char *name);

static int marking;          /* in the capture child: codexp calls marked */
static int dump;             /* print the captured text */
static int functions, captured;

static void say(const char *text)
{
  int n = 0;
  while ( text[n] )
    ++n;
  write(2, text, n);
}

int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  int r;
  if ( !marking )
    return codexp_real(rule, node);
  lib_fputs(rule ? "\001codexp rule\n" : "\001codexp\n", asm_output);
  r = codexp_real(rule, node);
  lib_fputs("\001end\n", asm_output);
  return r;
}

#define GENBLK_LINES 20000
static char genblk_lines[GENBLK_LINES][INV_LINE];

static int coded, regions, regions_found, extra_statements, printed, alternatives_taken;
static char plain[GENBLK_LINES][INV_LINE];
static int region_first[GENBLK_LINES], region_count[GENBLK_LINES];
static InvGenItem items[GENBLK_LINES];

/* the captured text without the markers, the codexp regions (the forward segmentation)
   against inv_genblk's statements */
static void check(int n)
{
  int k, p = 0, nr = 0, open = -1, m, r, s;
  for ( k = 0; k < n; ++k )
  {
    if ( genblk_lines[k][0] == 1 )
    {
      if ( genblk_lines[k][1] == 'c' )
        open = p;
      else if ( open >= 0 )
      {
        region_first[nr] = open, region_count[nr] = p - open, ++nr;
        open = -1;
      }
      continue;
    }
    for ( s = 0; (plain[p][s] = genblk_lines[k][s]); ++s )
      ;
    ++p;
  }
  if ( !nr )
    return;            /* data only */
  ++coded;
  m = inv_genblk(plain, p, items, GENBLK_LINES);
  for ( r = 0; r < nr; ++r )
  {
    if ( !region_count[r] )
      continue;        /* a codexp call printing nothing */
    ++regions;
    for ( s = 0; s < m && !(items[s].kind == INV_ITEM_STATEMENT && items[s].first == region_first[r] && items[s].count == region_count[r]); ++s )
      ;
    if ( s < m )
      ++regions_found;
    else if ( printed++ < 12 )
    {
      char text[INV_LINE + 64];
      int q;
      lib_sprintf(text, "REGION NOT FOUND: lines %d..%d:\n", region_first[r], region_first[r] + region_count[r] - 1);
      say(text);
      for ( q = region_first[r] - 2; q < region_first[r] + region_count[r] + 2; ++q )
        if ( q >= 0 && q < p )
        {
          lib_sprintf(text, "  %c %s\n", q >= region_first[r] && q < region_first[r] + region_count[r] ? '*' : ' ', plain[q]);
          say(text);
        }
    }
  }
  for ( s = 0; s < m; ++s )
  {
    if ( items[s].kind != INV_ITEM_STATEMENT )
      continue;
    for ( r = 0; r < nr && !(items[s].first == region_first[r] && items[s].count == region_count[r]); ++r )
      ;
    if ( r == nr && items[s].alternative )
      ++alternatives_taken;   /* the folded exit's condition code */
    else if ( r == nr )
    {
      ++extra_statements;
      if ( printed++ < 12 )
      {
        char text[INV_LINE + 64];
        int q;
        lib_sprintf(text, "STATEMENT NOT A REGION: lines %d..%d:\n", items[s].first, items[s].first + items[s].count - 1);
        say(text);
        for ( q = items[s].first - 2; q < items[s].first + items[s].count + 2; ++q )
          if ( q >= 0 && q < p )
          {
            lib_sprintf(text, "  %c %s\n", q >= items[s].first && q < items[s].first + items[s].count ? '*' : ' ', plain[q]);
            say(text);
          }
      }
    }
  }
}

int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("genblk.s");
  int pid = fork(), status = -1, n = 0;
  ++functions;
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
  if ( status == 0 )
  {
    FILE *in = lib_fopen(path, "r");
    static char line[INV_LINE + 8];
    while ( in && n < GENBLK_LINES && lib_fgets(line, sizeof(line), in) )
    {
      int k;
      for ( k = 0; line[k] && line[k] != '\n' && k < INV_LINE - 1; ++k )
        genblk_lines[n][k] = line[k];
      genblk_lines[n][k] = 0;
      ++n;
    }
    if ( in )
      lib_fclose(in);
    ++captured;
    if ( dump )
    {
      int k;
      char text[INV_LINE + 16];
      lib_sprintf(text, "== genblk %d: %d lines\n", functions, n);
      say(text);
      for ( k = 0; k < n; ++k )
      {
        lib_sprintf(text, "%s\n", genblk_lines[k]);
        say(text);
      }
    }
  }
  if ( status == 0 && n )
    check(n);
  return genblk_real(first_block);
}

static void report(int status, void *argument)
{
  char text[512];
  (void)status;
  (void)argument;
  lib_sprintf(text, "genblk: %d calls, %d captured, %d with code; codexp regions: %d, %d found as statements, %d statements found that are not regions, %d runs taken as their alternative (a folded exit's condition)\n",
              functions, captured, coded, regions, regions_found, extra_statements, alternatives_taken);
  say(text);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  on_exit(report, 0);
  dump = argc > 3 && argv[3][0] == 'd';
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
