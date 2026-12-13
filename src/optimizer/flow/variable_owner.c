#include "compiler_abi.h"

unsigned int make_variable_node(unsigned int *);
SdsSourceScopeOwner *ccm_get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
SdsSourceScopeOwner *variable_owner(signed char flags, unsigned int *source_record)
{
  SdsExpression *variable_node;

  source_record[2] |= 2u;
  variable_node = (SdsExpression *)make_variable_node(source_record);
  return ccm_get_expression_owner(variable_node, flags, source_record);
}
