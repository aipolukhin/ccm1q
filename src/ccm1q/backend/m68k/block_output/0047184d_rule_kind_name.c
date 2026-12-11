/* 0047184d rule_kind_name (READ: debug names of rule kinds 3..8, C..[, else hex) */
#include "ccm1q_raw.h"
extern char ccm1q_ref_004ad0fc[] __asm__("DAT_004ad0fc");
extern char ccm1q_ref_004ad100[] __asm__("DAT_004ad100");
extern char ccm1q_ref_004ad104[] __asm__("DAT_004ad104");
extern char ccm1q_ref_004ad108[] __asm__("DAT_004ad108");
extern char ccm1q_ref_004ad10c[] __asm__("DAT_004ad10c");
extern char ccm1q_ref_004ad110[] __asm__("DAT_004ad110");
extern char ccm1q_ref_004ad114[] __asm__("DAT_004ad114");
extern char ccm1q_ref_004ad118[] __asm__("DAT_004ad118");
extern char ccm1q_ref_004ad11c[] __asm__("DAT_004ad11c");
extern char ccm1q_ref_004ad120[] __asm__("DAT_004ad120");
extern char ccm1q_ref_004ad124[] __asm__("DAT_004ad124");
extern char ccm1q_ref_004ad154[] __asm__("DAT_004ad154");
extern char ccm1q_ref_004ad158[] __asm__("DAT_004ad158");
extern char ccm1q_ref_004ad15c[] __asm__("DAT_004ad15c");
extern char ccm1q_ref_004ad160[] __asm__("DAT_004ad160");
extern char ccm1q_ref_004ad164[] __asm__("DAT_004ad164");
extern char ccm1q_ref_004ad150[] __asm__("DAT_004ad150");
extern char ccm1q_ref_004ad14c[] __asm__("DAT_004ad14c");
extern char ccm1q_ref_004ad130[] __asm__("DAT_004ad130");
extern char ccm1q_ref_004ad12c[] __asm__("DAT_004ad12c");
extern char ccm1q_ref_004ad128[] __asm__("DAT_004ad128");
extern char ccm1q_ref_004ad134[] __asm__("DAT_004ad134");
extern char ccm1q_ref_004ad138[] __asm__("DAT_004ad138");
extern char ccm1q_ref_004ad13c[] __asm__("DAT_004ad13c");
extern char ccm1q_ref_004ad140[] __asm__("DAT_004ad140");
extern char ccm1q_ref_004ad144[] __asm__("DAT_004ad144");
extern char ccm1q_ref_004ad148[] __asm__("DAT_004ad148");
extern int __cdecl hex_byte_text(char *Buffer, int) __asm__("FUN_00471825");
extern char ccm1q_ref_004b9888[24] __asm__("DAT_004b9888");
char *__cdecl rule_kind_name(int rule_kind) __asm__("FUN_0047184d");

char *__cdecl rule_kind_name(int rule_kind)
{
  char *name; // [esp+10h] [ebp-4h]

  switch ( rule_kind )
  {
    case '3':
      name = ccm1q_ref_004ad0fc;
      break;
    case '4':
      name = ccm1q_ref_004ad100;
      break;
    case '5':
      name = ccm1q_ref_004ad104;
      break;
    case '6':
      name = ccm1q_ref_004ad108;
      break;
    case '7':
      name = ccm1q_ref_004ad10c;
      break;
    case '8':
      name = ccm1q_ref_004ad110;
      break;
    case 'C':
      name = ccm1q_ref_004ad114;
      break;
    case 'D':
      name = ccm1q_ref_004ad118;
      break;
    case 'E':
      name = ccm1q_ref_004ad11c;
      break;
    case 'F':
      name = ccm1q_ref_004ad120;
      break;
    case 'G':
      name = ccm1q_ref_004ad124;
      break;
    case 'H':
      name = ccm1q_ref_004ad154;
      break;
    case 'I':
      name = ccm1q_ref_004ad158;
      break;
    case 'J':
    case 'L':
    case 'M':
      name = ccm1q_ref_004ad15c;
      break;
    case 'K':
      name = ccm1q_ref_004ad160;
      break;
    case 'P':
      name = ccm1q_ref_004ad164;
      break;
    case 'Q':
      name = ccm1q_ref_004ad150;
      break;
    case 'R':
      name = ccm1q_ref_004ad14c;
      break;
    case 'S':
      name = ccm1q_ref_004ad130;
      break;
    case 'T':
      name = ccm1q_ref_004ad12c;
      break;
    case 'U':
      name = ccm1q_ref_004ad128;
      break;
    case 'V':
      name = ccm1q_ref_004ad134;
      break;
    case 'W':
      name = ccm1q_ref_004ad138;
      break;
    case 'X':
      name = ccm1q_ref_004ad13c;
      break;
    case 'Y':
      name = ccm1q_ref_004ad140;
      break;
    case 'Z':
      name = ccm1q_ref_004ad144;
      break;
    case '[':
      name = ccm1q_ref_004ad148;
      break;
    default:
      name = (char *)hex_byte_text(ccm1q_ref_004b9888, rule_kind);
      break;
  }
  return name;
}
