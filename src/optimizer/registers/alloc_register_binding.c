#include "compiler_abi.h"
#include "options_file.h"
extern int registers_taken;
extern long long __cdecl avail_asn(void *selection_bitmap, int reset_event_flags);
extern int __cdecl record_allocation(int, char, int);
extern unsigned int register_masks[24];
extern int allocation_size;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl allocate_rule_register(char, int, char *Source);
extern int __cdecl mark_register_lives(int, int);
extern int __cdecl alloc_reg_scope(int);
int __cdecl alloc_register_binding(SdsSourceVariableAnalysis *source_variable, SdsSourceBinding *binding);

int __cdecl alloc_register_binding(SdsSourceVariableAnalysis *source_variable, SdsSourceBinding *binding)
{
  char type_class;
  struct SdsSourceBinding *alias_recorded;
  int reset_event_flags;
  struct SdsSourceBinding *alias_taken;
  struct SdsSourceBinding *alias_preferred;
  int chosen_register;
  int location_value;
  struct SdsSourceBinding *owner_binding;
  struct SdsSourceBinding *preferred_binding;

  if ( compiler_options.track_scope_lifetimes )
  {
    if ( (binding->binding_flags & 0x20) != 0 )
    {
      reset_event_flags = 1;
      registers_taken = 0;
      for ( alias_taken = binding->alias_next_candidate; alias_taken; alias_taken = alias_taken->alias_next_candidate )
      {
        if ( (alias_taken->binding_flags & 0x81) == 0 )
        {
          registers_taken |= (unsigned long long)avail_asn(
                                                                      alias_taken->statement_index_bitmap,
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
          for ( owner_binding = binding->scope_or_alias_owner_candidate->first_binding; owner_binding; owner_binding = owner_binding->next_in_owner_list_candidate )
          {
            if ( !owner_binding->redirect_binding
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
      CCM1Q_SPLIT_U64(
        registers_taken,
        allocation_size,
        avail_asn(binding->statement_index_bitmap, 1));
      location_value = -1;
      for ( preferred_binding = binding->scope_or_alias_owner_candidate->first_binding; preferred_binding; preferred_binding = preferred_binding->next_in_owner_list_candidate )
      {
        if ( !preferred_binding->redirect_binding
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
    chosen_register = allocate_rule_register(type_class, location_value, 0);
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
            alias_recorded->scope_or_alias_owner_candidate->binding_success_flags |= 8u;
            record_allocation((int)alias_recorded, 97, chosen_register);
          }
        }
      }
      else
      {
        binding->scope_or_alias_owner_candidate->binding_success_flags |= 8u;
        record_allocation((int)binding, 97, chosen_register);
      }
      mark_register_lives((int)source_variable, chosen_register);
      return 1;
    }
  }
  else if ( alloc_reg_scope((int)source_variable) )
  {
    record_allocation((int)binding, 97, source_variable->storage_value);
    return 1;
  }
  else
  {
    return 0;
  }
}
