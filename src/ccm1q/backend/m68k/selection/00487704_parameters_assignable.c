/* 00487704 parameters_assignable (READ: two parameter chains compared pairwise by types_assignable (mode 8 leading names, 0x02 retries)) */
/* IDA 00487704. When bit 7 of the +0x07 parameter byte is set on either side, the assignability check returns
 * true without walking the parameters. */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004b4bf4[] __asm__("DAT_004b4bf4");
extern char ccm1q_ref_004b4bfc[] __asm__("DAT_004b4bfc");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern int __cdecl types_assignable(_DWORD *a1, _DWORD *a2, int a3) __asm__("FUN_004871ea");
extern char ccm1q_ref_004b4c04[] __asm__("DAT_004b4c04");
BOOL __cdecl parameters_assignable(SdsNominalRecordCandidate *target_cursor, SdsNominalRecordCandidate *source_cursor, int mode) __asm__("FUN_00487704");

BOOL __cdecl parameters_assignable(SdsNominalRecordCandidate *target_cursor, SdsNominalRecordCandidate *source_cursor, int mode)
{
  SdsTypeHeaderCandidate source; // [esp+Ch] [ebp-20h] BYREF
  SdsTypeHeaderCandidate type_header; // [esp+14h] [ebp-18h] BYREF
  int target_variadic; // [esp+1Ch] [ebp-10h]
  SdsNominalRecordCandidate *leading_record; // [esp+20h] [ebp-Ch]
  SdsNominalRecordCandidate *record; // [esp+24h] [ebp-8h]
  BOOL leading_names; // [esp+28h] [ebp-4h]

  if ( !target_cursor || !source_cursor )
    return 1;
  if ( (target_cursor->unknown_07 & 0x80u) != 0 || (source_cursor->unknown_07 & 0x80u) != 0 )
    return 1;
  if ( (target_cursor->flags_04 & 1) == 0 && (source_cursor->flags_04 & 1) == 0 )
    return 1;
  leading_names = (mode & 8) != 0;
  leading_record = nullptr;
  while ( 1 )
  {
    record = *next_parameter_record(&target_cursor, &target_cursor);
    if ( record->record_class_14 == 115 )
      break;
    if ( leading_names )
    {
      if ( !lib_strcmp(record->name_prefix_30, ccm1q_ref_004b4bf4) )
      {
        leading_record = target_cursor;
        record = *next_parameter_record(&target_cursor, &target_cursor);
        if ( record->record_class_14 == 115 )
          break;
      }
    }
    if ( (*next_parameter_record(&source_cursor, &source_cursor))->record_class_14 == 115 )
      return 0;
    if ( leading_names && !lib_strcmp(source_cursor->name_prefix_30, ccm1q_ref_004b4bfc) )
    {
      if ( (mode & 1) != 0
        && leading_record
        && ((source_cursor->type_header_18.kind_qualifiers & 0xC0 ^ leading_record->type_header_18.kind_qualifiers) & 0xC0) != 0 )
      {
        return 0;
      }
      if ( (*next_parameter_record(&source_cursor, &source_cursor))->record_class_14 == 115 )
        return 0;
    }
    leading_names = 0;
    copy_words8(&type_header, &target_cursor->type_header_18.kind_qualifiers);
    copy_words8(&source, &source_cursor->type_header_18.kind_qualifiers);
    if ( !types_assignable(&type_header, &source, mode & 0xFFFFFFF5) )
    {
      if ( (mode & 2) == 0 )
        return 0;
      if ( type_header.derivation_count
        || source.derivation_count
        || !types_assignable(&type_header, &source, mode & 0xFFFFFFFE) )
      {
        if ( type_header.derivation_count == 1
          && (ccm_derivation_kind(&type_header) & 8) != 0
          && !source.derivation_count )
        {
          ccm_header_base_step(&type_header, &type_header);
        }
        else
        {
          if ( source.derivation_count != 1
            || (ccm_derivation_kind(&source) & 8) == 0
            || type_header.derivation_count )
          {
            return 0;
          }
          ccm_header_base_step(&source, &source);
        }
        if ( !types_assignable(&type_header, &source, mode) )
          return 0;
      }
    }
  }
  target_variadic = *(_DWORD *)&record->flags_04 & 1;
  record = *next_parameter_record(&source_cursor, &source_cursor);
  if ( leading_names && record->record_class_14 != 115 && !lib_strcmp(record->name_prefix_30, ccm1q_ref_004b4c04) )
  {
    if ( (mode & 1) != 0
      && leading_record
      && ((source_cursor->type_header_18.kind_qualifiers & 0xC0 ^ leading_record->type_header_18.kind_qualifiers) & 0xC0) != 0 )
    {
      return 0;
    }
    record = *next_parameter_record(&source_cursor, &source_cursor);
  }
  return record->record_class_14 == 115 && (*(_DWORD *)&record->flags_04 & 1) == target_variadic;
}
