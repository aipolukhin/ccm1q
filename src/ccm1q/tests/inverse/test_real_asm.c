/* inv_add_asm_action_generate on the real code of a compilation (the generating direction, Phase 12 task 12).

   The truth: the source's own asm statements, in order (the INPUT's `asm(" JMP _name")` texts: add_asm_action 004083a1
   makes each an action genblk 004479d4 prints as it is).  genblk's code of each function (a scratch file, as
   test_real_while.c takes it), each line as the input adapter gives it ("\tOP\tOPERANDS"), read at the prologue's
   save_registers (its mask the saves, inv_add_asm_action_saves, as the core's CONTEXT row): every line the inverse
   reads as an asm statement must be the next of the source's, the same text; a line of C code read so is wrong
   (exit 1); a source statement not read is counted (with the input's `@expect asm_read <n>`, fewer than n read: exit 1).
   Usage: test_real_asm OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

#define ASM_SOURCE 64
static char source[ASM_SOURCE][INV_LINE];
static int sources, next_source, lines_read, wrong, wanted = -1;
static const char *input_path;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* the source's asm statements, in order (read at the first function: the compiler's files after its start).
   O(the input) */
static void read_source(void)
{
  static char line[4096];
  FILE *in = lib_fopen(input_path, "r");
  const char *p;
  while ( in && lib_fgets(line, sizeof(line), in) )
  {
    for ( p = line; sources < ASM_SOURCE && (p = strstr(p, "asm(\"")); p += 5 )
      snprintf(source[sources++], INV_LINE, "%.*s", (int)strcspn(p, ";"), p);
    if ( (p = strstr(line, "@expect asm_read ")) )
      wanted = (int)strtol(p + 17, 0, 10);   /* (the input's `@expect asm_read <n>`: at least n statements read) */
  }
  if ( in )
    lib_fclose(in);
  input_path = 0;
}

/* genblk: the function's code into the scratch file, its lines kept as the input adapter gives SDS debug records's code (a label
   aside, "\tOP\tOPERANDS", or "\tOP" alone; genblk prints an asm statement's text as written) for save_registers below.
   O(the function's code) */
#define ASM_LINES 4096
static char kept[ASM_LINES][INV_LINE];
static int nkept;
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("asm.s");
  FILE *saved = asm_output, *in;
  static char line[INV_LINE];
  int r;
  if ( input_path )
    read_source();
  asm_output = lib_fopen(path, "w");
  r = genblk_real(first_block);
  lib_fclose(asm_output);
  asm_output = saved;
  in = lib_fopen(path, "r");
  nkept = 0;
  while ( in && nkept < ASM_LINES && lib_fgets(line, sizeof(line), in) )
  {
    static char op[32], operands[INV_LINE];
    const char *body = line + strcspn(line, " \t");
    int n = sscanf(body, " %31s %255s", op, operands);
    if ( n == 2 )
      snprintf(kept[nkept++], INV_LINE, "\t%s\t%s\n", op, operands);
    else if ( n == 1 && op[0] != '.' && op[0] != ';' )
      snprintf(kept[nkept++], INV_LINE, "\t%s\n", op);
  }
  if ( in )
    lib_fclose(in);
  return r;
}

/* save_registers (begin_frame 0041f55c, after genblk: dofunc 00445424 958): the prologue's mask the function's saves
   (inv_add_asm_action_saves, as the core's CONTEXT row gives them); each kept line the inverse reads as assembly against the
   source's next.  O(the function's code) */
extern int __cdecl save_registers_real(int mask) __asm__("FUN_0041f21d_real");
int __cdecl save_registers_wrapper(int mask) __asm__("FUN_0041f21d");
int __cdecl save_registers_wrapper(int mask)
{
  static char text[INV_LINE + 32], row[3 * INV_LINE];
  int k;
  inv_add_asm_action_saves = (unsigned int)mask;   /* (the prologue's saves) */
  for ( k = 0; k < nkept; ++k )
  {
    const char *l = kept[k];
    if ( !inv_add_asm_action_generate(l, text, sizeof(text)) )
      continue;
    ++lines_read;
    if ( next_source < sources && !strcmp(text, source[next_source]) )
      ++next_source;
    else
      ++wrong, snprintf(row, sizeof(row), "read as assembly: %.*s -> %s (the source's next: %s)\n", (int)strcspn(l + 1, "\n"), l + 1, text,
                        next_source < sources ? source[next_source] : "none"), say(row);
  }
  nkept = 0, inv_add_asm_action_saves = ~0u;
  return save_registers_real(mask);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[200];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "asm: %d source statements, %d lines read as assembly, %d matched, %d wrong\n", sources, lines_read, next_source, wrong);
  say(text);
  if ( wrong || (wanted >= 0 && next_source < wanted) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  input_path = argv[2];
  on_exit(report, 0);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
