/* Probe: print the forward prologue/epilogue text for a few frames. */
#include "ccm1q_raw.h"
extern int __cdecl begin_frame(int needs_frame_link) __asm__("FUN_0041f55c");
extern int __cdecl endfrm(int needs_frame_link, int is_interrupt, int callee_pop_bytes, int return_kind) __asm__("FUN_0041f9d5");
extern int frame_size __asm__("DAT_004bdc20");
extern int registers_taken __asm__("DAT_004bdc24");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern unsigned char target_cpu_flags[4] __asm__("DAT_004bd3fc");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");

static void show(int link, int size, int mask, int interrupt, int pop)
{
  char line[256];
  FILE *in;
  asm_output = lib_fopen("probe.s", "w");
  frame_size = size;
  registers_taken = mask;
  begin_frame(link);
  lib_printf("----\n");
  endfrm(link, interrupt, pop, -1);
  lib_fclose(asm_output);
  in = lib_fopen("probe.s", "r");
  lib_printf("== link=%d size=%d mask=%x interrupt=%d pop=%d cpu=%02x%02x%02x%02x\n", link, size, mask, interrupt, pop,
             target_cpu_flags[0], target_cpu_flags[1], target_cpu_flags[2], target_cpu_flags[3]);
  while (lib_fgets(line, sizeof(line), in))
    lib_printf("[%s]\n", line);
  lib_fclose(in);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  show(0, -76, 0x7cfc, 0, 0);
  show(0, -4, 0x0004, 0, 0);
  show(0, 0, 0x0084, 0, 0);
  show(1, -76, 0x7cfc, 0, 0);
  show(0, -40000, 0x00ff0000 | 0x0c, 0, 0);
  show(0, -12, 0x8, 1, 0);
  show(0, -12, 0x8, 0, 8);
  return 0;
}
