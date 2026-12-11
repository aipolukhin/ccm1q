/* 0042fda1 cxx_is_abstract_class (READ: IDA. Prepares a copy of the input type and tests the abstract marker on an underived class descriptor.) */
/* IDA 0042fda1. The descriptor test reads only bit 7 of the byte at +0x09. This query uses that bit to decide
 * whether the class is abstract. */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
BOOL __cdecl cxx_is_abstract_class(SdsTypeHeaderCandidate *input_type, int normalize_type) __asm__("FUN_0042fda1");

BOOL __cdecl cxx_is_abstract_class(SdsTypeHeaderCandidate *input_type, int normalize_type)
{
  SdsTypeHeaderCandidate inspected_type;

  if ( normalize_type )
    ccm_header_base_step(input_type, &inspected_type);
  else
    copy_words8((_DWORD *)&inspected_type, (const _DWORD *)input_type);
  if ( inspected_type.derivation_count || (inspected_type.kind_qualifiers & 0xF) != 0xA )
    return false;

  SdsTypeDescriptorCandidate *class_descriptor = struct_descriptor(&inspected_type);
  return (class_descriptor->unknown_09[0] & 0x80) != 0;
}
