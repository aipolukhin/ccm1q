/* 0041eaa1 cxx_insert_virtual_pointer_member (READ: IDA. Inserts the hidden virtual table or virtual base pointer member and allocates its offset.) */
#include "ccm1q_raw.h"
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int allocation_size __asm__("DAT_004bdc20");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char str_vptr[] __asm__("s_:vptr_004a3f88");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl cxx_allocate_virtual_member_offset(int *, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0041f04b");
SdsNominalRecordCandidate *__cdecl cxx_insert_virtual_pointer_member(SdsNominalRecordCandidate *insertion_point, SdsNominalRecordCandidate *base_type, int *pointer_bytes) __asm__("FUN_0041eaa1");

SdsNominalRecordCandidate *__cdecl cxx_insert_virtual_pointer_member(SdsNominalRecordCandidate *insertion_point, SdsNominalRecordCandidate *base_type, int *pointer_bytes)
{
  int member_area_start;
  SdsNominalRecordCandidate *cursor;
  SdsTypeHeaderCandidate pointer_type;
  struct SdsNominalRecordCandidate *saved_next;
  _DWORD *saved_symbol_tail;
  SdsNominalRecordCandidate *inserted_member;
  int next_offset;
  int member_offset;

  saved_symbol_tail = (_DWORD *)internal_symbol_tail;
  saved_next = insertion_point->next;
  member_area_start = allocation_size;
  cursor = insertion_point;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    inserted_member = cursor;
    if ( cursor->record_class_14 != 98 )
      break;
  }
  while ( (inserted_member->flags_08 & 0x2000000) != 0 || header_is_function(&inserted_member->type_header_18) );
  if ( cursor && inserted_member->record_class_14 == 98 )
    member_area_start = *(_DWORD *)&cursor->flags_04;
  inserted_member = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol((int *)&cursor, base_type ? str_ivbp : str_vptr, 98, 0);
  inserted_member->next = saved_next;
  pointer_type.kind_qualifiers = 1;
  pointer_type.derivation_count = 1;
  pointer_type.derivation_index = -4;
  pointer_type.derivation_table = nullptr;
  if ( base_type )
    make_tagged_type((int)&inserted_member->type_header_18, (int)base_type);
  else
    copy_words8(&inserted_member->type_header_18.kind_qualifiers, &pointer_type);
  next_offset = member_area_start + *pointer_bytes;
  member_offset = cxx_allocate_virtual_member_offset(&next_offset, &pointer_type);
  *pointer_bytes = next_offset - member_area_start;
  *(_DWORD *)&cursor->flags_04 = member_offset;
  if ( saved_next )
  {
    *saved_symbol_tail = 0;
    internal_symbol_tail = (int)saved_symbol_tail;
  }
  insertion_point->next = cursor;
  return cursor;
}
