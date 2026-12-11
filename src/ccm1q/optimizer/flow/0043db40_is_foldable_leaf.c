/* 0043db40 is_foldable_leaf (READ: a CONST of pointer or integer type, a VAR, 12 or 13) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
int __cdecl is_foldable_leaf(int node_address) __asm__("FUN_0043db40");

int __cdecl is_foldable_leaf(int node_address)
{
  int result; // eax

  SdsNodeCandidate *node = (SdsNodeCandidate *)node_address;
  if ( !node )
    return 0;
  if ( (backend_opcode_class_flags[(signed char)node->opcode] & 0x10) == 0 )
    return 0;
  switch ( node->opcode )
  {
    case 8:
      if ( node->opcode != 8
        || (node->flags_candidate & 8) != 0
        || !header_is_pointer(&node->type_header) && !ccm_header_is_integer(&node->type_header) )
      {
        return 0;
      }
      result = 1;
      break;
    case 9:
    case 0xC:
    case 0xD:
      result = 1;
      break;
    default:
      return 0;
  }
  return result;
}
