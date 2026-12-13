/* Form an expression identity key from its opcode, leaf payload or child identities. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_hashen[];
int __cdecl ccm_expression_identity(int node);

int __cdecl ccm_expression_identity(int node)
{
  int leaf_identity;
  int identity;
  int opcode_value;

  if ( !node )
    return 0;
  opcode_value = *(char *)(node + 10);
  if ( (backend_opcode_class_flags[opcode_value] & EXPR_CLASS_LEAF) != 0 )
  {
    leaf_identity = (opcode_value << 16) + 257;
    switch ( *(unsigned char *)(node + 10) )
    {
      case 8:
        leaf_identity += *(unsigned int *)(node + 28);
        break;
      case 9:
        leaf_identity += *(unsigned int *)(node + 28);
        break;
      case 0xA:
        leaf_identity += *(unsigned int *)(node + 28);
        break;
      case 0xC:
      case 0xD:
        leaf_identity += *(unsigned int *)(node + 32) + *(unsigned int *)(node + 28);
        break;
      default:
        ccm_template_error(str_hashen);
        break;
    }
    return leaf_identity;
  }
  else
  {
    identity = ccm_expression_identity(*(unsigned int *)(node + 28)) + (opcode_value << 16) + 256;
    if ( (backend_opcode_class_flags[opcode_value] & EXPR_CLASS_UNARY) == 0 )
      identity += ccm_expression_identity(*(unsigned int *)(node + 32));
    if ( opcode_value == 96 || opcode_value == 97 )
      identity += ccm_expression_identity(*(unsigned int *)(node + 36));
    return identity;
  }
}
