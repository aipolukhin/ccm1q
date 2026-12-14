#include "compiler_abi.h"
#include "object_uses.h"


void set_owner_access(SdsSourceScopeOwner *owner, signed char access_kind, const SdsCostPair *cost,
                      SdsExpression *expression, const SdsCostPair *inner_cost)
{
  if ( !owner )
    return;

  owner->source_cost_kind = access_kind;
  owner->first_cost_scale = cost->first;
  owner->second_cost_scale = cost->second;
  if ( access_kind == SDS_ACCESS_COST_PARENT )
  {
    SdsSourceScopeOwner *operand_owner = get_expression_owner(expression, owner->owner_flags & SDS_OWNER_VARIANT,
                                                                  owner->source_analysis_or_payload);
    expression->rewrite_owner = (unsigned int)operand_owner;
    set_owner_access(operand_owner, SDS_ACCESS_COST_COMPUTED, inner_cost, 0, 0);
    owner->parent_cost_owner = operand_owner;
  }
  else
  {
    owner->parent_cost_owner = 0;
  }
}
