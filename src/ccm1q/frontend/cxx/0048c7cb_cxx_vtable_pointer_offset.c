/* 0048c7cb cxx_vtable_pointer_offset (READ: IDA. Resolves the offset of the virtual table pointer through the primary base chain.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0048c740");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_vtpoff[] __asm__("s_vtpoff_004b5244");
int __cdecl cxx_vtable_pointer_offset(SdsNominalRecordCandidate *record) __asm__("FUN_0048c7cb");

int __cdecl cxx_vtable_pointer_offset(SdsNominalRecordCandidate *record)
{
  SdsNominalRecordCandidate *primary_base;
  SdsNominalRecordCandidate *primary_base_type;
  SdsNominalRecordCandidate *vtable_member;

  primary_base = next_base_class_record(record);
  if ( primary_base )
  {
    if ( (primary_base->flags_08 & 0x2000000) == 0 )
    {
      primary_base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&primary_base->type_header_18);
      if ( (primary_base_type->flags_08 & 0x10) != 0 )
        return cxx_vtable_pointer_offset(primary_base_type);
    }
  }
  vtable_member = cxx_find_vtable_pointer(record);
  if ( !vtable_member )
    ccm_template_error(str_vtpoff);
  return *(_DWORD *)&vtable_member->flags_04;
}
