/* 00435880 unmark_parameters (READ: the function type's parameter records (ccm_function_descriptor, next_parameter_record) lose flag 8, up to one of class 115) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
unsigned int __cdecl unmark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00435880");

unsigned int __cdecl unmark_parameters(SdsTypeHeaderCandidate *type_header)
{
  unsigned int result; // eax
  SdsNominalRecordCandidate *parameter_record; // [esp+Ch] [ebp-8h]
  SdsNominalRecordCandidate *cursor; // [esp+10h] [ebp-4h] BYREF

  result = ccm_function_descriptor(type_header);
  for ( cursor = (SdsNominalRecordCandidate *)result; cursor; result = (unsigned int)next_parameter_record(&cursor, &cursor) )
  {
    parameter_record = cursor;
    cursor->flags_08 &= ~8u;
    result = parameter_record->record_class_14;
    if ( result == 115 )
      break;
  }
  return result;
}
