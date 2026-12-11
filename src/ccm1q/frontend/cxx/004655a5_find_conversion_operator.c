/* 004655a5 find_conversion_operator (READ: a class's conversion operator: its member functions with flag 0x10 ranked by the callback (best first, ties counted), then recursively its base classes (next_base_class_record, 0041d6b2 access); ambiguous (two or more) in *ambiguous_out; the operator or NULL. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *) __asm__("FUN_0041d6b2");
SdsNominalRecordCandidate *__cdecl find_conversion_operator(SdsNominalRecordCandidate *class_record, int (__cdecl *rank_callback)(SdsNominalRecordCandidate *), _DWORD *ambiguous_out, int access_class, int access_flags) __asm__("FUN_004655a5");

SdsNominalRecordCandidate *__cdecl find_conversion_operator(
        SdsNominalRecordCandidate *class_record,
        int (__cdecl *rank_callback)(SdsNominalRecordCandidate *),
        _DWORD *ambiguous_out,
        int access_class,
        int access_flags)
{
  int candidate_count; // [esp+14h] [ebp-1Ch]
  int rank; // [esp+18h] [ebp-18h]
  SdsNominalRecordCandidate *base_operator; // [esp+1Ch] [ebp-14h]
  SdsNominalRecordCandidate *best_operator; // [esp+20h] [ebp-10h]
  SdsNominalRecordCandidate *member; // [esp+24h] [ebp-Ch]
  unsigned int base_descriptor; // [esp+28h] [ebp-8h]
  SdsNominalRecordCandidate *cursor; // [esp+2Ch] [ebp-4h] BYREF

  candidate_count = 0;
  best_operator = nullptr;
  *ambiguous_out = 0;
  cursor = class_record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class_14 != 98 )
      break;
    if ( header_is_function(&cursor->type_header_18) && (member->flags_06 & 0x10) != 0 )
    {
      rank = rank_callback(cursor);
      if ( rank <= 0 )
      {
        if ( !rank )
        {
          ++candidate_count;
          if ( !best_operator )
            best_operator = cursor;
        }
      }
      else
      {
        candidate_count = 1;
        best_operator = cursor;
      }
    }
  }
  if ( candidate_count < 2 )
  {
    cursor = class_record;
    while ( 1 )
    {
      cursor = next_base_class_record(cursor);
      if ( !cursor )
        break;
      base_descriptor = ccm_function_descriptor(&cursor->type_header_18);
      if ( !cxx_visit_base_once((SdsNominalRecordCandidate *)base_descriptor, (SdsNominalRecordCandidate **)access_class, (int *)access_flags) )
      {
        base_operator = (SdsNominalRecordCandidate *)find_conversion_operator(base_descriptor, rank_callback, ambiguous_out, access_class, access_flags);
        if ( base_operator )
        {
          if ( !best_operator )
            best_operator = base_operator;
          if ( *ambiguous_out )
            return best_operator;
          if ( candidate_count && lib_strcmp(best_operator->name_prefix_30, base_operator->name_prefix_30) )
          {
            *ambiguous_out = 1;
            return best_operator;
          }
          candidate_count = 1;
        }
      }
    }
    return best_operator;
  }
  else
  {
    *ambiguous_out = 1;
    return best_operator;
  }
}
