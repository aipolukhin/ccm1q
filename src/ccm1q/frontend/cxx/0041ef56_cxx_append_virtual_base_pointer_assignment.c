/* 0041ef56 cxx_append_virtual_base_pointer_assignment (READ: IDA. Builds and appends the virtual base pointer assignment at the computed subobject offset.) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern _DWORD __cdecl cxx_copy_stable_object_expression(int) __asm__("FUN_0042c2b1");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_member(SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *base_type) __asm__("FUN_0041d7c0");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_vbp_set[] __asm__("s_vbp_set_004a4458");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
void __cdecl cxx_append_virtual_base_pointer_assignment(SdsNodeCandidate **initializer_chain, int object_expression, SdsNominalRecordCandidate *descriptor, _DWORD *virtual_base_type_header, unsigned int byte_offset) __asm__("FUN_0041ef56");

void __cdecl cxx_append_virtual_base_pointer_assignment(SdsNodeCandidate **initializer_chain, int object_expression, SdsNominalRecordCandidate *descriptor, _DWORD *virtual_base_type_header, unsigned int byte_offset)
{
  SdsNodeCandidate *base_offset_object;
  SdsNodeCandidate *offset_argument_pair;
  SdsNominalRecordCandidate *virtual_base_type;
  SdsNodeCandidate *member_offset_object;
  SdsNodeCandidate *base_pointer_value;
  SdsNodeCandidate *pointer_assignment;
  unsigned int member_offset;
  SdsNodeCandidate *base_pointer_slot;
  SdsTypeHeaderCandidate destination;
  SdsTypeHeaderCandidate type_header;
  SdsNominalRecordCandidate *virtual_base_member;

  copy_words8(&type_header, virtual_base_type_header);
  make_pointer_type(&type_header, &destination);
  base_offset_object = (SdsNodeCandidate *)cxx_copy_stable_object_expression(object_expression);
  offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(base_offset_object, byte_offset, &destination);
  base_pointer_slot = make_indirection(offset_argument_pair);
  virtual_base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&type_header);
  virtual_base_member = cxx_find_virtual_base_member(descriptor, virtual_base_type);
  if ( !virtual_base_member )
    ccm_template_error(str_vbp_set);
  member_offset = *(_DWORD *)&virtual_base_member->flags_04;
  member_offset_object = (SdsNodeCandidate *)cxx_copy_stable_object_expression(object_expression);
  base_pointer_value = (SdsNodeCandidate *)cxx_make_offset_argument_pair(member_offset_object, member_offset, &type_header);
  pointer_assignment = make_assignment(51, base_pointer_slot, base_pointer_value);
  append_expression_sequence(initializer_chain, (SdsNodeCandidate *)pointer_assignment);
}
