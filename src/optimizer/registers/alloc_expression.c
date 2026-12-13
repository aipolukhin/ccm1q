#include "compiler_abi.h"
extern int __cdecl cost_threshold(int signed_kind, int signed_marker);
extern int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern SdsCostPair ccm1q_ref_coefficients;
extern int registers_taken;
extern int allocation_size;
extern long long __cdecl avail_asn(void *selection_bitmap, int reset_event_flags);
extern int __cdecl allocate_rule_register(char, int, char *Source);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern void __cdecl consume_parent_cost(SdsSourceBinding *binding, int consumed_first, int consumed_second);
extern int __cdecl record_allocation(int, char, int);
extern int __cdecl backend_clone_expression_form(int, int);
extern int __cdecl ccm_make_register_load(int, int);
extern SdsAction *__cdecl bb_acexp(unsigned int event_index, SdsExpression *expression, unsigned int sequence);
extern unsigned int ccm1q_ref_sequence;
extern int __cdecl mark_register_lives(int, int);
int __cdecl alloc_expression(SdsSourceBinding *binding, SdsExpression *node, signed char *already_placed);

int __cdecl alloc_expression(SdsSourceBinding *binding, SdsExpression *node, signed char *already_placed)
{
  int register_choice;
  int expression_clone;
  int consumed_first;
  SdsSourceScopeOwner *owner;
  char expression_class;
  int chosen_register;
  struct SdsSourceBinding *parent_binding;
  int threshold;
  SdsExpression *register_load;

  threshold = cost_threshold(binding->cost_kind, *already_placed);
  if ( binding->cost_kind == 18 )
  {
    for ( parent_binding = binding->cost_parent_chain; parent_binding && parent_binding->cost_kind == 18; parent_binding = parent_binding->cost_parent_chain )
      threshold += weighted_cost(0, &ccm1q_ref_coefficients);
  }
  if ( binding->weighted_score < threshold )
    return 1;
  CCM1Q_SPLIT_U64(registers_taken, allocation_size, avail_asn(binding->statement_index_bitmap, 1));
  if ( (node->flags & 4) != 0 )
  {
    register_choice = allocate_rule_register(node->saved_type_class, -1, 0);
  }
  else
  {
    expression_class = backend_type_class(&node->type_header);
    register_choice = allocate_rule_register(expression_class, -1, 0);
  }
  chosen_register = register_choice;
  if ( register_choice == -1 )
    return 1;
  if ( (binding->cost_kind & 7) == 2 )
  {
    consumed_first = binding->occurrence_count;
    if ( consumed_first )
      --consumed_first;
    consume_parent_cost(binding, consumed_first, binding->weighted_occurrence_count);
  }
  record_allocation((int)binding, 97, chosen_register);
  owner = binding->scope_or_alias_owner_candidate;
  owner->binding_success_flags |= 0x10u;
  owner->selected_register = chosen_register;
  expression_clone = backend_clone_expression_form((int)node, 1);
  register_load = (SdsExpression *)ccm_make_register_load(expression_clone, chosen_register);
  bb_acexp(owner->location_event_index, register_load, ++ccm1q_ref_sequence);
  mark_register_lives(0, chosen_register);
  if ( *already_placed )
    return 1;
  *already_placed = 1;
  return 0;
}
