/* Checks the parameter count and final parameter class reference for a copy operation. */
#include "compiler_abi.h"
extern int cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int copy_words8(unsigned int *, unsigned int *);
extern void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int ccm_derivation_kind(SdsTypeHeader *type_header);
extern int is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
int cxx_matches_copy_signature(SdsSymbol *member, SdsSymbol *descriptor, int requested_formal_count);

int cxx_matches_copy_signature(
        SdsSymbol *member,
        SdsSymbol *descriptor,
        int requested_formal_count)
{
  int encoded_parameter_count;
  int marked_count;
  SdsSymbol *formal_parameter;
  SdsTypeHeader type_header;
  int required_formal_count;

  encoded_parameter_count = cxx_count_function_parameters(&marked_count, &member->type_header, 8u);
  if ( encoded_parameter_count < 0 )
    required_formal_count = -(encoded_parameter_count + 1) - marked_count;
  else
    required_formal_count = encoded_parameter_count - marked_count;
  if ( required_formal_count != requested_formal_count )
    return 0;
  formal_parameter = cxx_find_formal_parameter(requested_formal_count - 1, &member->type_header, 8u);
  if ( !formal_parameter )
    return 1;
  copy_words8(&type_header, &formal_parameter->type_header.kind_qualifiers);
  if ( (ccm_derivation_kind(&type_header) & 8) != 0 )
    ccm_header_base_step(&type_header, &type_header);
  return is_struct_or_union_type(&type_header) && struct_descriptor(&type_header) == (SdsTypeDescriptor *)descriptor;
}
