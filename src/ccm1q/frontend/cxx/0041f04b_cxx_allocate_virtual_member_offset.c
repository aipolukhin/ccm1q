/* 0041f04b cxx_allocate_virtual_member_offset (READ: IDA. Aligns the next offset, advances it by the occupied size, and returns the original offset for this member.) */
#include "ccm1q_raw.h"
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern char opt_36 __asm__("DAT_004be676");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
int __cdecl cxx_allocate_virtual_member_offset(int *next_offset, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0041f04b");

int __cdecl cxx_allocate_virtual_member_offset(int *next_offset, SdsTypeHeaderCandidate *type_header)
{
  SdsNominalRecordCandidate *class_record;
  int occupied_bytes;
  int aligned_offset;
  SdsNominalRecordCandidate *record;
  int alignment_mask;

  alignment_mask = type_alignment(type_header);
  if ( opt_36 && alignment_mask == 4 )
    alignment_mask = 2;
  --alignment_mask;
  while ( (*next_offset & alignment_mask) != 0 )
    ++*next_offset;
  aligned_offset = *next_offset;
  occupied_bytes = backend_type_size_bytes(type_header);
  if ( !type_header->derivation_count && type_header->kind_qualifiers == 10 )
  {
    class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
    record = next_base_class_record(class_record);
    if ( record )
    {
      while ( 1 )
      {
        next_member_record(&record, &record);
        if ( !record || record->record_class_14 != 98 )
          break;
        if ( !lib_strcmp(str_vbst, record->name_prefix_30) )
        {
          occupied_bytes = *(_DWORD *)&record->flags_04;
          break;
        }
      }
    }
  }
  *next_offset += occupied_bytes;
  return aligned_offset;
}
