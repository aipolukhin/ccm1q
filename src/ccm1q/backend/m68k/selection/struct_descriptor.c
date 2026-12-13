#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);

SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header)
{
  SdsTypeDescriptor *descriptor;

  descriptor = (SdsTypeDescriptor *)ccm_function_descriptor(type_header);
  if ( !descriptor->size && descriptor->alias_type.kind_qualifiers )
    return (SdsTypeDescriptor *)ccm_function_descriptor(&descriptor->alias_type);
  return descriptor;
}
