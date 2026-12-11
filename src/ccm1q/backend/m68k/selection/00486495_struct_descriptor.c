/* 00486495 struct_descriptor (READ: a tagged type's descriptor; an incomplete one's alias (+0x18) followed to its definition) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");

SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header)
{
  SdsTypeDescriptorCandidate *descriptor; // [esp+10h] [ebp-4h]

  descriptor = (SdsTypeDescriptorCandidate *)ccm_function_descriptor(type_header);
  if ( !descriptor->size_04 && descriptor->alias_type_18.kind_qualifiers )
    return (SdsTypeDescriptorCandidate *)ccm_function_descriptor(&descriptor->alias_type_18);
  return descriptor;
}
