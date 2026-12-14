#include "compiler_abi.h"
#include "register_reuse.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "memory_options.h"
#include "compiler_operators.h"

extern SdsReuseEntry *reuse_entries;
SdsExpression *backend_copy_expression_node(const void *);
extern SdsVirtualPool *node_pool;
void invalidate_reuse_through(const SdsExpression *indirection)
{
  SdsTypeHeader register_type;
  SdsExpression *operand;
  SdsReuseEntry *entry_match;
  SdsReuseEntry *entry;
  SdsExpression *operand_copy;
  int register_number;
  SdsExpression *indirection_copy;

  invalidate_reuse_of(indirection);
  if (indirection->opcode == EXPR_INDIRECTION)
  {
    indirection_copy = 0;
    operand = indirection->left_operand;
    if ( operand->opcode == EXPR_REGISTER )
    {
      register_number = operand->register_id;
      register_type = operand->type_header;
      for ( entry = reuse_entries; entry; entry = entry->next )
      {
        entry_match = entry;
        if ( entry->register_id == register_number && types_compatible(&register_type, &entry_match->expression->type_header) )
        {
          if ( indirection_copy )
          {
            copy_expression_record((SdsExpression *)operand_copy, (const SdsExpression *)entry_match->expression);
          }
          else
          {
            indirection_copy = backend_copy_expression_node(indirection);
            operand_copy = backend_copy_expression_node(entry_match->expression);
            indirection_copy->left_operand = operand_copy;
          }
          operand_copy->type_header = register_type;
          invalidate_reuse_of(indirection_copy);
        }
      }
    }
    else
    {
      for ( entry = reuse_entries; entry; entry = entry->next )
      {
        if ( same_expression(operand, entry->expression) )
        {
          if ( indirection_copy )
          {
            operand_copy->register_id = entry->register_id;
          }
          else
          {
            indirection_copy = backend_copy_expression_node(indirection);
            operand_copy = make_register_node(entry->register_id, &operand->type_header);
            indirection_copy->left_operand = operand_copy;
          }
          invalidate_reuse_through(indirection_copy);
        }
      }
    }
    if ( indirection_copy )
      vfree(node_pool, (unsigned int)indirection_copy);
  }
}
