/* 0045a44b find_argument_sequence (READ: finds the ARGUMENT_SEQUENCE (48) node to split) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl pushes_flagged_40(_DWORD) __asm__("FUN_0045a60e");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern _DWORD __cdecl float_classes_allowed(int, int, int) __asm__("FUN_00471255");
int __cdecl find_argument_sequence(int expression_address, _BYTE *conflict) __asm__("FUN_0045a44b");

int __cdecl find_argument_sequence(int expression_address, _BYTE *conflict)
{
  SdsNodeCandidate *expression = (SdsNodeCandidate *)expression_address;
  _BYTE discarded_conflict; // [esp+Ch] [ebp-24h] BYREF
  int left_sequence; // [esp+10h] [ebp-20h]
  _BYTE right_conflict; // [esp+14h] [ebp-1Ch] BYREF
  int right_sequence; // [esp+18h] [ebp-18h]
  _BYTE left_conflict; // [esp+1Ch] [ebp-14h] BYREF
  int right_type_class; // [esp+20h] [ebp-10h]
  int left_type_class; // [esp+24h] [ebp-Ch]
  int opcode; // [esp+2Ch] [ebp-4h]

  *conflict = 0;
  if ( !expression )
    return 0;
  opcode = (signed char)expression->opcode;
  if ( opcode == 48 )
  {
    if ( pushes_flagged_40(expression->value_or_left_1c) )
      return 0;
    else
      return expression_address;
  }
  if ( (backend_opcode_class_flags[opcode] & 0x20) != 0 )
    return find_argument_sequence(expression->value_or_left_1c, conflict);
  if ( (backend_opcode_class_flags[opcode] & 0x40) == 0 )
  {
    if ( opcode == 96 || opcode == 97 )
      return find_argument_sequence(expression->value_or_left_1c, &discarded_conflict);
    return 0;
  }
  left_type_class = backend_type_class(&((SdsNodeCandidate *)expression->value_or_left_1c)->type_header);
  right_type_class = backend_type_class(&((SdsNodeCandidate *)expression->value_hi_or_right_20)->type_header);
  if ( !float_classes_allowed(opcode, left_type_class, right_type_class) )
    return 0;
  if ( opcode == 49 )
  {
    right_sequence = 0;
    right_conflict = 0;
  }
  else
  {
    right_sequence = find_argument_sequence(expression->value_hi_or_right_20, &right_conflict);
  }
  left_sequence = find_argument_sequence(expression->value_or_left_1c, &left_conflict);
  *conflict = left_conflict | right_conflict;
  if ( !right_sequence && !right_conflict )
    return left_sequence;
  if ( !left_sequence && !left_conflict )
    return right_sequence;
  *conflict = 1;
  return 0;
}
