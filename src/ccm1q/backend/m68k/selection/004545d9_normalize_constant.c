/* 004545d9 normalize_constant (READ: a CONST that is not a frame offset (flag 8): integer kinds folded to their width (fold_to_width), 4-byte floats narrowed) */
#include "ccm1q_raw.h"
extern int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486ebb");
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern void __cdecl round_node_float_constant(SdsNodeCandidate *node);
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");

void __cdecl normalize_constant(SdsNodeCandidate *node)
{
  int integer_kind; // [esp+10h] [ebp-4h]

  if ( node->opcode == 8 && (node->flags_candidate & 8) == 0 )
  {
    integer_kind = integer_kind_code(&node->type_header);
    if ( integer_kind )
    {
      node->value_or_left_1c = fold_to_width(node->value_or_left_1c, 8 * ccm_type_widths[integer_kind & 0xF], (integer_kind & 0x20) == 0);
    }
    else if ( ccm_header_is_floating(node) )
    {
      if ( ccm_type_widths[node->type_header.kind_qualifiers & 0xF] == 4 )
        round_node_float_constant(node);
    }
  }
}
