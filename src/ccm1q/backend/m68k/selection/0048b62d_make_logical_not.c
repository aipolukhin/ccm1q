/* 0048b62d make_logical_not (READ: unary token 12 (!); eval_en opcode 18) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *a1) __asm__("FUN_004899a0");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern void __cdecl cxx_lower_member_pointer_condition(SdsNodeCandidate **) __asm__("FUN_0045d2cd");
extern BOOL __cdecl derivation_has_kind16(int a1) __asm__("FUN_0042f5bd");
extern _DWORD __cdecl make_unary_node(char, _BYTE *, void *) __asm__("FUN_0040b670");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern _DWORD __cdecl constant_is_nonzero(_BYTE *) __asm__("FUN_0048b53d");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_test_non_scalar_type[] __asm__("s_cannot_test_non-scalar_type_004b4dd0");
extern int __cdecl make_int_constant(int a1) __asm__("FUN_0045535c");
extern _DWORD __cdecl header_is_scalar(_BYTE *) __asm__("FUN_00485cd7");
int __cdecl make_logical_not(_BYTE *operand) __asm__("FUN_0048b62d");

int __cdecl make_logical_not(_BYTE *operand)
{
  int constant_nonzero; // eax
  _DWORD *negated_comma_right; // eax
  int negated_false_arm; // eax
  _DWORD *negated_true_arm; // [esp+10h] [ebp-10h]
  int decayed_node; // [esp+1Ch] [ebp-4h]
  _BYTE *folded_constant; // [esp+1Ch] [ebp-4h]
  _DWORD *conditional_node; // [esp+1Ch] [ebp-4h]

  operand = decay_operand(operand);
  decayed_node = (int)operand;
  if ( header_is_scalar(operand) )
  {
    if ( *(_BYTE *)(decayed_node + 10) != 8 || (*(_WORD *)(decayed_node + 8) & 8) != 0 )
    {
      switch ( *(_BYTE *)(decayed_node + 10) )
      {
        case 0x12:
          *((_DWORD *)operand + 9) ^= 1u;
          break;
        case 0x31:
          negated_comma_right = (_DWORD *)make_logical_not(*(_DWORD *)(decayed_node + 32));
          *((_DWORD *)operand + 8) = negated_comma_right;
          copy_words8(operand, negated_comma_right);
          break;
        case 0x60:
        case 0x61:
          negated_true_arm = (_DWORD *)make_logical_not(*((_DWORD *)operand + 8));
          negated_false_arm = make_logical_not(*((_DWORD *)operand + 9));
          conditional_node = operand;
          *((_DWORD *)operand + 8) = negated_true_arm;
          conditional_node[9] = negated_false_arm;
          copy_words8(conditional_node, negated_true_arm);
          break;
        default:
          if ( derivation_has_kind16(decayed_node) )
            cxx_lower_member_pointer_condition((SdsNodeCandidate **)&operand);
          operand = (_BYTE *)make_unary_node(18, operand, &int_type_header);
          *((_DWORD *)operand + 9) = 1;
          break;
      }
    }
    else
    {
      constant_nonzero = constant_is_nonzero(operand);
      folded_constant = operand;
      *operand = 4;
      folded_constant[1] = 0;
      if ( constant_nonzero )
        *((_DWORD *)folded_constant + 7) = 0;
      else
        *((_DWORD *)folded_constant + 7) = 1;
    }
    return (int)operand;
  }
  else
  {
    ccm_raw_template_message(str_cannot_test_non_scalar_type);
    return make_int_constant(0);
  }
}
