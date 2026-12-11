/* Probe: run the peepholer on a hand-made temporary stream and print the result. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
extern int __cdecl peep(FILE *File) __asm__("FUN_004667cf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char shift_registers __asm__("DAT_004bd6a0");
extern int register_shift_map[24] __asm__("DAT_004bd400");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");

static const char *input =
  "_811\n"
  "\tMOVE.W\tD2,D3\n"
  "\tSUBQ.W\t#--1,D2\n"
  "\tTST.W\tD3\n"
  "\tBNE\t_12\n"
  "\tMOVE.L\tD4,A2\n"
  "\t\t\t; comment line\n"
  "\tMOVE.L\tA2,D4\n"
  "\tBEQ\t_13\n"
  "\tMOVE.L\tD5,D6\n"
  "\tMOVE.L\tD6,D5\n"
  "_812\n"
  "\tSUBQ.W\t#--1,D7\n"
  "\tCMP.W\t#-1,D7\n"
  "\tBEQ\t_14\n"
  "?\t\t\t; &C& <- x\n"
  "\tMOVE.L\t&C&,D0\n"
  "_12\n"
  "\tRTS\n";

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  char line[300];
  FILE *in, *temp;
  int i;
  compiler_init(argv[1]);
  for ( i = 0; i < 24; ++i )
    register_shift_map[i] = i;
  shift_registers = argc > 2;
  if ( shift_registers )
    register_shift_map[2] = 0;
  temp = lib_fopen("peep-in.s", "w");
  lib_fputs(input, temp);
  lib_fclose(temp);
  temp = lib_fopen("peep-in.s", "r");
  asm_output = lib_fopen("peep-out.s", "w");
  peep(temp);
  lib_fclose(temp);
  lib_fclose(asm_output);
  in = lib_fopen("peep-out.s", "r");
  while ( lib_fgets(line, sizeof(line), in) )
    lib_printf("[%s", line);
  lib_fclose(in);
  return 0;
}
