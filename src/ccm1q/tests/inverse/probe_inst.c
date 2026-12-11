/* Probe: type kinds, then inst (0044db64) on hand-built expression nodes. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
typedef struct
{
  unsigned char kind_qualifiers, derivation_count;
  short derivation_index;
  void *derivation_table;
} Type;
typedef struct Node Node;
struct Node
{
  Type type;
  unsigned short flags_08;
  unsigned char opcode_0a, unknown_0b;
  unsigned int unknown_0c, unknown_10, unknown_14, unknown_18;
  unsigned int value_or_left_1c, high_or_right_20, third_24, unknown_28, unknown_2c;
};
extern Node *__cdecl make_node(char opcode, int left, int right, Type *type) __asm__("FUN_0040b6ba");
extern Node *__cdecl make_register_node(int reg, Type *type) __asm__("FUN_00455541");
extern int __cdecl inst(void **records, Node *node, void *wanted, unsigned int flags) __asm__("FUN_0044db64");
extern void **rules_by_opcode[] __asm__("DAT_004bd260");
extern int __cdecl type_class(Type *type) __asm__("FUN_00486135");
extern short type_widths[] __asm__("DAT_004bdb80");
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

static Node *reg(int r, Type *t)
{
  return make_register_node(r, t);
}

static Node *constant(int v, Type *t)
{
  Node *n = make_node(8, v, 0, t);
  return n;
}

static void show(const char *title, Node *node, int opcode)
{
  char line[300];
  FILE *in;
  int r;
  lib_printf("-> %s\n", title);
  asm_output = lib_fopen("inst.s", "w");
  r = inst(rules_by_opcode[opcode], node, 0, 0);
  lib_fclose(asm_output);
  lib_printf("== %s (inst -> %d)\n", title, r);
  in = lib_fopen("inst.s", "r");
  while ( lib_fgets(line, sizeof(line), in) )
    lib_printf("[%s", line);
  lib_fclose(in);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  Type t;
  int k;
  compiler_init(argv[1]);
  for ( k = 0; k < 16; ++k )
    lib_printf("kind %2d width %d\n", k, type_widths[k]);
  for ( k = 1; k <= 8; ++k )
  {
    t.kind_qualifiers = (unsigned char)k;
    t.derivation_count = 0;
    t.derivation_index = 0;
    t.derivation_table = 0;
    lib_printf("kind %2d class %d unsigned class %d\n", k, type_class(&t), (t.kind_qualifiers |= 0x20, type_class(&t)));
  }
  t.kind_qualifiers = 4;
  t.derivation_count = 0;
  t.derivation_index = 0;
  t.derivation_table = 0;
  registers_taken = 0;
  busy_registers = 0;
  show("ASSIGN D2 = 5", make_node(51, (int)reg(2, &t), (int)constant(5, &t), &t), 51);
  show("ASSIGN D2 = 1000", make_node(51, (int)reg(2, &t), (int)constant(1000, &t), &t), 51);
  show("ASSIGN D2 = D3", make_node(51, (int)reg(2, &t), (int)reg(3, &t), &t), 51);
  show("ADD D2 += 3", make_node(53, (int)reg(2, &t), (int)constant(3, &t), &t), 53);
  show("SUB D2 -= 300", make_node(52, (int)reg(2, &t), (int)constant(300, &t), &t), 52);
  show("PUSH D2", make_node(33, (int)reg(2, &t), 0, &t), 33);
  show("TST D2", make_node(34, (int)reg(2, &t), 0, &t), 34);
  return 0;
}
