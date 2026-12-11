/* 0048ccc2 cxx_get_inherited_virtual_slot (READ: IDA. Searches the primary nonvirtual base chain for an existing virtual slot.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_find_virtual_slot(SdsNominalRecordCandidate *a1, char *Str2, SdsTypeHeaderCandidate *first_type) __asm__("FUN_0048c97a");
extern char identifier_text __asm__("DAT_004be4e0");
int __cdecl cxx_get_inherited_virtual_slot(SdsNominalRecordCandidate *class_record, SdsTypeHeaderCandidate *requested_type) __asm__("FUN_0048ccc2");

int __cdecl cxx_get_inherited_virtual_slot(SdsNominalRecordCandidate *class_record, SdsTypeHeaderCandidate *requested_type)
{
  SdsNominalRecordCandidate *base_record;
  int slot;

  base_record = next_base_class_record(class_record);
  if ( !base_record )
    return -1;
  if ( (base_record->flags_08 & 0x2000000) != 0 )
    return -1;
  SdsNominalRecordCandidate *base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_record->type_header_18);
  if ( (base_class->flags_08 & 0x10) == 0 )
    return -1;
  slot = cxx_find_virtual_slot(base_class, &identifier_text, requested_type);
  if ( slot == -1 )
    return cxx_get_inherited_virtual_slot(base_class, requested_type);
  else
    return slot;
}
