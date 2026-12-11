/* The peepholer's real inputs and outputs: peep (004667cf) wrapped while the compiler runs
   a translation unit; each call's temporary stream and final text are written to
   <folder>/<n>.in and <n>.out.  Usage: test_peep_capture Z:options Z:input folder. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern int __cdecl peep_real(FILE *input) __asm__("FUN_004667cf_real");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int open(const char *path, int flags, ...);
int write(int fd, const void *buffer, unsigned int size);
int close(int fd);
int sprintf(char *out, const char *format, ...);

static const char *folder;
static int calls;

static void save(const char *suffix, const char *path_in)
{
  static char line[512], name[1024];
  FILE *in = lib_fopen(path_in, "r");
  int fd;
  sprintf(name, "%s/%d.%s", folder, calls, suffix);
  fd = open(name, 0101 | 01000, 0644);   /* O_WRONLY | O_CREAT | O_TRUNC */
  while ( in && lib_fgets(line, sizeof(line), in) )
    write(fd, line, strlen(line));
  close(fd);
  if ( in )
    lib_fclose(in);
}

int __cdecl peep_wrapped(FILE *input) __asm__("FUN_004667cf");
int __cdecl peep_wrapped(FILE *input)
{
  static char line[512];
  FILE *copy = lib_fopen(inv_inst_scratch_path("peep-in.s"), "w"), *final = asm_output;
  int value;
  while ( lib_fgets(line, sizeof(line), input) )
    lib_fputs(line, copy);
  lib_fclose(copy);
  copy = lib_fopen(inv_inst_scratch_path("peep-in.s"), "r");
  asm_output = lib_fopen(inv_inst_scratch_path("peep-out.s"), "w");
  value = peep_real(copy);
  lib_fclose(copy);
  lib_fclose(asm_output);
  asm_output = final;
  ++calls;
  save("in", inv_inst_scratch_path("peep-in.s"));
  save("out", inv_inst_scratch_path("peep-out.s"));
  copy = lib_fopen(inv_inst_scratch_path("peep-out.s"), "r");
  while ( lib_fgets(line, sizeof(line), copy) )
    lib_fputs(line, asm_output);
  lib_fclose(copy);
  return value;
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  folder = argv[3];
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
