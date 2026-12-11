/* Inverse of init_opcode_classes (00454350), from its code: backend_opcode_class_flags and
   backend_opcode_register_classes cleared for the 98 opcodes; flags 0x10 (leaf) for 1..15,
   0x20 (unary) for 16..47, 0x40 (binary) for 48..95; then the bits 4, 8, 2 and 0x80 or'ed
   into some opcodes and their register classes set; the value the last flags byte or'ed
   (opcode 30's).  So the tables before are lost (any): the tables after hold
   (inv_init_opcode_classes_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char opcode_class_flags_init[98] __asm__("DAT_004bd5a0");
extern unsigned short opcode_register_classes_init[98] __asm__("DAT_004bd4d0");
static const unsigned char ors[][2] = {{51, 0x4}, {52, 0x4}, {53, 0x4}, {54, 0x4}, {55, 0x4}, {56, 0x4}, {67, 0x4}, {68, 0x4}, {69, 0x4}, {70, 0x4}, {71, 0x4}, {86, 0x8}, {87, 0x8}, {88, 0x8}, {89, 0x8}, {90, 0x8}, {91, 0x8}, {48, 0x2}, {31, 0x2}, {59, 0x2}, {28, 0x80}, {29, 0x80}, {58, 0x80}, {30, 0x80}};
static const unsigned short classes[][2] = {{52, 0x1}, {53, 0x2}, {54, 0x4}, {55, 0x8}, {56, 0x10}, {67, 0x20}, {68, 0x40}, {69, 0x80}, {70, 0x100}, {71, 0x200}, {28, 0x400}, {29, 0x800}, {58, 0x1000}, {30, 0x2000}};
int inv_init_opcode_classes_holds(int value)
{
  unsigned char flags[98];
  unsigned short registers[98];
  int k;
  for ( k = 0; k < 98; ++k )
    flags[k] = k >= 1 && k <= 15 ? 0x10 : k >= 16 && k <= 47 ? 0x20 : k >= 48 && k <= 95 ? 0x40 : 0, registers[k] = 0;
  for ( k = 0; k < (int)(sizeof(ors) / sizeof(ors[0])); ++k )
    flags[ors[k][0]] |= ors[k][1];
  for ( k = 0; k < (int)(sizeof(classes) / sizeof(classes[0])); ++k )
    registers[classes[k][0]] = classes[k][1];
  return !memcmp(flags, opcode_class_flags_init, sizeof(flags)) && !memcmp(registers, opcode_register_classes_init, sizeof(registers))
         && (value & 0xff) == flags[30];
}
