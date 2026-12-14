#include "compiler_abi.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"
#include "function_codegen.h"
#include "compiler_operators.h"

SdsExpression *backend_copy_expression_node(const void *);
extern SdsExpression stack_pointer_node;
SdsExpression *make_member_offset_constant(unsigned int, SdsTypeHeader *source);
SdsExpression *make_addition_expression(SdsExpression *first, SdsExpression *second);
extern SdsExpression frame_pointer_node;
extern char str_frame_off[];
SdsExpression *frame_off(unsigned int member_offset, SdsTypeHeader *offset_type)
{
  SdsExpression *unset_base;
  SdsExpression *stack_base;
  SdsExpression *frame_base;
  SdsExpression *unset_offset;
  SdsExpression *stack_offset;
  SdsExpression *frame_offset;

  if ( !frame_pointer_mode )
    goto report_missing_frame;
  if ( frame_pointer_mode <= SDS_FRAME_STACK_WORD_DISPLACEMENT )
  {
    stack_base = backend_copy_expression_node(&stack_pointer_node);
    stack_offset = make_member_offset_constant(member_offset, offset_type);
    stack_offset->flags |= EXPR_STACK_OFFSET;
    return make_addition_expression(stack_base, stack_offset);
  }
  if ( frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED )
  {
    frame_base = backend_copy_expression_node(&frame_pointer_node);
    frame_offset = make_member_offset_constant(member_offset, offset_type);
    return make_addition_expression(frame_base, frame_offset);
  }
  else
  {
report_missing_frame:
    report_internal_error(str_frame_off);
    return make_addition_expression(unset_base, unset_offset);
  }
}
