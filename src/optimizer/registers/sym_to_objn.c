#include "compiler_abi.h"
#include "expression_operands.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

SdsExpression *make_variable_node(int);
int ccm_identity_bucket(unsigned int);
int ccm_same_expression(int, int);
extern SdsSourceScopeOwner *scope_owner_list;
int ccm_template_error(char *Source);
extern char str_sym_to_objn[];
SdsSourceScopeOwner *sym_to_objn(SdsSourceVariableAnalysis *symbol)
{
  SdsSourceScopeOwner *owner;
  SdsSourceScopeOwner *scope_owner;
  SdsExpression *variable_node;
  unsigned int identity;

  variable_node = make_variable_node((int)symbol);
  identity = ccm_expression_identity((const SdsExpression *)variable_node);
  for ( owner = (SdsSourceScopeOwner *)ccm_identity_bucket(identity);
        owner && ((owner->binding_success_flags & 6) != 6 || owner->expression_identity != identity || !ccm_same_expression((int)variable_node, (int)owner->promotion_expression));
        owner = owner->next_in_identity_bucket )
  {
    ;
  }
  if ( owner )
    return owner;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
  {
    if ( symbol == scope_owner->source_analysis_or_payload )
      return scope_owner;
  }
  if ( symbol->storage_class == SDS_SYMBOL_SPLIT_OBJECT )
    ccm_template_error(str_sym_to_objn);
  return 0;
}
