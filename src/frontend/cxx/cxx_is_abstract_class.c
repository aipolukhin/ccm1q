/* Prepares a copy of the input type and tests the abstract marker on an underived class descriptor. */
/* The descriptor test reads only bit 7 of the byte at +0x09. This query uses that bit to decide
 * whether the class is abstract. */
#include "compiler_abi.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
int __cdecl cxx_is_abstract_class(SdsTypeHeader *input_type, int normalize_type);

int __cdecl cxx_is_abstract_class(SdsTypeHeader *input_type, int normalize_type)
{
  SdsTypeHeader inspected_type;

  if ( normalize_type )
    ccm_header_base_step(input_type, &inspected_type);
  else
    copy_words8((unsigned int *)&inspected_type, (const unsigned int *)input_type);
  if ( inspected_type.derivation_count || (inspected_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_STRUCT )
    return false;

  SdsTypeDescriptor *class_descriptor = struct_descriptor(&inspected_type);
  return (class_descriptor->class_flags & SDS_TYPE_CLASS_ABSTRACT) != 0;
}
