/* 004870a2 next_parameter_record (READ: the next parameter record of a prototype (bcall)) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");

SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start)
{
  *cursor = *start;
LABEL_2:
  while ( 2 )
  {
    *cursor = (*cursor)->next;
    if ( !*cursor )
      return cursor;
    switch ( (*cursor)->record_class_14 )
    {
      case '`':
      case 'a':
      case 'f':
      case 's':
        return cursor;
      case 'r':
        break;
      case 't':
      case 'v':
      case 'x':
        while ( (*next_member_record(cursor, cursor))->record_class_14 == 98 )
          ;
        continue;
      default:
        continue;
    }
    break;
  }
  while ( 1 )
  {
    next_parameter_record(cursor, cursor);
    if ( !*cursor )
      return cursor;
    if ( (*cursor)->record_class_14 == 115 )
      goto LABEL_2;
  }
}
