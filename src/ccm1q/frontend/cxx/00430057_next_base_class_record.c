/* 00430057 next_base_class_record (READ: the record after the given one when its class is 104 (a base class entry), else NULL. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");

SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record)
{
  struct SdsNominalRecordCandidate *next_record; // [esp+14h] [ebp+8h]

  next_record = record->next;
  if ( next_record && next_record->record_class_14 == 104 )
    return next_record;
  else
    return nullptr;
}
