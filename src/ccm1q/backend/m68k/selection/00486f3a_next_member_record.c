/* 00486f3a next_member_record (READ: the next member record of a descriptor chain (classes 98/117/119/121; 114 nested records skipped to 115)) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern char opt_50_dialect __asm__("DAT_004be690");
SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");

SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start)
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
      case 'b':
      case 'u':
      case 'w':
      case 'y':
        return cursor;
      case 'r':
        while ( 1 )
        {
          next_parameter_record(cursor, cursor);
          if ( !*cursor )
            return cursor;
          if ( (*cursor)->record_class_14 == 115 )
            goto LABEL_2;
        }
      case 't':
      case 'v':
      case 'x':
        if ( opt_50_dialect && ((*cursor)->flags_08 & 0x4000) != 0 )
          continue;
        break;
      default:
        continue;
    }
    break;
  }
  while ( 1 )
  {
    next_member_record(cursor, cursor);
    if ( !*cursor )
      return cursor;
    if ( (*cursor)->record_class_14 != 98 )
      goto LABEL_2;
  }
}
