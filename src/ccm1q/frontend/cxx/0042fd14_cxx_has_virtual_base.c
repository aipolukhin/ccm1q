/* 0042fd14 cxx_has_virtual_base (READ: IDA. Tests whether any direct or inherited base of the class is marked virtual.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base) __asm__("FUN_0042fd14");

int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base)
{
  SdsNominalRecordCandidate *inherited_type;

  while ( 1 )
  {
    class_or_base = next_base_class_record(class_or_base);
    if ( !class_or_base )
      break;
    inherited_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&class_or_base->type_header_18);
    if ( (class_or_base->flags_08 & 0x2000000) != 0 || cxx_has_virtual_base(inherited_type) )
      return 1;
  }
  return 0;
}
