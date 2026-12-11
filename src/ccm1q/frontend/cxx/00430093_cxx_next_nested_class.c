/* 00430093 cxx_next_nested_class (READ: IDA. Enumerates complete nested class and union declarations, skipping member and parameter sequences.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
SdsNominalRecordCandidate *__cdecl cxx_next_nested_class(SdsNominalRecordCandidate *parent_class, SdsNominalRecordCandidate *nested_cursor) __asm__("FUN_00430093");

SdsNominalRecordCandidate *__cdecl cxx_next_nested_class(SdsNominalRecordCandidate *parent_class, SdsNominalRecordCandidate *nested_cursor)
{
  if ( nested_cursor )
  {
    do
      next_member_record(&nested_cursor, &nested_cursor);
    while ( nested_cursor && nested_cursor->record_class_14 == 'b' );
  }
  else
    nested_cursor = parent_class;

  if ( !nested_cursor )
    return nullptr;
  while ( (nested_cursor = nested_cursor->next) )
  {
    switch ( nested_cursor->record_class_14 )
    {
      case 'r':
        while ( (*next_parameter_record(&nested_cursor, &nested_cursor))->record_class_14 != 's' )
          ;
        break;
      case 't':
      case 'v':
        if ( !(nested_cursor->flags_08 & 0x4000)
            && (*(_DWORD *)&nested_cursor->flags_04 || !nested_cursor->type_header_18.kind_qualifiers) )
          return nested_cursor;
        break;
      case 'u':
      case 'w':
        return nullptr;
    }
  }
  return nullptr;
}
