/* 0043cf60. Form an expression identity key from its opcode, leaf payload or child identities. */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_hashen[] __asm__("s_hashen_004a658c");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl ccm_expression_identity(int node) __asm__("FUN_0043cf60");

int __cdecl ccm_expression_identity(int node)
{
  int leaf_identity; // [esp+14h] [ebp-8h]
  int identity; // [esp+14h] [ebp-8h]
  int opcode_value; // [esp+18h] [ebp-4h]

  if ( !node )
    return 0;
  opcode_value = *(char *)(node + 10);
  if ( (backend_opcode_class_flags[opcode_value] & 0x10) != 0 )
  {
    leaf_identity = (opcode_value << 16) + 257;
    switch ( *(_BYTE *)(node + 10) )
    {
      case 8:
        leaf_identity += *(_DWORD *)(node + 28);
        break;
      case 9:
        leaf_identity += *(_DWORD *)(node + 28);
        break;
      case 0xA:
        leaf_identity += *(_DWORD *)(node + 28);
        break;
      case 0xC:
      case 0xD:
        leaf_identity += *(_DWORD *)(node + 32) + *(_DWORD *)(node + 28);
        break;
      default:
        ccm_template_error(str_hashen);
        break;
    }
    return leaf_identity;
  }
  else
  {
    identity = ccm_expression_identity(*(_DWORD *)(node + 28)) + (opcode_value << 16) + 256;
    if ( (backend_opcode_class_flags[opcode_value] & 0x20) == 0 )
      identity += ccm_expression_identity(*(_DWORD *)(node + 32));
    if ( opcode_value == 96 || opcode_value == 97 )
      identity += ccm_expression_identity(*(_DWORD *)(node + 36));
    return identity;
  }
}
