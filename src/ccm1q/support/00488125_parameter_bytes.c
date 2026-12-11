/* 00488125 parameter_bytes (READ: the bytes a function's parameters take (the "called" mode's RTD count, parse_parameter_list for a descriptor in mode 3; fcnargmrg and fcnargtyp compare it with the descriptor's count field (word & 0x1fffc) >> 2): each parameter record (next_parameter_record) up to the end symbol (class 115), its type (copy_words8; int, kind 4, for none) laid out as a parameter (allocate_member_offset mode 3, no declaration) into the byte count. Was count_descriptor_arguments (INFERRED from its callers while a trap stub). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
int __cdecl parameter_bytes(SdsNominalRecordCandidate *descriptor) __asm__("FUN_00488125");

int __cdecl parameter_bytes(SdsNominalRecordCandidate *descriptor)
{
  SdsTypeHeaderCandidate type_header; // [esp+10h] [ebp-14h] BYREF
  SdsNominalRecordCandidate *record; // [esp+18h] [ebp-Ch]
  SdsNominalRecordCandidate *cursor; // [esp+1Ch] [ebp-8h] BYREF
  int byte_count; // [esp+20h] [ebp-4h] BYREF

  byte_count = 0;
  cursor = descriptor;
  while ( 1 )
  {
    record = *next_parameter_record(&cursor, &cursor);
    if ( record->record_class_14 == 115 )
      break;
    copy_words8(&type_header, &record->type_header_18.kind_qualifiers);
    if ( !type_header.kind_qualifiers )
      type_header.kind_qualifiers = 4;
    allocate_member_offset(&byte_count, &type_header, 3, nullptr);
  }
  return byte_count;
}
