/* 00454350 init_opcode_classes (READ: backend_opcode_class_flags (0x10 leaf 1..15, 0x20 unary 16..47, 0x40 binary 48..95, bits 4, 8, 2, 0x80 for some) and their register classes) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern __int16 backend_opcode_register_classes[98] __asm__("DAT_004bd4d0");
extern char ccm1q_ref_004bd5d3 __asm__("DAT_004bd5d3");
extern char ccm1q_ref_004bd5d4 __asm__("DAT_004bd5d4");
extern __int16 ccm1q_ref_004bd538 __asm__("DAT_004bd538");
extern char ccm1q_ref_004bd5d5 __asm__("DAT_004bd5d5");
extern __int16 ccm1q_ref_004bd53a __asm__("DAT_004bd53a");
extern char ccm1q_ref_004bd5d6 __asm__("DAT_004bd5d6");
extern __int16 ccm1q_ref_004bd53c __asm__("DAT_004bd53c");
extern char ccm1q_ref_004bd5d7 __asm__("DAT_004bd5d7");
extern __int16 ccm1q_ref_004bd53e __asm__("DAT_004bd53e");
extern char ccm1q_ref_004bd5d8 __asm__("DAT_004bd5d8");
extern __int16 ccm1q_ref_004bd540 __asm__("DAT_004bd540");
extern char ccm1q_ref_004bd5e3 __asm__("DAT_004bd5e3");
extern __int16 ccm1q_ref_004bd556 __asm__("DAT_004bd556");
extern char ccm1q_ref_004bd5e4 __asm__("DAT_004bd5e4");
extern __int16 ccm1q_ref_004bd558 __asm__("DAT_004bd558");
extern char ccm1q_ref_004bd5e5 __asm__("DAT_004bd5e5");
extern __int16 ccm1q_ref_004bd55a __asm__("DAT_004bd55a");
extern char ccm1q_ref_004bd5e6 __asm__("DAT_004bd5e6");
extern __int16 ccm1q_ref_004bd55c __asm__("DAT_004bd55c");
extern char ccm1q_ref_004bd5e7 __asm__("DAT_004bd5e7");
extern __int16 ccm1q_ref_004bd55e __asm__("DAT_004bd55e");
extern char ccm1q_ref_004bd5f6 __asm__("DAT_004bd5f6");
extern char ccm1q_ref_004bd5f7 __asm__("DAT_004bd5f7");
extern char ccm1q_ref_004bd5f8 __asm__("DAT_004bd5f8");
extern char ccm1q_ref_004bd5f9 __asm__("DAT_004bd5f9");
extern char ccm1q_ref_004bd5fa __asm__("DAT_004bd5fa");
extern char ccm1q_ref_004bd5fb __asm__("DAT_004bd5fb");
extern char ccm1q_ref_004bd5d0 __asm__("DAT_004bd5d0");
extern char ccm1q_ref_004bd5bf __asm__("DAT_004bd5bf");
extern char ccm1q_ref_004bd5db __asm__("DAT_004bd5db");
extern char ccm1q_ref_004bd5bc __asm__("DAT_004bd5bc");
extern __int16 ccm1q_ref_004bd508 __asm__("DAT_004bd508");
extern char ccm1q_ref_004bd5bd __asm__("DAT_004bd5bd");
extern __int16 ccm1q_ref_004bd50a __asm__("DAT_004bd50a");
extern char ccm1q_ref_004bd5da __asm__("DAT_004bd5da");
extern __int16 ccm1q_ref_004bd544 __asm__("DAT_004bd544");
extern char ccm1q_ref_004bd5be __asm__("DAT_004bd5be");
extern __int16 ccm1q_ref_004bd50c __asm__("DAT_004bd50c");
int init_opcode_classes() __asm__("FUN_00454350");

int init_opcode_classes()
{
  int result; // eax
  int i; // [esp+Ch] [ebp-4h]
  int j; // [esp+Ch] [ebp-4h]
  int k; // [esp+Ch] [ebp-4h]
  int m; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < 98; ++i )
  {
    backend_opcode_class_flags[i] = 0;
    backend_opcode_register_classes[i] = 0;
  }
  for ( j = 1; j <= 15; ++j )
    backend_opcode_class_flags[j] = 16;
  for ( k = 16; k <= 47; ++k )
    backend_opcode_class_flags[k] = 32;
  for ( m = 48; m <= 95; ++m )
    backend_opcode_class_flags[m] = 64;
  ccm1q_ref_004bd5d3 |= 4u;
  ccm1q_ref_004bd5d4 |= 4u;
  ccm1q_ref_004bd538 = 1;
  ccm1q_ref_004bd5d5 |= 4u;
  ccm1q_ref_004bd53a = 2;
  ccm1q_ref_004bd5d6 |= 4u;
  ccm1q_ref_004bd53c = 4;
  ccm1q_ref_004bd5d7 |= 4u;
  ccm1q_ref_004bd53e = 8;
  ccm1q_ref_004bd5d8 |= 4u;
  ccm1q_ref_004bd540 = 16;
  ccm1q_ref_004bd5e3 |= 4u;
  ccm1q_ref_004bd556 = 32;
  ccm1q_ref_004bd5e4 |= 4u;
  ccm1q_ref_004bd558 = 64;
  ccm1q_ref_004bd5e5 |= 4u;
  ccm1q_ref_004bd55a = 128;
  ccm1q_ref_004bd5e6 |= 4u;
  ccm1q_ref_004bd55c = 256;
  ccm1q_ref_004bd5e7 |= 4u;
  ccm1q_ref_004bd55e = 512;
  ccm1q_ref_004bd5f6 |= 8u;
  ccm1q_ref_004bd5f7 |= 8u;
  ccm1q_ref_004bd5f8 |= 8u;
  ccm1q_ref_004bd5f9 |= 8u;
  ccm1q_ref_004bd5fa |= 8u;
  ccm1q_ref_004bd5fb |= 8u;
  ccm1q_ref_004bd5d0 |= 2u;
  ccm1q_ref_004bd5bf |= 2u;
  ccm1q_ref_004bd5db |= 2u;
  ccm1q_ref_004bd5bc |= 0x80u;
  ccm1q_ref_004bd508 = 1024;
  ccm1q_ref_004bd5bd |= 0x80u;
  ccm1q_ref_004bd50a = 2048;
  ccm1q_ref_004bd5da |= 0x80u;
  ccm1q_ref_004bd544 = 4096;
  result = ccm1q_ref_004bd5be;
  LOBYTE(result) = ccm1q_ref_004bd5be | 0x80;
  ccm1q_ref_004bd5be |= 0x80u;
  ccm1q_ref_004bd50c = 0x2000;
  return result;
}
