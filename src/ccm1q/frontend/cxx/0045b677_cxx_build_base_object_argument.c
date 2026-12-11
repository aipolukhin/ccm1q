/* 0045b677 cxx_build_base_object_argument (READ: IDA. Adjusts an object expression to the selected base, including the indirect offset through a virtual base pointer.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_cxxfbcl[] __asm__("s_cxxfbcl_004a820c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
ccm1q_node_candidate *__cdecl cxx_build_base_object_argument(SdsNodeCandidate *first, SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record) __asm__("FUN_0045b677");

ccm1q_node_candidate *__cdecl cxx_build_base_object_argument(
        SdsNodeCandidate *first,
        SdsNominalRecordCandidate *derived_class,
        SdsNominalRecordCandidate *base_record)
{
  SdsNodeCandidate *offset_argument_pair;
  int virtual_pointer_offset;
  unsigned int byte_offset;
  SdsTypeHeaderCandidate destination;
  SdsTypeHeaderCandidate source;
  int fixed_offset;
  SdsNodeCandidate *firsta;

  byte_offset = cxx_base_offset(derived_class, base_record, &fixed_offset, &virtual_pointer_offset);
  if ( byte_offset == -1 )
    ccm_template_error(str_cxxfbcl);
  copy_words8(&source, &base_record->type_header_18.kind_qualifiers);
  if ( fixed_offset == -1 )
    return cxx_make_offset_argument_pair(first, byte_offset, &source);
  make_pointer_type(&source, &destination);
  offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(first, virtual_pointer_offset, &destination);
  firsta = make_indirection(offset_argument_pair);
  return cxx_make_offset_argument_pair(firsta, fixed_offset, &source);
}
