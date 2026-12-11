/* 004030e1 allocfreq (BINARY_PREFIX: strings allocfreq - ...) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *ccm1q_cost_head __asm__("DAT_004b7094");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_allocfreq_null_sn[] __asm__("s_allocfreq_-_null_sn_004a14b8");
extern int __cdecl alloc_param(SdsSourceBindingCandidate *binding, SdsSourceVariableAnalysisCandidate *source_variable, signed __int8 *already_placed) __asm__("FUN_004033c4");
extern char str_allocfreq_savings_0[] __asm__("s_allocfreq_-_savings_<_0_004a14cc");
extern int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");
extern int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");
extern SdsSourceBindingCandidate *__cdecl cost_order_lower(SdsSourceBindingCandidate *binding) __asm__("FUN_0040450b");
extern char opt_2b __asm__("DAT_004be66b");
extern int __cdecl alloc_expression(SdsSourceBindingCandidate *binding, SdsNodeCandidate *node, signed __int8 *already_placed) __asm__("FUN_00403754");
extern int __cdecl alloc_locvar(SdsSourceBindingCandidate *binding, SdsSourceVariableAnalysisCandidate *source_variable, signed __int8 *already_placed) __asm__("FUN_00403615");
int __cdecl allocfreq(unsigned int ignored_argument, signed __int8 already_placed) __asm__("FUN_004030e1");

int __cdecl allocfreq(unsigned int ignored_argument, signed __int8 already_placed)
{
  int result; // eax
  int weighted_score_48; // ebx
  SdsSourceScopeOwnerCandidate *expression_owner; // [esp+Ch] [ebp-20h]
  struct SdsSourceBindingCandidate *cost_parent_chain_34; // [esp+14h] [ebp-18h]
  SdsSourceScopeOwnerCandidate *scope_or_alias_owner_candidate; // [esp+18h] [ebp-14h]
  SdsSourceVariableAnalysisCandidate *source_variable; // [esp+20h] [ebp-Ch]
  SdsSourceBindingCandidate *binding; // [esp+24h] [ebp-8h]
  int next_in_cost_order; // [esp+28h] [ebp-4h]

LABEL_1:
  result = (int)ccm1q_cost_head;
  for ( binding = ccm1q_cost_head; binding; binding = (SdsSourceBindingCandidate *)next_in_cost_order )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    next_in_cost_order = (int)binding->next_in_cost_order;
    if ( (binding->binding_flags & 0x81) != 0 )
      goto LABEL_2;
    if ( (binding->cost_kind_31 & 0xFFFFFFF8) == 0x10 )
      goto LABEL_37;
    scope_or_alias_owner_candidate = binding->scope_or_alias_owner_candidate;
    if ( (scope_or_alias_owner_candidate->binding_success_flags_14 & 0x10) != 0 )
      goto LABEL_2;
    source_variable = (SdsSourceVariableAnalysisCandidate *)scope_or_alias_owner_candidate->source_analysis_or_payload_24;
    if ( !source_variable )
      ccm_template_error(str_allocfreq_null_sn);
    if ( (source_variable->flags_08 & 0x200) != 0 )
    {
      if ( !alloc_param(binding, source_variable, &already_placed) )
        goto LABEL_1;
      goto LABEL_2;
    }
    if ( (source_variable->flags_08 & 0x100) == 0 )
    {
LABEL_37:
      if ( binding->cost_kind_31 == 18
        && (binding->binding_flags & 2) == 0
        && (cost_parent_chain_34 = binding->cost_parent_chain_34, (cost_parent_chain_34->binding_flags & 3) != 0) )
      {
        binding->cost_scale_40 -= cost_parent_chain_34->cost_scale_40;
        binding->cost_scale_44 -= cost_parent_chain_34->cost_scale_44;
        if ( binding->cost_scale_40 < 0 || binding->cost_scale_44 < 0 )
          ccm_template_error(str_allocfreq_savings_0);
        binding->weighted_score_48 = weighted_cost(
                                       (const SdsCostPairCandidate *)&binding->cost_scale_40,
                                       (const SdsCostPairCandidate *)&binding->cost_count_38);
        weighted_score_48 = binding->weighted_score_48;
        binding->surplus_4c = weighted_score_48 - cost_threshold(binding->cost_kind_31, 1);
        binding->surplus_50 = binding->surplus_4c;
        binding->binding_flags |= 2u;
        if ( !cost_order_lower(binding) )
          goto LABEL_1;
      }
      else if ( (binding->cost_kind_31 & 0xFFFFFFF8) == 0x10 )
      {
        expression_owner = binding->scope_or_alias_owner_candidate;
        if ( ((binding->cost_kind_31 & 7) != 3 || (expression_owner->binding_success_flags_14 & 0x18) == 0)
          && ((binding->cost_kind_31 & 7) != 3 || (expression_owner->binding_success_flags_14 & 0x20) != 0)
          && opt_2b
          && !alloc_expression(binding, expression_owner->promotion_expression_0c, &already_placed) )
        {
          goto LABEL_1;
        }
      }
    }
    else if ( !alloc_locvar(binding, source_variable, &already_placed) )
    {
      goto LABEL_1;
    }
LABEL_2:
    result = next_in_cost_order;
  }
  return result;
}
