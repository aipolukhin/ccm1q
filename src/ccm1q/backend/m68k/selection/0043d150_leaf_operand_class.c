/* 0043d150 leaf_operand_class (READ: opt_2b leaf classes -2/-1/16/17/19 for CONST, VARIABLE (marked 0x800000), REG (frame registers), 12/13 entries) */
#include "ccm1q_raw.h"
extern char opt_2b __asm__("DAT_004be66b");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern char opt_61 __asm__("DAT_004be6a1");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern int frame_register __asm__("DAT_004bc7bc");
extern char second_frame_used __asm__("DAT_004a2798");
extern int second_frame_register __asm__("DAT_004bc7fc");
extern char third_frame_used __asm__("DAT_004a2794");
extern int third_frame_register __asm__("DAT_004bc76c");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
int __cdecl leaf_operand_class(SdsNodeCandidate *node, void **payload_output) __asm__("FUN_0043d150");

int __cdecl leaf_operand_class(SdsNodeCandidate *node, void **payload_output)
{
  int result; // eax
  int type_class; // [esp+10h] [ebp-18h]
  unsigned int entry; // [esp+1Ch] [ebp-Ch]
  signed __int8 opcode; // [esp+20h] [ebp-8h]
  unsigned int register_value; // [esp+24h] [ebp-4h]

  if ( payload_output )
    *payload_output = nullptr;
  opcode = node->opcode;
  if ( !opt_2b || (backend_opcode_class_flags[opcode] & 0x10) == 0 )
    return -2;
  switch ( opcode )
  {
    case 8:
      if ( (node->flags_candidate & 8) != 0 )
      {
        result = -2;
      }
      else if ( opt_61 )
      {
        result = -1;
      }
      else if ( ccm_header_is_integer(&node->type_header)
             && ((BOOL (__cdecl *)(int, int))((char *)fits_unsigned
                                            + (((char *)fits_signed
                                              - (char *)fits_unsigned)
                                             & (((node->type_header.kind_qualifiers & 0x20) != 0) - 1))))(
                  node->value_or_left_1c,
                  16) )
      {
        result = -1;
      }
      else if ( !header_is_pointer(&node->type_header) || node->value_or_left_1c )
      {
        result = 16;
      }
      else
      {
        result = -1;
      }
      break;
    case 9:
      if ( ccm_source_lookup((SdsSourceVariableAnalysisCandidate *)node->value_or_left_1c, 1, 0) )
        return -2;
      if ( payload_output )
        *payload_output = (void *)node->value_or_left_1c;
      *(_DWORD *)(node->value_or_left_1c + 8) |= 0x800000u;
      result = 19;
      break;
    case 10:
      register_value = node->value_or_left_1c;
      if ( frame_register != register_value
        && (!second_frame_used || second_frame_register != register_value)
        && (!third_frame_used || third_frame_register != register_value) )
      {
        return -2;
      }
      result = -1;
      break;
    case 12:
    case 13:
      entry = node->value_or_left_1c;
      if ( !*(_DWORD *)(entry + 12) || (*(_BYTE *)(entry + 8) & 0x40) != 0 && *(_BYTE *)(entry + 48) )
      {
        if ( payload_output )
          *payload_output = (void *)node->value_or_left_1c;
        type_class = backend_type_class(&node->type_header);
        if ( type_class >= 20 && type_class <= 21 )
          result = 17;
        else
          result = 16;
      }
      else
      {
        result = -2;
      }
      break;
    default:
      return -2;
  }
  return result;
}
