/* Materialize an operand in a frame slot when it cannot remain in its register. */
/* The materialized expression clears the +0x28 node word after marking the indirection. Other
 * node variants use this word for context. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int allocation_size;
extern int __cdecl allocate_frame_slot(unsigned char *, char *Source);
extern int __cdecl frame_off(int, int);
extern int __cdecl make_indirection(unsigned char *);
extern void __cdecl copy_words48(void *, const void *);
extern SdsSpillBookkeeping *__cdecl new_closed_spill(int stack_offset, int stack_delta);
extern SdsSpillBookkeeping *__cdecl new_open_spill();
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl make_node(char, int, int, int);
extern int __cdecl select_section(int);
extern int __cdecl begin_drop_region();
extern int __cdecl crunch(int, int, int, int *, int, int *);
extern int __cdecl end_drop_region();
extern int __cdecl spill_record_set(SdsSpillBookkeeping *record, int before_position, int after_position, int stack_offset, int stack_delta);
extern unsigned int __cdecl ccm_release_register(int);
extern unsigned int register_masks[24];
extern int registers_taken;
void __cdecl backend_materialize_expression(SdsExpression *node, int mode);

void __cdecl backend_materialize_expression(SdsExpression *node, int mode)
{
  unsigned char *frame_address;
  int drop_end_position;
  const void *spill_assignment;
  int delta_argument;
  unsigned int before_position;
  SdsSpillBookkeeping *record;
  int indirection;
  int stack_offset;
  int slot_type[2];
  SdsExpression *materialized;
  SdsExpression *node_copy;
  int stack_delta;

  materialized = node;
  if ( !mode
    || materialized->opcode != EXPR_REGISTER
    || materialized->value_or_left == -1
    || (register_masks[materialized->value_or_left] & registers_taken) != 0 )
  {
    materialized = node;
    copy_words8(slot_type, node);
    stack_delta = allocation_size;
    stack_offset = allocate_frame_slot(slot_type, 0);
    stack_delta -= allocation_size;
    frame_address = (unsigned char *)frame_off(stack_offset, (int)slot_type);
    indirection = make_indirection(frame_address);
    materialized = (SdsExpression *)indirection;
    *(unsigned short *)(indirection + 8) |= 1u;
    materialized->loaded_variable = 0;
    if ( node->opcode == EXPR_REGISTER && node->value_or_left == -1 )
    {
      copy_words48(node, materialized);
      new_closed_spill(stack_offset, stack_delta);
    }
    else
    {
      record = new_open_spill();
      *(unsigned int *)(indirection + 40) = record;
      node_copy = backend_copy_expression_node(node);
      spill_assignment = (const void *)make_node(EXPR_ASSIGN, indirection, (int)node_copy, (int)slot_type);
      copy_words48(node, spill_assignment);
      select_section(0);
      before_position = begin_drop_region();
      crunch((int)node, 0, 80, 0, 0, 0);
      delta_argument = stack_delta;
      drop_end_position = end_drop_region();
      spill_record_set(record, before_position, drop_end_position, stack_offset, delta_argument);
    }
  }
  else
  {
    ccm_release_register(materialized->value_or_left);
    node->value_or_left = -1;
  }
}
