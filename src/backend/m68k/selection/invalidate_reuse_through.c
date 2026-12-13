#include "compiler_abi.h"
#include "memory_options.h"
#include "compiler_operators.h"

int invalidate_reuse_of(int);
extern SdsReuseEntry *reuse_entries;
void copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
SdsExpression *backend_copy_expression_node(const void *);
int types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
SdsExpression *make_register_node(unsigned int, unsigned int *);
int ccm_same_expression(int, int);
int vfree(char *, unsigned int);
extern SdsVirtualPool *node_pool;
int invalidate_reuse_through(int invalid_through)
{
  int result;
  SdsTypeHeader register_type;
  SdsExpression *operand;
  SdsReuseEntry *entry_match;
  SdsReuseEntry *entry;
  SdsExpression *operand_copy;
  int register_number;
  SdsExpression *indirection_copy;
  const SdsExpression *indirection;

  invalidate_reuse_of(invalid_through);
  indirection = (const SdsExpression *)invalid_through;
  result = (signed char)indirection->opcode;
  if ( result == EXPR_INDIRECTION )
  {
    indirection_copy = 0;
    operand = (SdsExpression *)indirection->value_or_left;
    if ( operand->opcode == EXPR_REGISTER )
    {
      register_number = operand->value_or_left;
      register_type = operand->type_header;
      result = (int)reuse_entries;
      for ( entry = reuse_entries; entry; entry = entry->next )
      {
        entry_match = entry;
        if ( entry->register_id == register_number && types_compatible(&register_type, &entry_match->expression->type_header) )
        {
          if ( indirection_copy )
          {
            copy_words48((ccm1q_expression_view *)operand_copy, (const ccm1q_expression_view *)entry_match->expression);
          }
          else
          {
            indirection_copy = backend_copy_expression_node((const void *)invalid_through);
            operand_copy = backend_copy_expression_node(entry_match->expression);
            indirection_copy->value_or_left = (unsigned int)operand_copy;
          }
          operand_copy->type_header = register_type;
          invalidate_reuse_of((int)indirection_copy);
        }
        result = (int)entry->next;
      }
    }
    else
    {
      result = (int)reuse_entries;
      for ( entry = reuse_entries; entry; entry = entry->next )
      {
        if ( ccm_same_expression((int)operand, (int)entry->expression) )
        {
          if ( indirection_copy )
          {
            operand_copy->value_or_left = entry->register_id;
          }
          else
          {
            indirection_copy = backend_copy_expression_node((const void *)invalid_through);
            operand_copy = make_register_node(entry->register_id, (unsigned int *)&operand->type_header);
            indirection_copy->value_or_left = (unsigned int)operand_copy;
          }
          invalidate_reuse_through((int)indirection_copy);
        }
        result = (int)entry->next;
      }
    }
    if ( indirection_copy )
      return vfree((char *)node_pool, (unsigned int)indirection_copy);
  }
  return result;
}
