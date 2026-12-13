#include "compiler_abi.h"
#include "compiler_operators.h"
#include "register_reuse.h"

int header_is_bit_field(unsigned char *header_bytes);
int sizeof_units(SdsTypeHeader *type_header);
extern SdsReuseEntry *reuse_entries;
extern unsigned int register_masks[24];
extern int registers_taken;
extern unsigned int ccm_internal_stack_adjustment;
SdsExpression *backend_copy_expression_node(const void *tree);
void make_pointer_type(SdsTypeHeader *pointed_type, SdsTypeHeader *result_type);
int backend_type_class(SdsTypeHeader *type_header);
int alias_class_merge(int left, int right);
int types_compatible(SdsTypeHeader *left, SdsTypeHeader *right);

void track_register_expression(int tracked_register, SdsExpression *tree)
{
  if ( reads_volatile(tree) || header_is_bit_field((unsigned char *)&tree->type_header) )
    return;

  if ( tree->opcode == EXPR_REGISTER )
  {
    int register_id = tree->value_or_left;
    if ( ccm_internal_stack_adjustment && (register_masks[register_id] & ccm_internal_stack_adjustment) )
      return;

    int expression_size = sizeof_units(&tree->type_header);
    SdsReuseEntry *entry = reuse_entries;
    while ( entry )
    {
      SdsReuseEntry *next = entry->next;
      if ( entry->register_id == register_id && sizeof_units(&entry->expression->type_header) == expression_size )
        trkreg(tracked_register, entry->expression, 0, entry->memory_class, entry->dependency_mask);
      entry = next;
    }
    if ( register_masks[tracked_register] & registers_taken )
    {
      tree->value_or_left = tracked_register;
      trkreg(register_id, tree, 1, 0, 0);
      tree->value_or_left = register_id;
    }
    if ( register_masks[register_id] & registers_taken )
      trkreg(tracked_register, tree, 1, 0, 0);
    return;
  }

  SdsExpression *address = (SdsExpression *)tree->value_or_left;
  if ( tree->opcode != EXPR_INDIRECTION || address->opcode != EXPR_REGISTER )
  {
    trkreg(tracked_register, tree, 1, 0, 0);
    return;
  }

  int register_id = address->value_or_left;
  SdsTypeHeader pointed_type = address->type_header;
  SdsReuseEntry *entry = reuse_entries;
  while ( entry )
  {
    SdsReuseEntry *next = entry->next;
    if ( entry->register_id == register_id && types_compatible(&pointed_type, &entry->expression->type_header) )
    {
      SdsExpression *aliased_address = backend_copy_expression_node(entry->expression);
      make_pointer_type(&pointed_type, &aliased_address->type_header);
      SdsExpression *indirection = backend_copy_expression_node(tree);
      indirection->value_or_left = (unsigned int)aliased_address;
      int alias_class;
      if ( (indirection->flags & 3) || !(indirection->flags & 4) )
        alias_class = backend_type_class(&indirection->type_header);
      else
        alias_class = indirection->saved_type_class;
      alias_class = alias_class_merge(entry->memory_class, alias_class);
      trkreg(tracked_register, indirection, 0, alias_class, entry->dependency_mask);
    }
    entry = next;
  }
  if ( register_masks[register_id] & registers_taken )
    trkreg(tracked_register, tree, 1, 0, 0);
}
