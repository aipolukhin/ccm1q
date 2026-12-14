#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "options_file.h"

extern SdsSourceBinding *ccm1q_cost_head;
int poll_break(void);
extern int poll_break_counter;
extern char str_allocfreq_null_sn[];
int alloc_param(SdsSourceBinding *binding, SdsSourceVariableAnalysis *source_variable, signed char *already_placed);
extern char str_allocfreq_savings_0[];
int weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
int cost_threshold(int signed_kind, int signed_marker);
SdsSourceBinding *cost_order_lower(SdsSourceBinding *binding);
int alloc_expression(SdsSourceBinding *binding, SdsExpression *node, signed char *already_placed);
int alloc_locvar(SdsSourceBinding *binding, SdsSourceVariableAnalysis *source_variable, signed char *already_placed);
int allocfreq(unsigned int ignored_argument, signed char already_placed)
{
  int result;
  int weighted_score;
  SdsSourceScopeOwner *expression_owner;
  struct SdsSourceBinding *cost_parent_chain;
  SdsSourceScopeOwner *scope_or_alias_owner_candidate;
  SdsSourceVariableAnalysis *source_variable;
  SdsSourceBinding *binding;
  int next_in_cost_order;

restart_binding_sweep:
  result = (int)ccm1q_cost_head;
  for ( binding = ccm1q_cost_head; binding; binding = (SdsSourceBinding *)next_in_cost_order )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    next_in_cost_order = (int)binding->next_in_cost_order;
    if ( (binding->binding_flags & 0x81) != 0 )
      goto advance_binding;
    if ( (binding->cost_kind & 0xFFFFFFF8) == 0x10 )
      goto allocate_related_expression;
    scope_or_alias_owner_candidate = binding->scope_or_alias_owner_candidate;
    if ( (scope_or_alias_owner_candidate->owner_flags & SDS_OWNER_ADDRESS_EXPRESSION) != 0 )
      goto advance_binding;
    source_variable = (SdsSourceVariableAnalysis *)scope_or_alias_owner_candidate->source_analysis_or_payload;
    if ( !source_variable )
      report_internal_error(str_allocfreq_null_sn);
    if ( (source_variable->flags & 0x200) != 0 )
    {
      if ( !alloc_param(binding, source_variable, &already_placed) )
        goto restart_binding_sweep;
      goto advance_binding;
    }
    if ( (source_variable->flags & 0x100) == 0 )
    {
allocate_related_expression:
      if ( binding->cost_kind == 18
        && (binding->binding_flags & 2) == 0
        && (cost_parent_chain = binding->cost_parent_chain, (cost_parent_chain->binding_flags & 3) != 0) )
      {
        binding->occurrence_scale -= cost_parent_chain->occurrence_scale;
        binding->weighted_occurrence_scale -= cost_parent_chain->weighted_occurrence_scale;
        if ( binding->occurrence_scale < 0 || binding->weighted_occurrence_scale < 0 )
          report_internal_error(str_allocfreq_savings_0);
        binding->weighted_score = weighted_cost(
                                       (const SdsCostPair *)&binding->occurrence_scale,
                                       (const SdsCostPair *)&binding->occurrence_count);
        weighted_score = binding->weighted_score;
        binding->estimated_benefit = weighted_score - cost_threshold(binding->cost_kind, 1);
        binding->ranking_benefit = binding->estimated_benefit;
        binding->binding_flags |= 2u;
        if ( !cost_order_lower(binding) )
          goto restart_binding_sweep;
      }
      else if ( (binding->cost_kind & 0xFFFFFFF8) == 0x10 )
      {
        expression_owner = binding->scope_or_alias_owner_candidate;
        if ( ((binding->cost_kind & 7) != 3 || (expression_owner->owner_flags & (SDS_OWNER_SUBALLOCATED | SDS_OWNER_ADDRESS_EXPRESSION)) == 0)
          && ((binding->cost_kind & 7) != 3 || (expression_owner->owner_flags & SDS_OWNER_AUTO_ADDRESS) != 0)
          && compiler_options.promote_expressions_to_registers
          && !alloc_expression(binding, expression_owner->promotion_expression, &already_placed) )
        {
          goto restart_binding_sweep;
        }
      }
    }
    else if ( !alloc_locvar(binding, source_variable, &already_placed) )
    {
      goto restart_binding_sweep;
    }
advance_binding:
    result = next_in_cost_order;
  }
  return result;
}
