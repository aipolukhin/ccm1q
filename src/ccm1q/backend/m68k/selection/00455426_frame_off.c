/* 00455426 frame_off (BINARY_TAG: string frame_off) */
#include "ccm1q_raw.h"
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *a1) __asm__("FUN_00455323");
extern _UNKNOWN stack_pointer_node __asm__("DAT_004bc720");
extern SdsNodeCandidate *__cdecl make_member_offset_constant(unsigned int a1, SdsTypeHeaderCandidate *source) __asm__("FUN_004553f3");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern _UNKNOWN frame_pointer_node __asm__("DAT_004bc7a0");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_frame_off[] __asm__("s_frame_off_004a7bec");
SdsNodeCandidate *__cdecl frame_off(unsigned int member_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_00455426");

SdsNodeCandidate *__cdecl frame_off(unsigned int member_offset, SdsTypeHeaderCandidate *offset_type)
{
  SdsNodeCandidate *unset_base; // [esp+10h] [ebp-8h]
  SdsNodeCandidate *stack_base; // [esp+10h] [ebp-8h]
  SdsNodeCandidate *frame_base; // [esp+10h] [ebp-8h]
  SdsNodeCandidate *unset_offset; // [esp+14h] [ebp-4h]
  SdsNodeCandidate *stack_offset; // [esp+14h] [ebp-4h]
  SdsNodeCandidate *frame_offset; // [esp+14h] [ebp-4h]

  if ( !frame_pointer_mode )
    goto LABEL_4;
  if ( (unsigned __int8)frame_pointer_mode <= 2u )
  {
    stack_base = backend_copy_expression_node(&stack_pointer_node);
    stack_offset = make_member_offset_constant(member_offset, offset_type);
    stack_offset->flags_candidate |= 8u;
    return ccm1q_construct_72(stack_base, stack_offset);
  }
  if ( frame_pointer_mode == 3 )
  {
    frame_base = backend_copy_expression_node(&frame_pointer_node);
    frame_offset = make_member_offset_constant(member_offset, offset_type);
    return ccm1q_construct_72(frame_base, frame_offset);
  }
  else
  {
LABEL_4:
    ccm_template_error(str_frame_off);
    return ccm1q_construct_72(unset_base, unset_offset);
  }
}
