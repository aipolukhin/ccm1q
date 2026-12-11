/* 0042c265 cxx_make_offset_argument_pair (READ: IDA. Gives the leading node a pointer type and pairs it with the requested offset expression.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl make_member_offset_constant(unsigned int, SdsTypeHeaderCandidate *source) __asm__("FUN_004553f3");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_72(ccm1q_node_candidate *first, ccm1q_node_candidate *second) __asm__("FUN_0040d422");
ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");

ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type)
{
  SdsNodeCandidate *offset_expression;

  first->type_header.kind_qualifiers = 0;
  first->type_header.derivation_count = 1;
  first->type_header.derivation_index = -4;
  offset_expression = make_member_offset_constant(byte_offset, offset_type);
  return ccm1q_construct_72((ccm1q_node_candidate *)first, (ccm1q_node_candidate *)offset_expression);
}
