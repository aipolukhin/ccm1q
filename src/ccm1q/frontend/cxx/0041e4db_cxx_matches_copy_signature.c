/* 0041e4db cxx_matches_copy_signature (READ: IDA. Checks the parameter count and final parameter class reference for a copy operation.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
int __cdecl cxx_matches_copy_signature(SdsNominalRecordCandidate *member, SdsNominalRecordCandidate *descriptor, int requested_formal_count) __asm__("FUN_0041e4db");

int __cdecl cxx_matches_copy_signature(
        SdsNominalRecordCandidate *member,
        SdsNominalRecordCandidate *descriptor,
        int requested_formal_count)
{
  int encoded_parameter_count;
  int marked_count;
  SdsNominalRecordCandidate *formal_parameter;
  SdsTypeHeaderCandidate type_header;
  int required_formal_count;

  encoded_parameter_count = cxx_count_function_parameters(&marked_count, &member->type_header_18, 8u);
  if ( encoded_parameter_count < 0 )
    required_formal_count = -(encoded_parameter_count + 1) - marked_count;
  else
    required_formal_count = encoded_parameter_count - marked_count;
  if ( required_formal_count != requested_formal_count )
    return 0;
  formal_parameter = cxx_find_formal_parameter(requested_formal_count - 1, &member->type_header_18, 8u);
  if ( !formal_parameter )
    return 1;
  copy_words8(&type_header, &formal_parameter->type_header_18.kind_qualifiers);
  if ( (ccm_derivation_kind(&type_header) & 8) != 0 )
    ccm_header_base_step(&type_header, &type_header);
  return is_struct_or_union_type(&type_header) && struct_descriptor(&type_header) == (SdsTypeDescriptorCandidate *)descriptor;
}
