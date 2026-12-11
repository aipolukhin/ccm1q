/* 0041e748 cxx_base_offset (READ: IDA. Returns the direct base offset or the virtual base and pointer offsets through the output slots.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_search_base_offset(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int *, int *) __asm__("FUN_0041e866");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_member(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0041d7c0");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_bcloff[] __asm__("s_bcloff_004a441c");
extern int __cdecl cxx_virtual_base_offset(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0041e9d0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_pointer(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0041d89a");
extern char str_bcloff_004a4424[] __asm__("s_bcloff_004a4424");
int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");

int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset)
{
  SdsNominalRecordCandidate *base_type;
  int virtual_offset;
  int placed_offset;
  SdsNominalRecordCandidate *virtual_base_member;
  SdsNominalRecordCandidate *base_pointer_member;

  *fixed_offset = -1;
  if ( (base_record->flags_08 & 0x2000000) == 0 )
    return cxx_search_base_offset(derived_class, derived_class, base_record, fixed_offset, virtual_pointer_offset);
  base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_record->type_header_18);
  virtual_base_member = cxx_find_virtual_base_member(derived_class, base_type);
  if ( !virtual_base_member )
    ccm_template_error(str_bcloff);
  placed_offset = *(_DWORD *)&virtual_base_member->flags_04;
  *fixed_offset = 0;
  if ( virtual_pointer_offset )
  {
    virtual_offset = cxx_virtual_base_offset(derived_class, base_record);
    if ( virtual_offset != -1 )
    {
      *virtual_pointer_offset = virtual_offset;
      return placed_offset;
    }
    base_pointer_member = cxx_find_virtual_base_pointer(derived_class, base_record);
    if ( !base_pointer_member )
      ccm_template_error(str_bcloff_004a4424);
    *virtual_pointer_offset = *(_DWORD *)&base_pointer_member->flags_04;
  }
  return placed_offset;
}
