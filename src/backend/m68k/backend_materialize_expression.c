/* Materialize an operand in a frame slot when it cannot remain in its register. */
#include "compiler_abi.h"
#include "record_copy.h"
#include "compiler_operators.h"

extern int allocation_size;
int allocate_frame_slot(unsigned char *, char *Source);
SdsExpression *frame_off(unsigned int member_offset, SdsTypeHeader *offset_type);
int make_indirection(unsigned char *);
SdsSpillBookkeeping *new_closed_spill(int stack_offset, int stack_delta);
SdsSpillBookkeeping *new_open_spill(void);
SdsExpression *backend_copy_expression_node(const void *);
int make_node(char, int, int, int);
int select_section(int);
int begin_drop_region(void);
int crunch(int, int, int, int *, int, int *);
int end_drop_region(void);
int spill_record_set(SdsSpillBookkeeping *record, int before_position, int after_position, int stack_offset, int stack_delta);
unsigned int ccm_release_register(int);
extern unsigned int register_masks[24];
extern int registers_taken;
void backend_materialize_expression(SdsExpression *node, int mode)
{
  SdsExpression *frame_address;
  int drop_end_position;
  const void *spill_assignment;
  int delta_argument;
  unsigned int before_position;
  SdsSpillBookkeeping *record;
  int stack_offset;
  SdsTypeHeader slot_type;
  SdsExpression *materialized;
  SdsExpression *node_copy;
  int stack_delta;

  materialized = node;
  if ( !mode
    || materialized->opcode != EXPR_REGISTER
    || materialized->value_or_left == (unsigned int)-1
    || (register_masks[materialized->value_or_left] & registers_taken) != 0 )
  {
    materialized = node;
    slot_type = node->type_header;
    stack_delta = allocation_size;
    stack_offset = allocate_frame_slot(&slot_type.kind_qualifiers, 0);
    stack_delta -= allocation_size;
    frame_address = frame_off(stack_offset, &slot_type);
    materialized = (SdsExpression *)make_indirection(&frame_address->type_header.kind_qualifiers);
    materialized->flags |= 1u;
    materialized->spill_record = 0;
    if ( node->opcode == EXPR_REGISTER && node->value_or_left == (unsigned int)-1 )
    {
      copy_expression_record(node, materialized);
      new_closed_spill(stack_offset, stack_delta);
    }
    else
    {
      record = new_open_spill();
      materialized->spill_record = record;
      node_copy = backend_copy_expression_node(node);
      spill_assignment = (const void *)make_node(EXPR_ASSIGN, (int)materialized, (int)node_copy, (int)&slot_type);
      copy_expression_record(node, spill_assignment);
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
