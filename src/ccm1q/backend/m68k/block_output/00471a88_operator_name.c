/* 00471a88 operator_name (READ: debug names of opcodes 16..30, else hex) */
#include "ccm1q_raw.h"
extern char ccm1q_ref_004ad170[] __asm__("DAT_004ad170");
extern char ccm1q_ref_004ad180[] __asm__("DAT_004ad180");
extern char ccm1q_ref_004ad178[] __asm__("DAT_004ad178");
extern char ccm1q_ref_004ad17c[] __asm__("DAT_004ad17c");
extern char ccm1q_ref_004ad168[] __asm__("DAT_004ad168");
extern char ccm1q_ref_004ad16c[] __asm__("DAT_004ad16c");
extern char str_ecast[] __asm__("s_ECAST_004ad188");
extern char ccm1q_ref_004ad174[] __asm__("DAT_004ad174");
extern char ccm1q_ref_004ad184[] __asm__("DAT_004ad184");
extern char str_ecasteq[] __asm__("s_ECASTEQ_004ad190");
extern char *__cdecl hex_byte_text(char *buffer, int byte_value) __asm__("FUN_00471825");
extern char operator_hex_buffer[24] __asm__("DAT_004b98d0");
char *__cdecl operator_name(int operator_opcode, int node_flags, int operator_variant) __asm__("FUN_00471a88");

char *__cdecl operator_name(int operator_opcode, int node_flags, int operator_variant)
{
  char *name; // [esp+10h] [ebp-4h]

  switch ( operator_opcode )
  {
    case 16:
      name = ccm1q_ref_004ad170;
      break;
    case 17:
      name = ccm1q_ref_004ad180;
      break;
    case 18:
      if ( operator_variant )
        name = ccm1q_ref_004ad178;
      else
        name = ccm1q_ref_004ad17c;
      break;
    case 19:
      name = ccm1q_ref_004ad168;
      break;
    case 20:
      name = ccm1q_ref_004ad16c;
      break;
    case 25:
      name = str_ecast;
      break;
    case 28:
      name = ccm1q_ref_004ad174;
      break;
    case 29:
      name = ccm1q_ref_004ad184;
      break;
    case 30:
      name = str_ecasteq;
      break;
    default:
      name = hex_byte_text(operator_hex_buffer, operator_opcode);
      break;
  }
  return name;
}
