/* Query available assignments
 * over the lifetime bitmap when the descriptor has a nonzero context count. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "flow_blocks.h"
#include "statement_allocation.h"
#include "flow_lists.h"
#include "options_file.h"
#include "symbol_kinds.h"
#include "symbol_lookup.h"

int lib_printf(const char *const Format, ...);
extern char str_starting_opt_freq[];
unsigned int dump_blocks(void *);
extern SdsSourceBinding *ccm1q_cost_head;
extern int allocation_list_head;
extern int allocation_list_tail;
int make_lifetimes(SdsSourceFlowBlock *first_block);
SdsSourceBinding *cost_order_raise(SdsSourceBinding *binding);
int dump_binding_allocations(void);
SdsSourceBinding *group_disjoint_bindings(void);
extern char shift_registers;
int allocfreq(unsigned int ignored_argument, signed char already_placed);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
int record_allocation(int, char, int);
int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern char has_inline_asm;
extern char str_opt_freq_no_obj_ndx[];
long long avail_asn(void *selection_bitmap, int reset_event_flags);
int mark_frame_lives(int, int);
int poll_break(void);
extern int poll_break_counter;
extern char str_opt_freq_bad_locvar[];
int bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int registers_taken;
extern int allocation_size;
int allocate_frame_slot(SdsTypeHeader *type_header, char *Source);
int alloc_register_binding(SdsSourceVariableAnalysis *source_variable, SdsSourceBinding *binding);
extern char str_bad_objn_address[];
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
int free_bitmap(SdsBitmapChunk *bitmap);
extern int owner_ordinal_count;
int *repl_actions(int *);
SdsEventHandleRecord *get_act_handle(unsigned int event_index);
extern char str_ending_opt_freq[];
void opt_freq(void *phase_graph)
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
  SdsSourceBinding *frame_parameter_binding;
  SdsSourceBinding *register_parameter_binding;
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
  SdsSourceFlowBlock *saved_current_block;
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
  current_block = phase_graph;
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
        if ( alloc_reg_scope(source_variable) )
        {
          already_placed = 1;
          register_parameter_owner = find_source_object_owner(source_variable);
          if ( register_parameter_owner )
          {
            register_parameter_owner->owner_flags |= SDS_OWNER_SUBALLOCATED;
            parameter_register = source_variable->storage_value;
            for ( register_parameter_binding = register_parameter_owner->first_binding;
                  register_parameter_binding;
                  register_parameter_binding = register_parameter_binding->next_in_owner_list_candidate )
            {
              if ( !register_parameter_binding->redirect_binding && (register_parameter_binding->binding_flags & 1) == 0 )
              {
                register_parameter_binding->cost_kind = register_parameter_owner->source_cost_kind;
                record_allocation((int)register_parameter_binding, SDS_SYMBOL_REGISTER_OBJECT, parameter_register);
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
      parameter_owner = find_source_object_owner(source_variable);
      if ( !parameter_owner )
        report_internal_error(str_opt_freq_no_obj_ndx);
      if ( source_variable->storage_class != 102 )
        parameter_owner->owner_flags |= SDS_OWNER_AUTO_ADDRESS;
      for ( frame_parameter_binding = parameter_owner->first_binding;
            frame_parameter_binding;
            frame_parameter_binding = frame_parameter_binding->next_in_owner_list_candidate )
      {
        if ( !frame_parameter_binding->redirect_binding && (frame_parameter_binding->binding_flags & 1) == 0 )
        {
          avail_asn(frame_parameter_binding->statement_index_bitmap, 1);
          parameter_frame_offset = parameter_owner->argument_frame_offset;
          frame_parameter_binding->cost_kind = parameter_owner->source_cost_kind;
          record_allocation((int)frame_parameter_binding, SDS_SYMBOL_FRAME_OBJECT, parameter_frame_offset);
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
        report_internal_error(str_opt_freq_bad_locvar);
      if ( ((compiler_options.allocate_registers_by_frequency == 0 ? 2 : 0x20000) & local_variable->flags) != 0
        || has_inline_asm
        || compiler_options.scope_owner_limit && compiler_options.scope_owner_limit <= (unsigned int)(owner_ordinal_count + 1) )
      {
        local_owner = find_source_object_owner(source_variable);
        if ( compiler_options.track_scope_lifetimes && local_owner )
        {
          if ( (source_variable->flags & 0x400000) == 0
            || (source_variable->flags & 0x400) != 0
            || local_owner->first_binding )
          {
            if ( (local_owner->owner_flags & SDS_OWNER_ADDRESS_EXPRESSION) == 0 && ccm_source_lookup(source_variable, 0, 0) && local_owner->first_binding )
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
                      local_owner->owner_flags |= SDS_OWNER_AUTO_ADDRESS;
                    else
                      local_owner->owner_flags |= SDS_OWNER_SUBALLOCATED;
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
                report_internal_error(str_bad_objn_address);
              if ( (local_owner->owner_flags & SDS_OWNER_ADDRESS_EXPRESSION) != 0
                || !ccm_source_lookup(source_variable, 0, 0)
                || !alloc_reg_scope(source_variable) )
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
                  local_owner->owner_flags |= SDS_OWNER_AUTO_ADDRESS;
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
        else if ( ccm_source_lookup(source_variable, 0, 0) && alloc_reg_scope(source_variable) )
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
  CCM1Q_SPLIT_U64(registers_taken, allocation_size, read_statement_allocation((const SdsSourceStatement *)first_action_handle));
  if ( compiler_options.dump_flow_optimization )
  {
    lib_printf(str_ending_opt_freq);
    dump_blocks(phase_graph);
  }
  current_block = saved_current_block;
}
