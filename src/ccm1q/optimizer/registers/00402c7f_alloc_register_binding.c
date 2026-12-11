/* 00402c7f alloc_register_binding (READ: opt_30: a register for a binding (an alias group ORs its aliases' avail_asn), the owner's preferred register first, record_allocation and mark_register_lives; else alloc_reg_scope) */
#include "ccm1q_raw.h"
extern int registers_taken __asm__("DAT_004bdc24");
extern __int64 __cdecl avail_asn(void *selection_bitmap, int reset_event_flags) __asm__("FUN_00406726");
extern int __cdecl record_allocation(int, char, int) __asm__("FUN_00402b7c");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl allocate_rule_register(char, int, char *Source) __asm__("FUN_004340d0");
extern int __cdecl mark_register_lives(int, int) __asm__("FUN_0040696f");
extern int __cdecl alloc_reg_scope(int) __asm__("FUN_00403013");
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
int __cdecl alloc_register_binding(SdsSourceVariableAnalysisCandidate *source_variable, SdsSourceBindingCandidate *binding) __asm__("FUN_00402c7f");

int __cdecl alloc_register_binding(SdsSourceVariableAnalysisCandidate *source_variable, SdsSourceBindingCandidate *binding)
{
  char type_class; // al
  struct SdsSourceBindingCandidate *alias_recorded; // [esp+Ch] [ebp-24h]
  int reset_event_flags; // [esp+18h] [ebp-18h]
  struct SdsSourceBindingCandidate *alias_taken; // [esp+1Ch] [ebp-14h]
  struct SdsSourceBindingCandidate *alias_preferred; // [esp+1Ch] [ebp-14h]
  int chosen_register; // [esp+20h] [ebp-10h]
  int location_value; // [esp+24h] [ebp-Ch]
  struct SdsSourceBindingCandidate *owner_binding; // [esp+28h] [ebp-8h]
  struct SdsSourceBindingCandidate *preferred_binding; // [esp+28h] [ebp-8h]

  if ( opt_30_scope_lifetimes )
  {
    if ( (binding->binding_flags & 0x20) != 0 )
    {
      reset_event_flags = 1;
      registers_taken = 0;
      for ( alias_taken = binding->alias_next_candidate; alias_taken; alias_taken = alias_taken->alias_next_candidate )
      {
        if ( (alias_taken->binding_flags & 0x81) == 0 )
        {
          registers_taken |= (unsigned __int64)avail_asn(
                                                                      alias_taken->statement_index_bitmap_2c,
                                                                      reset_event_flags) >> 32;
          reset_event_flags = 0;
        }
      }
      if ( reset_event_flags )
      {
        record_allocation((int)binding, 0, 0);
        return 0;
      }
      location_value = -1;
      for ( alias_preferred = binding->alias_next_candidate; alias_preferred && location_value == -1; alias_preferred = alias_preferred->alias_next_candidate )
      {
        if ( (alias_preferred->binding_flags & 0x81) == 0 )
        {
          for ( owner_binding = binding->scope_or_alias_owner_candidate->first_binding_58; owner_binding; owner_binding = owner_binding->next_in_owner_list_candidate )
          {
            if ( !owner_binding->redirect_binding_20
              && (owner_binding->binding_flags & 1) != 0
              && owner_binding->location_class == 97
              && (register_masks[owner_binding->location_value] & registers_taken) == 0 )
            {
              location_value = owner_binding->location_value;
              break;
            }
          }
        }
      }
    }
    else
    {
      __SET_PAIR__(
        registers_taken,
        allocation_size,
        avail_asn(binding->statement_index_bitmap_2c, 1));
      location_value = -1;
      for ( preferred_binding = binding->scope_or_alias_owner_candidate->first_binding_58; preferred_binding; preferred_binding = preferred_binding->next_in_owner_list_candidate )
      {
        if ( !preferred_binding->redirect_binding_20
          && (preferred_binding->binding_flags & 1) != 0
          && preferred_binding->location_class == 97
          && (register_masks[preferred_binding->location_value] & registers_taken) == 0 )
        {
          location_value = preferred_binding->location_value;
          break;
        }
      }
    }
    type_class = backend_type_class(&source_variable->type_header);
    chosen_register = allocate_rule_register(type_class, location_value, nullptr);
    if ( chosen_register == -1 )
    {
      if ( (binding->binding_flags & 0x20) != 0 )
        record_allocation((int)binding, 0, 0);
      return 0;
    }
    else
    {
      if ( (binding->binding_flags & 0x20) != 0 )
      {
        record_allocation((int)binding, 97, chosen_register);
        for ( alias_recorded = binding->alias_next_candidate; alias_recorded; alias_recorded = alias_recorded->alias_next_candidate )
        {
          if ( (alias_recorded->binding_flags & 0x81) == 0 )
          {
            alias_recorded->scope_or_alias_owner_candidate->binding_success_flags_14 |= 8u;
            record_allocation((int)alias_recorded, 97, chosen_register);
          }
        }
      }
      else
      {
        binding->scope_or_alias_owner_candidate->binding_success_flags_14 |= 8u;
        record_allocation((int)binding, 97, chosen_register);
      }
      mark_register_lives((int)source_variable, chosen_register);
      return 1;
    }
  }
  else if ( alloc_reg_scope((int)source_variable) )
  {
    record_allocation((int)binding, 97, source_variable->storage_value_04);
    return 1;
  }
  else
  {
    return 0;
  }
}
