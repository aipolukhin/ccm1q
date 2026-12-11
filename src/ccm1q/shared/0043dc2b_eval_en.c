/* 0043dc2b eval_en (BINARY_PREFIX: strings eval_en - ...) */
#include "ccm1q_raw.h"
extern BOOL __cdecl fold_constant_node(const SdsNodeCandidate *node) __asm__("FUN_0043e1fe");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern char no_pointer_scaling __asm__("DAT_004bd6d6");
extern SdsNodeCandidate *__cdecl make_assignment(int a1, _BYTE *a2, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern BOOL __cdecl is_reference_expression(int a1) __asm__("FUN_0043d9d5");
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *a1, SdsNodeCandidate *node, SdsNodeCandidate *a3) __asm__("FUN_004101bc");
extern SdsNodeCandidate *__cdecl ccm1q_node_construct(int a1, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040e67a");
extern SdsNodeCandidate *__cdecl ccm1q_construct_86_91(int a1, SdsNodeCandidate *a2, SdsNodeCandidate *node) __asm__("FUN_0040dc5e");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_eval_en_unknown_binary_op[] __asm__("s_eval_en:_unknown_binary_op_004a65b8");
extern SdsNodeCandidate *__cdecl make_negate(SdsNodeCandidate *node) __asm__("FUN_0048b28d");
extern SdsNodeCandidate *__cdecl make_complement(SdsNodeCandidate *node) __asm__("FUN_0048b447");
extern int __cdecl make_logical_not(_BYTE *) __asm__("FUN_0048b62d");
extern char str_eval_en_unknown_unary_op[] __asm__("s_eval_en:_unknown_unary_op_004a659c");
BOOL __cdecl eval_en(int folded_expression) __asm__("FUN_0043dc2b");

BOOL __cdecl eval_en(int folded_expression)
{
  BOOL result; // eax
  _BYTE *inner_not; // eax
  SdsNodeCandidate *assignment_node; // eax
  SdsNodeCandidate *conditional_node; // [esp+18h] [ebp-50h]
  int condition_constant; // [esp+1Ch] [ebp-4Ch]
  _BYTE *condition; // [esp+20h] [ebp-48h]
  SdsNodeCandidate *false_operand; // [esp+28h] [ebp-40h]
  SdsNodeCandidate *true_operand; // [esp+2Ch] [ebp-3Ch]
  SdsNodeCandidate *assignment_converted; // [esp+30h] [ebp-38h]
  int binary_rebuilt; // [esp+34h] [ebp-34h]
  int left_constant; // [esp+38h] [ebp-30h]
  SdsNodeCandidate *left_operand; // [esp+3Ch] [ebp-2Ch]
  int right_constant; // [esp+40h] [ebp-28h]
  SdsNodeCandidate *right_operand; // [esp+44h] [ebp-24h]
  SdsNodeCandidate *binary_node; // [esp+48h] [ebp-20h]
  SdsNodeCandidate *binary_converted; // [esp+48h] [ebp-20h]
  int unary_rebuilt; // [esp+4Ch] [ebp-1Ch]
  SdsNodeCandidate *unary_operand; // [esp+50h] [ebp-18h]
  SdsNodeCandidate *unary_node; // [esp+54h] [ebp-14h]
  SdsNodeCandidate *unary_converted; // [esp+54h] [ebp-14h]
  SdsTypeHeaderCandidate type_header; // [esp+58h] [ebp-10h] BYREF
  BOOL result_is_void; // [esp+60h] [ebp-8h]
  int expression_opcode; // [esp+64h] [ebp-4h]

  if ( !folded_expression )
    return 0;
  expression_opcode = *(char *)(folded_expression + 10);
  if ( (backend_opcode_class_flags[expression_opcode] & 0x10) != 0 )
    return fold_constant_node((const SdsNodeCandidate *)folded_expression);
  copy_words8(&type_header, (_DWORD *)folded_expression);
  result_is_void = header_is_void(&type_header);
  if ( opt_50_dialect && derivation_has_kind8(&type_header) )
    return 0;
  if ( (backend_opcode_class_flags[expression_opcode] & 0x20) == 0 || (backend_opcode_class_flags[expression_opcode] & 0x84) != 0 )
  {
    if ( (backend_opcode_class_flags[expression_opcode] & 0x40) == 0 || (backend_opcode_class_flags[expression_opcode] & 0x84) != 0 )
    {
      if ( (backend_opcode_class_flags[expression_opcode] & 0x40) != 0 && (backend_opcode_class_flags[expression_opcode] & 4) != 0 )
      {
        eval_en(*(_DWORD *)(folded_expression + 28));
        if ( !eval_en(*(_DWORD *)(folded_expression + 32)) || result_is_void )
        {
          return 0;
        }
        else
        {
          switch ( expression_opcode )
          {
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case 'C':
            case 'D':
            case 'E':
            case 'F':
            case 'G':
              if ( is_reference_expression(*(_DWORD *)(folded_expression + 28)) )
              {
                no_pointer_scaling = 1;
                assignment_node = make_assignment(expression_opcode, *(_BYTE **)(folded_expression + 28), *(SdsNodeCandidate **)(folded_expression + 32));
                no_pointer_scaling = 0;
                assignment_converted = backend_convert_expression_type(assignment_node, &type_header);
                copy_words48((ccm1q_node_candidate *)folded_expression, (const ccm1q_node_candidate *)assignment_converted);
              }
              result = fold_constant_node((const SdsNodeCandidate *)folded_expression);
              break;
            default:
              return 0;
          }
        }
      }
      else if ( expression_opcode == 96 || expression_opcode == 97 )
      {
        condition = *(_BYTE **)(folded_expression + 28);
        true_operand = *(SdsNodeCandidate **)(folded_expression + 32);
        false_operand = *(SdsNodeCandidate **)(folded_expression + 36);
        condition_constant = eval_en((int)condition);
        eval_en((int)true_operand);
        eval_en((int)false_operand);
        if ( !condition_constant || result_is_void )
        {
          return 0;
        }
        else
        {
          conditional_node = make_conditional(condition, true_operand, false_operand);
          copy_words48((ccm1q_node_candidate *)folded_expression, (const ccm1q_node_candidate *)conditional_node);
          return fold_constant_node((const SdsNodeCandidate *)folded_expression);
        }
      }
      else
      {
        return 0;
      }
    }
    else
    {
      left_operand = *(SdsNodeCandidate **)(folded_expression + 28);
      right_operand = *(SdsNodeCandidate **)(folded_expression + 32);
      left_constant = eval_en((int)left_operand);
      right_constant = eval_en((int)right_operand);
      if ( !left_constant && !right_constant || expression_opcode != 49 && result_is_void )
        return 0;
      switch ( expression_opcode )
      {
        case '0':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case ':':
        case ';':
        case '@':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'L':
        case 'M':
        case '\\':
        case ']':
          binary_rebuilt = 0;
          break;
        case '1':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
          no_pointer_scaling = 1;
          binary_rebuilt = 1;
          binary_node = ccm1q_node_construct(expression_opcode, left_operand, right_operand);
          no_pointer_scaling = 0;
          break;
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '[':
          binary_rebuilt = 1;
          binary_node = ccm1q_construct_86_91(expression_opcode, left_operand, right_operand);
          break;
        default:
          ccm_template_error(str_eval_en_unknown_binary_op);
          break;
      }
      if ( binary_rebuilt )
      {
        binary_converted = backend_convert_expression_type(binary_node, &type_header);
        copy_words48((ccm1q_node_candidate *)folded_expression, (const ccm1q_node_candidate *)binary_converted);
        *(_DWORD *)(folded_expression + 12) = 0;
        return fold_constant_node((const SdsNodeCandidate *)folded_expression);
      }
      else
      {
        return 0;
      }
    }
  }
  else
  {
    unary_operand = *(SdsNodeCandidate **)(folded_expression + 28);
    if ( !eval_en((int)unary_operand) || result_is_void )
      return 0;
    switch ( expression_opcode )
    {
      case 16:
        unary_rebuilt = 1;
        unary_node = make_negate(unary_operand);
        break;
      case 17:
        unary_rebuilt = 1;
        unary_node = make_complement(unary_operand);
        break;
      case 18:
        unary_rebuilt = 1;
        if ( *(_DWORD *)(folded_expression + 36) )
        {
          unary_node = (SdsNodeCandidate *)make_logical_not(unary_operand);
        }
        else
        {
          inner_not = (_BYTE *)make_logical_not(unary_operand);
          unary_node = (SdsNodeCandidate *)make_logical_not(inner_not);
        }
        break;
      case 19:
      case 28:
      case 29:
      case 30:
      case 31:
      case 32:
      case 33:
      case 34:
      case 40:
        unary_rebuilt = 0;
        break;
      case 25:
        unary_rebuilt = 1;
        unary_node = unary_operand;
        break;
      default:
        ccm_template_error(str_eval_en_unknown_unary_op);
        break;
    }
    if ( unary_rebuilt )
    {
      unary_converted = backend_convert_expression_type(unary_node, &type_header);
      copy_words48((ccm1q_node_candidate *)folded_expression, (const ccm1q_node_candidate *)unary_converted);
      *(_DWORD *)(folded_expression + 12) = 0;
      return fold_constant_node((const SdsNodeCandidate *)folded_expression);
    }
    else
    {
      return 0;
    }
  }
  return result;
}
