/* 0045e703 cxx_make_member_pointer_record (READ: IDA 0045e703–0045e834 builds the anonymous record for a member pointer and returns the aggregate derivation.) */
#include "ccm1q_raw.h"
extern int *__cdecl new_scoped_symbol(int *, char *, char) __asm__("FUN_00429400");
extern char cxx_member_pointer_record_name[] __asm__("DAT_004a8460");
extern __int16 push_new_scope(void) __asm__("FUN_0047b2d8");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl add_member_symbol(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int)
    __asm__("FUN_004348a4");
extern int __cdecl allocate_member_offset(int *, SdsTypeHeaderCandidate *, int, void **) __asm__("FUN_004345e8");
extern void advance_scope_stack(void) __asm__("FUN_0047b303");
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int) __asm__("FUN_004291f5");
extern char cxx_member_pointer_end_name[] __asm__("DAT_004a8464");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
SdsDerivationEntryCandidate *__cdecl cxx_make_member_pointer_record(
    SdsTypeHeaderCandidate *const *, const char *const *, int) __asm__("FUN_0045e703");

SdsDerivationEntryCandidate *__cdecl cxx_make_member_pointer_record(
    SdsTypeHeaderCandidate *const *field_types, const char *const *field_names, int field_count)
{
  int record_address;
  int byte_count = 0;
  SdsNominalRecordCandidate *record = (SdsNominalRecordCandidate *)
      *new_scoped_symbol(&record_address, cxx_member_pointer_record_name, 116);
  record->flags_08 |= 0x88u;
  push_new_scope();

  for (int field = 0; field < field_count; ++field)
  {
    SdsTypeHeaderCandidate member_type;
    lib_strcpy(&identifier_text, field_names[field]);
    copy_words8((_DWORD *)&member_type, (_DWORD *)field_types[field]);
    SdsNominalRecordCandidate *member = (SdsNominalRecordCandidate *)
        add_member_symbol((SdsNominalRecordCandidate *)record_address, &member_type, 0);
    int byte_offset = allocate_member_offset(&byte_count, &member_type, 5, nullptr);
    *(_DWORD *)&member->flags_04 = byte_offset;
    member->flags_08 |= 8u;
  }
  advance_scope_stack();

  int end_address;
  SdsNominalRecordCandidate *end = (SdsNominalRecordCandidate *)
      *ccm_create_internal_symbol(&end_address, cxx_member_pointer_end_name, 117, 0);
  *(_DWORD *)&end->flags_04 = 0;
  end->flags_08 |= 8u;
  /* The aggregate record uses the word at offset 4 for its size. */
  *(_DWORD *)&((SdsNominalRecordCandidate *)record_address)->flags_04 = byte_count;

  int table_address;
  allocate_derivation_table(&table_address, 1);
  SdsDerivationEntryCandidate *derivation = (SdsDerivationEntryCandidate *)table_address;
  derivation->kind_or_flags = 0;
  derivation->polymorphic_payload = record_address;
  return derivation;
}
