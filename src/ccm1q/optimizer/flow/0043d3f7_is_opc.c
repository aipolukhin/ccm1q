/* 0043d3f7 is_opc (BINARY_TAG: string is_opc) */
#include "ccm1q_raw.h"
extern char opt_2b __asm__("DAT_004be66b");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_is_opc[] __asm__("s_is_opc_004a6594");
int __cdecl is_opc(int node) __asm__("FUN_0043d3f7");

int __cdecl is_opc(int node)
{
  int result; // eax

  if ( !opt_2b )
    return 0;
  switch ( *(_BYTE *)(node + 10) )
  {
    case 4:
    case 8:
    case 9:
    case 0xA:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0x13:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x21:
    case 0x22:
    case 0x30:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x3A:
    case 0x3B:
    case 0x40:
    case 0x41:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x60:
    case 0x61:
      result = 0;
      break;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x19:
    case 0x31:
    case 0x39:
    case 0x42:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
      result = 1;
      break;
    default:
      ccm_template_error(str_is_opc);
      return 0;
  }
  return result;
}
