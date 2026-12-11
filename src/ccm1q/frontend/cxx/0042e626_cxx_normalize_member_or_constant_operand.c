/* 0042e626 cxx_normalize_member_or_constant_operand (READ: IDA. Rewrites an indirect member reference or a constant symbol into the expression used by the backend. Its three callers discard EAX.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl cxx_resolve_member_from_implicit_object(SdsNodeCandidate *operand) __asm__("FUN_0045c175");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern char second_frame_used __asm__("DAT_004a2798");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
void __cdecl cxx_normalize_member_or_constant_operand(SdsNodeCandidate **operand_slot) __asm__("FUN_0042e626");

void __cdecl cxx_normalize_member_or_constant_operand(SdsNodeCandidate **operand_slot)
{
  SdsNodeCandidate *indirection = *operand_slot;
  if ( indirection->opcode != 19 )
    return;

  SdsNodeCandidate *address = (SdsNodeCandidate *)indirection->value_or_left_1c;
  if ( address->opcode == 12 && derivation_has_kind16(&address->type_header) )
  {
    SdsNodeCandidate *member = cxx_resolve_member_from_implicit_object(address);
    if ( member->opcode == 8 )
      *operand_slot = member;
    else
      indirection->value_or_left_1c = (unsigned int)member;
    return;
  }

  if ( address->opcode != 9 && address->opcode != 12 )
  {
    if ( !second_frame_used || address->opcode != 72 )
      return;
    address = (SdsNodeCandidate *)address->value_hi_or_right_20;
    if ( address->opcode != 12 )
      return;
  }

  SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)address->value_or_left_1c;
  if ( symbol->record_class_14 == 'g' )
  {
    SdsTypeHeaderCandidate type;
    copy_words8((_DWORD *)&type, (const _DWORD *)&symbol->type_header_18);
    *operand_slot = make_typed_constant(*(_DWORD *)&symbol->flags_04, (_DWORD *)&type);
  }
}
