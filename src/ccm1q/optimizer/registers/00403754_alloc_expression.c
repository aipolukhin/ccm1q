/* 00403754 alloc_expression (READ: an expression binding (cost kinds 0x10-0x17) given a register of its class when its weighted score beats the threshold: record_allocation 97, the owner flagged 0x10, a register load of the expression's clone appended at the owner's event (bb_acexp); allocfreq calls it under opt_2b) */
#include "ccm1q_raw.h"
extern int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");
extern int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");
extern SdsCostPairCandidate ccm1q_ref_004a4b68 __asm__("DAT_004a4b68");
extern int registers_taken __asm__("DAT_004bdc24");
extern int allocation_size __asm__("DAT_004bdc20");
extern __int64 __cdecl avail_asn(void *selection_bitmap, int reset_event_flags) __asm__("FUN_00406726");
extern int __cdecl allocate_rule_register(char, int, char *Source) __asm__("FUN_004340d0");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern void __cdecl consume_parent_cost(SdsSourceBindingCandidate *binding, int consumed_first, int consumed_second) __asm__("FUN_0040444d");
extern int __cdecl record_allocation(int, char, int) __asm__("FUN_00402b7c");
extern int __cdecl backend_clone_expression_form(int, int) __asm__("FUN_004215d8");
extern int __cdecl ccm_make_register_load(int, int) __asm__("FUN_00421496");
extern SdsCompilerActionCandidate *__cdecl bb_acexp(unsigned int event_index, SdsNodeCandidate *expression, unsigned int sequence) __asm__("FUN_004082c2");
extern unsigned int ccm1q_ref_004a1108 __asm__("DAT_004a1108");
extern int __cdecl mark_register_lives(int, int) __asm__("FUN_0040696f");
int __cdecl alloc_expression(SdsSourceBindingCandidate *binding, SdsNodeCandidate *node, signed __int8 *already_placed) __asm__("FUN_00403754");

int __cdecl alloc_expression(SdsSourceBindingCandidate *binding, SdsNodeCandidate *node, signed __int8 *already_placed)
{
  int register_choice; // eax
  int expression_clone; // eax
  int consumed_first; // [esp+Ch] [ebp-20h]
  SdsSourceScopeOwnerCandidate *owner; // [esp+14h] [ebp-18h]
  char expression_class; // [esp+18h] [ebp-14h]
  int chosen_register; // [esp+1Ch] [ebp-10h]
  struct SdsSourceBindingCandidate *parent_binding; // [esp+20h] [ebp-Ch]
  int threshold; // [esp+24h] [ebp-8h]
  SdsNodeCandidate *register_load; // [esp+38h] [ebp+Ch]

  threshold = cost_threshold(binding->cost_kind_31, *already_placed);
  if ( binding->cost_kind_31 == 18 )
  {
    for ( parent_binding = binding->cost_parent_chain_34; parent_binding && parent_binding->cost_kind_31 == 18; parent_binding = parent_binding->cost_parent_chain_34 )
      threshold += weighted_cost(nullptr, &ccm1q_ref_004a4b68);
  }
  if ( binding->weighted_score_48 < threshold )
    return 1;
  __SET_PAIR__(registers_taken, allocation_size, avail_asn(binding->statement_index_bitmap_2c, 1));
  if ( (node->flags_candidate & 4) != 0 )
  {
    register_choice = allocate_rule_register(node->preserved_type_class_or_unknown_2c, -1, nullptr);
  }
  else
  {
    expression_class = backend_type_class(&node->type_header);
    register_choice = allocate_rule_register(expression_class, -1, nullptr);
  }
  chosen_register = register_choice;
  if ( register_choice == -1 )
    return 1;
  if ( (binding->cost_kind_31 & 7) == 2 )
  {
    consumed_first = binding->cost_count_38;
    if ( consumed_first )
      --consumed_first;
    consume_parent_cost(binding, consumed_first, binding->cost_count_3c);
  }
  record_allocation((int)binding, 97, chosen_register);
  owner = binding->scope_or_alias_owner_candidate;
  owner->binding_success_flags_14 |= 0x10u;
  owner->selected_register_2c = chosen_register;
  expression_clone = backend_clone_expression_form((int)node, 1);
  register_load = (SdsNodeCandidate *)ccm_make_register_load(expression_clone, chosen_register);
  bb_acexp(owner->location_event_index_18, register_load, ++ccm1q_ref_004a1108);
  mark_register_lives(0, chosen_register);
  if ( *already_placed )
    return 1;
  *already_placed = 1;
  return 0;
}
