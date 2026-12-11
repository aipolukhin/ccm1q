/* 0041ed9b cxx_place_virtual_base_members (READ: IDA. Adds the virtual-base start marker, records each virtual base once and allocates its object offset.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern int allocation_size __asm__("DAT_004bdc20");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern char str_vboa[] __asm__("s_:vboa_004a3fa8");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl cxx_allocate_virtual_member_offset(int *, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0041f04b");
extern int __cdecl cxx_needs_virtual_base_offset_slot(const SdsNominalRecordCandidate *) __asm__("FUN_0041f039");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
void __cdecl cxx_place_virtual_base_members(SdsNominalRecordCandidate *root_class, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041ed9b");

void __cdecl cxx_place_virtual_base_members(
        SdsNominalRecordCandidate *root_class,
        SdsNominalRecordCandidate **visited,
        int *count)
{
  SdsNominalRecordCandidate *result;
  int extra_slot_offset;
  int virtual_base_offset;
  int inserted_record;
  SdsTypeHeaderCandidate member_type;
  _DWORD *record_words;
  SdsNominalRecordCandidate *base;
  SdsNominalRecordCandidate *record;

  record = root_class;
  while ( 1 )
  {
    result = next_base_class_record(record);
    record = result;
    if ( !result )
      break;
    base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record->type_header_18);
    cxx_place_virtual_base_members(base, visited, count);
    if ( (record->flags_08 & 0x2000000) != 0 && !cxx_visit_base_once(base, visited, count) )
    {
      if ( *count == 1 )
      {
        record_words = (_DWORD *)*ccm_create_internal_symbol(&inserted_record, str_vbst, 98, 0);
        record_words[1] = allocation_size;
        record_words[2] |= 8u;
        cxx_current_class->flags_08 &= ~0x2000000u;
        cxx_current_class->flags_08 |= 0x4000000u;
      }
      if ( (base->flags_08 & 0x10) != 0 )
      {
        if ( cxx_needs_virtual_base_offset_slot(base) )
        {
          record_words = (_DWORD *)*ccm_create_internal_symbol(&inserted_record, str_vboa, 98, 0);
          member_type.kind_qualifiers = 5;
          member_type.derivation_count = 0;
          copy_words8(record_words + 6, &member_type);
          extra_slot_offset = cxx_allocate_virtual_member_offset(&allocation_size, &member_type);
          *(_DWORD *)(inserted_record + 4) = extra_slot_offset;
        }
      }
      record_words = (_DWORD *)*ccm_create_internal_symbol(&inserted_record, str_vbas, 98, 0);
      copy_words8(record_words + 6, &record->type_header_18.kind_qualifiers);
      copy_words8(&member_type, record_words + 6);
      virtual_base_offset = cxx_allocate_virtual_member_offset(&allocation_size, &member_type);
      *(_DWORD *)(inserted_record + 4) = virtual_base_offset;
    }
  }
}
