#include "compiler_abi.h"
extern char frame_pointer_mode;
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression stack_pointer_node;
extern SdsExpression *__cdecl make_member_offset_constant(unsigned int, SdsTypeHeader *source);
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern SdsExpression frame_pointer_node;
extern int __cdecl ccm_template_error(char *Source);
extern char str_frame_off[];
SdsExpression *__cdecl frame_off(unsigned int member_offset, SdsTypeHeader *offset_type);

SdsExpression *__cdecl frame_off(unsigned int member_offset, SdsTypeHeader *offset_type)
{
  SdsExpression *unset_base;
  SdsExpression *stack_base;
  SdsExpression *frame_base;
  SdsExpression *unset_offset;
  SdsExpression *stack_offset;
  SdsExpression *frame_offset;

  if ( !frame_pointer_mode )
    goto report_missing_frame;
  if ( (unsigned char)frame_pointer_mode <= 2u )
  {
    stack_base = backend_copy_expression_node(&stack_pointer_node);
    stack_offset = make_member_offset_constant(member_offset, offset_type);
    stack_offset->flags |= 8u;
    return make_addition_expression(stack_base, stack_offset);
  }
  if ( frame_pointer_mode == 3 )
  {
    frame_base = backend_copy_expression_node(&frame_pointer_node);
    frame_offset = make_member_offset_constant(member_offset, offset_type);
    return make_addition_expression(frame_base, frame_offset);
  }
  else
  {
report_missing_frame:
    ccm_template_error(str_frame_off);
    return make_addition_expression(unset_base, unset_offset);
  }
}
