/* 00421a29 strip_operators (READ: class 0x84/92/93 operators removed in a tree (92 as 72 with a negated constant)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_noside[] __asm__("s_noside_004a48d0");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, ccm1q_node_candidate *source) __asm__("FUN_004291a0");
void __cdecl strip_operators(ccm1q_node_candidate *expression) __asm__("FUN_00421a29");

void __cdecl strip_operators(ccm1q_node_candidate *expression)
{
  ccm1q_type_header_candidate saved_type; // [esp+Ch] [ebp-10h] BYREF
  ccm1q_node_candidate *destination; // [esp+14h] [ebp-8h]
  int opcode_0a; // [esp+18h] [ebp-4h]

  if ( expression )
  {
    while ( 1 )
    {
      opcode_0a = (char)expression->opcode_0a;
      if ( (backend_opcode_class_flags[opcode_0a] & 2) != 0 )
        ccm_template_error(str_noside);
      if ( (backend_opcode_class_flags[opcode_0a] & 0x84) == 0 && opcode_0a != 92 && opcode_0a != 93 )
        break;
      destination = expression;
      if ( opcode_0a == 92 )
      {
        expression->opcode_0a = 72;
        *(_DWORD *)(destination->high_or_right_20 + 28) = -*(_DWORD *)(destination->high_or_right_20 + 28);
      }
      else
      {
        copy_words8((_DWORD *)&saved_type, (_DWORD *)&expression->type_00);
        copy_words48(destination, (ccm1q_node_candidate *)destination->value_or_left_1c);
        copy_words8((_DWORD *)&destination->type_00, (_DWORD *)&saved_type);
      }
    }
    if ( (backend_opcode_class_flags[opcode_0a] & 0x10) == 0 )
    {
      strip_operators((ccm1q_node_candidate *)expression->value_or_left_1c);
      if ( (backend_opcode_class_flags[opcode_0a] & 0x20) == 0 )
      {
        strip_operators((ccm1q_node_candidate *)expression->high_or_right_20);
        if ( (backend_opcode_class_flags[opcode_0a] & 0x40) == 0 )
          strip_operators((ccm1q_node_candidate *)expression->third_or_mode_24);
      }
    }
  }
}
