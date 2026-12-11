/* Probe: codexp (00421c63) on nested expression trees, each in a child process. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
extern int __cdecl codexp(void *rule, InvNode *node) __asm__("FUN_00421c63");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int registers_taken __asm__("DAT_004bdc24");
extern int busy_registers __asm__("DAT_004bdc48");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int lib_printf_raw(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern FILE native_stdout __asm__("DAT_004b60a0");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
#define lib_printf(...) (lib_printf_raw(__VA_ARGS__), lib_fflush(&native_stdout))
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);

static void show(const char *title, InvTree *t)
{
  char line[300], text[1024];
  FILE *in;
  int pid, status = -1;
  inv_inst_tree_text(t, t->root, text, sizeof(text));
  lib_printf("== %s %s\n", title, text);
  pid = fork();
  if ( pid == 0 )
  {
    InvNode *node = inv_inst_tree_build(t, t->root);
    registers_taken = 0;
    busy_registers = 0;
    asm_output = lib_fopen("crunch.s", "w");
    codexp(0, node);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  if ( status )
  {
    lib_printf("   (rejected, status %d)\n", status);
    return;
  }
  in = lib_fopen("crunch.s", "r");
  while ( lib_fgets(line, sizeof(line), in) )
    lib_printf("   [%s", line);
  lib_fclose(in);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  InvTree t;
  int a, b, c, m, s;
  compiler_init(argv[1]);
  /* x(abs) = D2 + D3 * 5 */
  t.count = 0;
  a = inv_inst_tree_add(&t, 10, 4, 2, -1, -1);
  b = inv_inst_tree_add(&t, 10, 4, 3, -1, -1);
  c = inv_inst_tree_add(&t, 8, 4, 5, -1, -1);
  m = inv_inst_tree_add(&t, 74, 4, 0, b, c);
  s = inv_inst_tree_add(&t, 72, 4, 0, a, m);
  c = inv_inst_tree_add(&t, 8, 4, 0x201000, -1, -1);
  m = inv_inst_tree_add(&t, 19, 4, 0, c, -1);
  t.root = inv_inst_tree_add(&t, 51, 4, 0, m, s);
  show("assign sum", &t);
  /* D4 = (D2 - D3) & 0xFF */
  t.count = 0;
  a = inv_inst_tree_add(&t, 10, 4, 2, -1, -1);
  b = inv_inst_tree_add(&t, 10, 4, 3, -1, -1);
  s = inv_inst_tree_add(&t, 73, 4, 0, a, b);
  c = inv_inst_tree_add(&t, 8, 4, 255, -1, -1);
  m = inv_inst_tree_add(&t, 83, 4, 0, s, c);
  a = inv_inst_tree_add(&t, 10, 4, 4, -1, -1);
  t.root = inv_inst_tree_add(&t, 51, 4, 0, a, m);
  show("assign and", &t);
  /* D5 = *(A2 + 8) + *(A3) */
  t.count = 0;
  a = inv_inst_tree_add(&t, 10, 4, 10, -1, -1);
  c = inv_inst_tree_add(&t, 8, 4, 8, -1, -1);
  s = inv_inst_tree_add(&t, 72, 4, 0, a, c);
  m = inv_inst_tree_add(&t, 19, 4, 0, s, -1);
  a = inv_inst_tree_add(&t, 10, 4, 11, -1, -1);
  b = inv_inst_tree_add(&t, 19, 4, 0, a, -1);
  s = inv_inst_tree_add(&t, 72, 4, 0, m, b);
  a = inv_inst_tree_add(&t, 10, 4, 5, -1, -1);
  t.root = inv_inst_tree_add(&t, 51, 4, 0, a, s);
  show("assign loads", &t);
  return 0;
}
