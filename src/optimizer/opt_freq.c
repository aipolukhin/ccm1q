/* Query available assignments
 * over the lifetime bitmap when the descriptor has a nonzero context count. */
#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int lib_printf(const char *const Format, ...);
extern char str_starting_opt_freq[];
extern unsigned int __cdecl dump_blocks(void *);
extern SdsSourceBinding *ccm1q_cost_head;
extern int allocation_list_head;
extern int allocation_list_tail;
extern int __cdecl make_lifetimes(SdsSourceFlowBlock *first_block);
extern SdsSourceBinding *__cdecl cost_order_raise(SdsSourceBinding *binding);
extern int dump_binding_allocations(void);
extern SdsSourceBinding *group_disjoint_bindings();
extern int current_block;
extern char shift_registers;
extern int __cdecl allocfreq(unsigned int ignored_argument, signed char already_placed);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsSourceScopeOwner *__cdecl sym_to_objn(unsigned char *);
extern int __cdecl record_allocation(int, char, int);
extern int __cdecl alloc_reg_scope(int);
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern char has_inline_asm;
extern int __cdecl ccm_template_error(char *Source);
extern char str_opt_freq_no_obj_ndx[];
extern long long __cdecl avail_asn(void *selection_bitmap, int reset_event_flags);
extern int __cdecl mark_frame_lives(int, int);
extern int current_function_symbol;
extern int poll_break();
extern int poll_break_counter;
extern char str_opt_freq_bad_locvar[];
extern int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int registers_taken;
extern int allocation_size;
extern int __cdecl allocate_frame_slot(SdsTypeHeader *type_header, char *Source);
extern int __cdecl alloc_register_binding(SdsSourceVariableAnalysis *source_variable, SdsSourceBinding *binding);
extern char str_bad_objn_address[];
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
extern int owner_ordinal_count;
extern int *__cdecl repl_actions(int *);
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
extern long long __cdecl get_ian_asn(void *source_context);
extern char str_ending_opt_freq[];
void __cdecl opt_freq(void *phase_graph);

void __cdecl opt_freq(void *phase_graph)
{
  SdsSymbol **register_parameter_slot;
  SdsSymbol **frame_parameter_slot;
  SdsEventHandleRecord *first_action_handle;
  SdsSourceBinding *binding;
  bool single_whole_binding;
  SdsBitmapChunk *destination;
  SdsBitmapChunk *source;
  SdsSourceScopeOwner *local_owner;
  int parameter_frame_offset;
  SdsSourceScopeOwner *parameter_owner;
  int frame_parameter_binding;
  int register_parameter_binding;
  unsigned int parameter_register;
  SdsSourceScopeOwner *register_parameter_owner;
  signed char already_placed;
  SdsSourceBinding *raised_binding;
  const SdsSourceBitmapDescriptor *variable_lifetime;
  SdsSymbol *register_parameter;
  SdsSymbol *frame_parameter;
  SdsSourceVariableAnalysis *local_variable;
  SdsSourceVariableAnalysis *unscoped_variable;
  SdsSourceVariableAnalysis *address_taken_variable;
  SdsSourceVariableAnalysis *spilled_variable;
  int saved_current_block;
  SdsSourceVariableAnalysis *source_variable;
  int frame_offset;

  if ( compiler_options.dump_flow_optimization )
  {
    lib_printf(str_starting_opt_freq);
    dump_blocks(phase_graph);
  }
  ccm1q_cost_head = 0;
  allocation_list_head = 0;
  allocation_list_tail = 0;
  if ( compiler_options.allocate_registers_by_frequency || compiler_options.promote_expressions_to_registers )
    make_lifetimes((SdsSourceFlowBlock *)phase_graph);
  for ( raised_binding = ccm1q_cost_head; raised_binding; raised_binding = cost_order_raise(raised_binding) )
    ;
  if ( compiler_options.dump_function_passes )
    dump_binding_allocations();
  group_disjoint_bindings();
  if ( compiler_options.dump_function_passes )
    dump_binding_allocations();
  saved_current_block = current_block;
  current_block = (int)phase_graph;
  already_placed = shift_registers != 0;
  if ( compiler_options.allocate_registers_by_frequency )
    allocfreq((unsigned int)ccm1q_cost_head, already_placed);
  if ( !compiler_options.allocate_registers_by_frequency || has_inline_asm )
  {
    source_variable = (SdsSourceVariableAnalysis *)ccm_function_descriptor(&function_type);
    while ( 1 )
    {
      register_parameter_slot = next_parameter_record((SdsSymbol **)&source_variable, (SdsSymbol **)&source_variable);
      register_parameter = *register_parameter_slot;
      if ( (*register_parameter_slot)->record_class == SDS_SYMBOL_FORMAL_END )
        break;
      if ( (register_parameter->flags & 0x200) != 0
        && register_parameter->record_class == SDS_SYMBOL_FRAME_OBJECT
        && ccm_source_lookup(source_variable, 0, 1)
        && (has_inline_asm && (register_parameter->flags & 0x800) != 0 || !compiler_options.allocate_registers_by_frequency && (compiler_options.allocate_registers_by_cost || (register_parameter->flags & 0x800) != 0)) )
      {
        if ( alloc_reg_scope((int)source_variable) )
        {
          already_placed = 1;
          register_parameter_owner = sym_to_objn(source_variable);
          if ( register_parameter_owner )
          {
            register_parameter_owner->binding_success_flags |= 8u;
            parameter_register = source_variable->storage_value;
            for ( register_parameter_binding = (int)register_parameter_owner->first_binding; register_parameter_binding; register_parameter_binding = *(unsigned int *)(register_parameter_binding + 4) )
            {
              if ( !*(unsigned int *)(register_parameter_binding + 32) && (*(unsigned char *)(register_parameter_binding + 48) & 1) == 0 )
              {
                *(unsigned char *)(register_parameter_binding + 49) = register_parameter_owner->source_cost_kind;
                record_allocation(register_parameter_binding, 97, parameter_register);
              }
            }
          }
        }
      }
    }
  }
  source_variable = (SdsSourceVariableAnalysis *)ccm_function_descriptor(&function_type);
  while ( 1 )
  {
    frame_parameter_slot = next_parameter_record((SdsSymbol **)&source_variable, (SdsSymbol **)&source_variable);
    frame_parameter = *frame_parameter_slot;
    if ( (*frame_parameter_slot)->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    if ( (frame_parameter->flags & 0x200) != 0 && (!compiler_options.allocate_registers_by_frequency || frame_parameter->record_class == SDS_SYMBOL_SPLIT_OBJECT) )
    {
      parameter_owner = sym_to_objn(source_variable);
      if ( !parameter_owner )
        ccm_template_error(str_opt_freq_no_obj_ndx);
      if ( source_variable->storage_class != 102 )
        parameter_owner->binding_success_flags |= 0x20u;
      for ( frame_parameter_binding = (int)parameter_owner->first_binding; frame_parameter_binding; frame_parameter_binding = *(unsigned int *)(frame_parameter_binding + 4) )
      {
        if ( !*(unsigned int *)(frame_parameter_binding + 32) && (*(unsigned char *)(frame_parameter_binding + 48) & 1) == 0 )
        {
          avail_asn(*(void **)(frame_parameter_binding + 44), 1);
          parameter_frame_offset = parameter_owner->guarded_source_value;
          *(unsigned char *)(frame_parameter_binding + 49) = parameter_owner->source_cost_kind;
          record_allocation(frame_parameter_binding, 96, parameter_frame_offset);
          mark_frame_lives((int)source_variable, parameter_frame_offset);
        }
      }
    }
  }
  for ( source_variable = (SdsSourceVariableAnalysis *)current_function_symbol;
        source_variable;
        source_variable = (SdsSourceVariableAnalysis *)source_variable->location_records )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    local_variable = source_variable;
    if ( source_variable->storage_class == 114 )
    {
      while ( (*next_parameter_record(
                  (SdsSymbol **)&source_variable,
                  (SdsSymbol **)&source_variable))->record_class != SDS_SYMBOL_FORMAL_END )
        ;
    }
    else if ( (source_variable->flags & 0x100) != 0 && source_variable->storage_class != 97 )
    {
      if ( source_variable->storage_class != 96 && source_variable->storage_class != 102 )
        ccm_template_error(str_opt_freq_bad_locvar);
      if ( ((compiler_options.allocate_registers_by_frequency == 0 ? 2 : 0x20000) & local_variable->flags) != 0
        || has_inline_asm
        || compiler_options.scope_owner_limit && compiler_options.scope_owner_limit <= (unsigned int)(owner_ordinal_count + 1) )
      {
        local_owner = sym_to_objn(source_variable);
        if ( compiler_options.track_scope_lifetimes && local_owner )
        {
          if ( (source_variable->flags & 0x400000) == 0
            || (source_variable->flags & 0x400) != 0
            || local_owner->first_binding )
          {
            if ( (local_owner->binding_success_flags & 0x10) == 0 && ccm_source_lookup(source_variable, 0, 0) && local_owner->first_binding )
            {
              binding = local_owner->first_binding;
              single_whole_binding = !binding->next_in_owner_list_candidate
                && !bv_cmp(binding->statement_index_bitmap, local_owner->second_binding->statement_index_bitmap);
              while ( binding )
              {
                if ( !binding->redirect_binding && (binding->binding_flags & 1) == 0 )
                {
                  if ( ccm_source_lookup(source_variable, 0, 0) && alloc_register_binding(source_variable, binding) )
                  {
                    already_placed = 1;
                  }
                  else
                  {
                    spilled_variable = source_variable;
                    CCM1Q_SPLIT_U64(
                      registers_taken,
                      allocation_size,
                      avail_asn(binding->statement_index_bitmap, 1));
                    frame_offset = allocate_frame_slot(&spilled_variable->type_header, 0);
                    if ( spilled_variable->storage_class != 102 )
                      source_variable->storage_value = frame_offset;
                    binding->cost_kind = local_owner->source_cost_kind;
                    record_allocation((int)binding, 96, frame_offset);
                    if ( single_whole_binding )
                      local_owner->binding_success_flags |= 0x20u;
                    else
                      local_owner->binding_success_flags |= 8u;
                    mark_frame_lives((int)source_variable, frame_offset);
                  }
                }
                binding = binding->next_in_owner_list_candidate;
              }
            }
            else
            {
              address_taken_variable = source_variable;
              if ( source_variable->storage_class != 96 )
                ccm_template_error(str_bad_objn_address);
              if ( (local_owner->binding_success_flags & 0x10) != 0
                || !ccm_source_lookup(source_variable, 0, 0)
                || !alloc_reg_scope((int)source_variable) )
              {
                variable_lifetime = source_variable->lifetime_descriptor;
                source = variable_lifetime->bitmap;
                if ( variable_lifetime->context_count )
                {
                  if ( local_owner->second_binding )
                  {
                    destination = bv_new(statement_count, 0);
                    bv_cpy(destination, local_owner->second_binding->statement_index_bitmap);
                    bv_or(destination, source);
                    source = destination;
                  }
                  CCM1Q_SPLIT_U64(registers_taken, allocation_size, avail_asn(source, 1));
                  frame_offset = allocate_frame_slot(&address_taken_variable->type_header, 0);
                  source_variable->storage_value = frame_offset;
                  local_owner->binding_success_flags |= 0x20u;
                  mark_frame_lives(0, frame_offset);
                  if ( local_owner->second_binding )
                    free_bitmap(destination);
                }
                else
                {
                  source_variable->storage_class = 102;
                  source_variable->storage_value = 0;
                }
              }
            }
          }
          else
          {
            source_variable->storage_class = 102;
            source_variable->storage_value = 0;
          }
        }
        else if ( ccm_source_lookup(source_variable, 0, 0) && alloc_reg_scope((int)source_variable) )
        {
          already_placed = 1;
        }
        else
        {
          unscoped_variable = source_variable;
          if ( source_variable->lifetime_descriptor->context_count )
          {
            CCM1Q_SPLIT_U64(
              registers_taken,
              allocation_size,
              avail_asn(source_variable->lifetime_descriptor->bitmap, 1));
            frame_offset = allocate_frame_slot(&unscoped_variable->type_header, 0);
            source_variable->storage_value = frame_offset;
            mark_frame_lives(0, frame_offset);
          }
          else
          {
            source_variable->storage_class = 102;
            source_variable->storage_value = 0;
          }
        }
      }
      else
      {
        source_variable->storage_class = 102;
        source_variable->storage_value = 0;
      }
    }
  }
  if ( !compiler_options.allocate_registers_by_frequency )
    allocfreq((unsigned int)ccm1q_cost_head, already_placed);
  if ( compiler_options.dump_function_passes )
    dump_binding_allocations();
  repl_actions((int *)phase_graph);
  first_action_handle = get_act_handle(0);
  CCM1Q_SPLIT_U64(registers_taken, allocation_size, get_ian_asn(first_action_handle));
  if ( compiler_options.dump_flow_optimization )
  {
    lib_printf(str_ending_opt_freq);
    dump_blocks(phase_graph);
  }
  current_block = saved_current_block;
}
