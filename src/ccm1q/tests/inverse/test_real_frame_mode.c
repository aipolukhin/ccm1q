/* inv_dofunc_frame_mode on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: dofunc 00445424's own frame pointer elimination mode (frame_pointer_mode DAT_004bd6a1 at the function's
   first codexp call, at 748-767: from the declared locals' sum, the parameters, the alignment and the frame objects).
   The decompiler's context gives the mode by the frame's allocation alone (decomp_e2e's CONTEXT row: 1 below 128 bytes,
   2 from there; frame_size DAT_004bdc20 at the codexp calls, its largest), the skeleton the core runs in the mode of the same declarations
   (here the function's own, its objects at least the skeleton's).  inv_dofunc_frame_mode(the allocation's mode, the
   compiled one) must give the compiled one for each function without a frame link; `@expect declared_frame_modes <n>`:
   at least n functions whose allocation's mode differs from it.  Exit 1 on a wrong one or too few.
   Usage: test_real_frame_mode OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern char __cdecl dofunc_real(InvType *declarator_type, int storage_class, int (*parse_body)(int)) __asm__("FUN_00445424_real");
extern char frame_pointer_mode_fm __asm__("DAT_004bd6a1");
extern int frame_size_fm __asm__("DAT_004bdc20");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

static int seen_mode, seen, allocation, functions, differing, wrong, wanted = -1;
static void say(const char *text)
{
  write(2, text, (unsigned int)strlen(text));
}

/* codexp: the mode at the function's first call (dofunc chose it before the code).  O(1) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  if ( !seen )
    seen = 1, seen_mode = frame_pointer_mode_fm;
  if ( -frame_size_fm > allocation )
    allocation = -frame_size_fm;   /* (the frame's allocation so far: its largest) */
  return codexp_real(rule, node);
}

/* dofunc: the function compiled, its allocation's mode against the compiled one.  O(1) */
char __cdecl dofunc_wrapper(InvType *declarator_type, int storage_class, int (*parse_body)(int)) __asm__("FUN_00445424");
char __cdecl dofunc_wrapper(InvType *declarator_type, int storage_class, int (*parse_body)(int))
{
  char value;
  seen = 0, seen_mode = 0, allocation = 0;
  value = dofunc_real(declarator_type, storage_class, parse_body);
  if ( seen && (seen_mode == 1 || seen_mode == 2) )
  {
    int context_mode = allocation < 128 ? 1 : 2, got = inv_dofunc_frame_mode(context_mode, seen_mode);
    char row[160];
    ++functions, differing += context_mode != seen_mode;
    if ( got != seen_mode )
    {
      ++wrong;
      snprintf(row, sizeof(row), "WRONG FRAME MODE: the allocation's %d (%d bytes), compiled %d, the inverse's %d\n", context_mode, allocation,
               seen_mode, got);
      say(row);
    }
  }
  return value;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[200];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "frame modes: %d functions, %d whose allocation's mode differs, %d wrong\n", functions, differing, wrong);
  say(row);
  if ( wrong || (wanted >= 0 && differing < wanted) )
    _exit(1);
}

/* (the input's `@expect declared_frame_modes <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect declared_frame_modes ")) )
      wanted = (int)strtol(at + 29, 0, 10);
  if ( f )
    fclose(f);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  on_exit(report, 0);
  read_expectations(argv[2]);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
