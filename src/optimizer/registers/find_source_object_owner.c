#include "compiler_abi.h"
#include "expression_operands.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

SdsExpression *make_variable_node(int);
extern SdsSourceScopeOwner *scope_owner_list;
int ccm_template_error(char *Source);
extern char missing_source_object_owner_text[];
SdsSourceScopeOwner *find_source_object_owner(SdsSourceVariableAnalysis *symbol)
{
  SdsSourceScopeOwner *owner;
  SdsSourceScopeOwner *scope_owner;
  SdsExpression *variable_node;
  unsigned int identity;

  variable_node = make_variable_node((int)symbol);
  identity = ccm_expression_identity(variable_node);
  unsigned int required = SDS_OWNER_VARIANT | SDS_OWNER_MORTAL;
  for (owner = expression_owner_bucket(identity); owner; owner = owner->next_in_identity_bucket) {
    if ((owner->owner_flags & required) == required && owner->expression_identity == identity &&
        same_expression(variable_node, owner->promotion_expression))
      return owner;
  }
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
  {
    if ( symbol == scope_owner->source_analysis_or_payload )
      return scope_owner;
  }
  if ( symbol->storage_class == SDS_SYMBOL_SPLIT_OBJECT )
    ccm_template_error(missing_source_object_owner_text);
  return 0;
}
