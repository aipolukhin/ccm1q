/* 00401cb0 opt_freq (BINARY_PREFIX: strings opt_freq - ...) */
/* IDA 00401cb0. The variable payload at +0x2c refers to a separate lifetime record. Its +0x10 set is used to
 * find available assignments and its +0x14 gates that query. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_starting_opt_freq[] __asm__("s_==========_starting_opt_freq_===_004a110c");
extern _DWORD __cdecl dump_blocks(void *) __asm__("FUN_004720d0");
extern char opt_38 __asm__("DAT_004be678");
extern SdsSourceBindingCandidate *ccm1q_cost_head __asm__("DAT_004b7094");
extern int allocation_list_head __asm__("DAT_004b7090");
extern int allocation_list_tail __asm__("DAT_004b7098");
extern int __cdecl make_lifetimes(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0040394d");
extern char opt_29 __asm__("DAT_004be669");
extern char opt_2b __asm__("DAT_004be66b");
extern SdsSourceBindingCandidate *__cdecl cost_order_raise(SdsSourceBindingCandidate *binding) __asm__("FUN_004042d7");
extern int dump_binding_allocations(void) __asm__("FUN_004026d3");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern SdsSourceBindingCandidate *group_disjoint_bindings() __asm__("FUN_00403d43");
extern int current_block __asm__("DAT_004bd66c");
extern char shift_registers __asm__("DAT_004bd6a0");
extern int __cdecl allocfreq(unsigned int ignored_argument, signed __int8 already_placed) __asm__("FUN_004030e1");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsSourceScopeOwnerCandidate *__cdecl sym_to_objn(_BYTE *) __asm__("FUN_00449935");
extern int __cdecl record_allocation(int, char, int) __asm__("FUN_00402b7c");
extern int __cdecl alloc_reg_scope(int) __asm__("FUN_00403013");
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysisCandidate *source_variable, int require_register_lookup, int force_policy) __asm__("FUN_004045d8");
extern char has_inline_asm __asm__("DAT_004be87c");
extern char opt_24 __asm__("DAT_004be664");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_opt_freq_no_obj_ndx[] __asm__("s_opt_freq,_no_obj_ndx_004a1138");
extern __int64 __cdecl avail_asn(void *selection_bitmap, int reset_event_flags) __asm__("FUN_00406726");
extern int __cdecl mark_frame_lives(int, int) __asm__("FUN_00406aaa");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern char str_opt_freq_bad_locvar[] __asm__("s_opt_freq_-_bad_locvar_004a1150");
extern int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");
extern int registers_taken __asm__("DAT_004bdc24");
extern int allocation_size __asm__("DAT_004bdc20");
extern int __cdecl allocate_frame_slot(SdsTypeHeaderCandidate *type_header, char *Source) __asm__("FUN_00434378");
extern int __cdecl alloc_register_binding(SdsSourceVariableAnalysisCandidate *source_variable, SdsSourceBindingCandidate *binding) __asm__("FUN_00402c7f");
extern char str_bad_objn_address[] __asm__("s_bad_objn_address_004a1168");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
extern unsigned __int16 opt_0e __asm__("DAT_004be64e");
extern int owner_ordinal_count __asm__("DAT_004bd660");
extern int *__cdecl repl_actions(int *) __asm__("FUN_00404ae0");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
extern __int64 __cdecl get_ian_asn(void *source_context) __asm__("FUN_00406540");
extern char str_ending_opt_freq[] __asm__("s_==========_ending_opt_freq_=====_004a117c");
void __cdecl opt_freq(void *phase_graph) __asm__("FUN_00401cb0");

void __cdecl opt_freq(void *phase_graph)
{
  SdsNominalRecordCandidate **register_parameter_slot; // eax
  SdsNominalRecordCandidate **frame_parameter_slot; // eax
  SdsEventHandleRecordCandidate *first_action_handle; // eax
  SdsSourceBindingCandidate *binding; // [esp+18h] [ebp-50h]
  bool single_whole_binding; // [esp+1Ch] [ebp-4Ch]
  SdsBitmapChunkCandidate *destination; // [esp+20h] [ebp-48h]
  SdsBitmapChunkCandidate *source; // [esp+24h] [ebp-44h]
  SdsSourceScopeOwnerCandidate *local_owner; // [esp+30h] [ebp-38h]
  int parameter_frame_offset; // [esp+34h] [ebp-34h]
  SdsSourceScopeOwnerCandidate *parameter_owner; // [esp+38h] [ebp-30h]
  int frame_parameter_binding; // [esp+3Ch] [ebp-2Ch]
  int register_parameter_binding; // [esp+40h] [ebp-28h]
  unsigned int parameter_register; // [esp+44h] [ebp-24h]
  SdsSourceScopeOwnerCandidate *register_parameter_owner; // [esp+48h] [ebp-20h]
  signed __int8 already_placed; // [esp+4Ch] [ebp-1Ch]
  SdsSourceBindingCandidate *raised_binding; // [esp+50h] [ebp-18h]
  int variable_lifetime; // [esp+54h] [ebp-14h]
  SdsNominalRecordCandidate *register_parameter; // [esp+58h] [ebp-10h]
  SdsNominalRecordCandidate *frame_parameter; // [esp+58h] [ebp-10h]
  SdsSourceVariableAnalysisCandidate *local_variable; // [esp+58h] [ebp-10h]
  SdsSourceVariableAnalysisCandidate *unscoped_variable; // [esp+58h] [ebp-10h]
  SdsSourceVariableAnalysisCandidate *address_taken_variable; // [esp+58h] [ebp-10h]
  SdsSourceVariableAnalysisCandidate *spilled_variable; // [esp+58h] [ebp-10h]
  int saved_current_block; // [esp+5Ch] [ebp-Ch]
  SdsSourceVariableAnalysisCandidate *source_variable; // [esp+60h] [ebp-8h] BYREF
  int frame_offset; // [esp+64h] [ebp-4h]

  if ( opt_38 )
  {
    lib_printf(str_starting_opt_freq);
    dump_blocks(phase_graph);
  }
  ccm1q_cost_head = nullptr;
  allocation_list_head = 0;
  allocation_list_tail = 0;
  if ( opt_29 || opt_2b )
    make_lifetimes((SdsSourceFlowBlockCandidate *)phase_graph);
  for ( raised_binding = ccm1q_cost_head; raised_binding; raised_binding = cost_order_raise(raised_binding) )
    ;
  if ( opt_5b_function_dump )
    dump_binding_allocations();
  group_disjoint_bindings();
  if ( opt_5b_function_dump )
    dump_binding_allocations();
  saved_current_block = current_block;
  current_block = (int)phase_graph;
  already_placed = shift_registers != 0;
  if ( opt_29 )
    allocfreq((unsigned int)ccm1q_cost_head, already_placed);
  if ( !opt_29 || has_inline_asm )
  {
    source_variable = (SdsSourceVariableAnalysisCandidate *)ccm_function_descriptor(&function_type);
    while ( 1 )
    {
      register_parameter_slot = next_parameter_record((SdsNominalRecordCandidate **)&source_variable, (SdsNominalRecordCandidate **)&source_variable);
      register_parameter = *register_parameter_slot;
      if ( (*register_parameter_slot)->record_class_14 == 115 )
        break;
      if ( (register_parameter->flags_08 & 0x200) != 0
        && register_parameter->record_class_14 == 96
        && ccm_source_lookup(source_variable, 0, 1)
        && (has_inline_asm && (register_parameter->flags_08 & 0x800) != 0 || !opt_29 && (opt_24 || (register_parameter->flags_08 & 0x800) != 0)) )
      {
        if ( alloc_reg_scope((int)source_variable) )
        {
          already_placed = 1;
          register_parameter_owner = sym_to_objn(source_variable);
          if ( register_parameter_owner )
          {
            register_parameter_owner->binding_success_flags_14 |= 8u;
            parameter_register = source_variable->storage_value_04;
            for ( register_parameter_binding = (int)register_parameter_owner->first_binding_58; register_parameter_binding; register_parameter_binding = *(_DWORD *)(register_parameter_binding + 4) )
            {
              if ( !*(_DWORD *)(register_parameter_binding + 32) && (*(_BYTE *)(register_parameter_binding + 48) & 1) == 0 )
              {
                *(_BYTE *)(register_parameter_binding + 49) = register_parameter_owner->source_cost_kind_30;
                record_allocation(register_parameter_binding, 97, parameter_register);
              }
            }
          }
        }
      }
    }
  }
  source_variable = (SdsSourceVariableAnalysisCandidate *)ccm_function_descriptor(&function_type);
  while ( 1 )
  {
    frame_parameter_slot = next_parameter_record((SdsNominalRecordCandidate **)&source_variable, (SdsNominalRecordCandidate **)&source_variable);
    frame_parameter = *frame_parameter_slot;
    if ( (*frame_parameter_slot)->record_class_14 == 115 )
      break;
    if ( (frame_parameter->flags_08 & 0x200) != 0 && (!opt_29 || frame_parameter->record_class_14 == 102) )
    {
      parameter_owner = sym_to_objn(source_variable);
      if ( !parameter_owner )
        ccm_template_error(str_opt_freq_no_obj_ndx);
      if ( source_variable->storage_class_14 != 102 )
        parameter_owner->binding_success_flags_14 |= 0x20u;
      for ( frame_parameter_binding = (int)parameter_owner->first_binding_58; frame_parameter_binding; frame_parameter_binding = *(_DWORD *)(frame_parameter_binding + 4) )
      {
        if ( !*(_DWORD *)(frame_parameter_binding + 32) && (*(_BYTE *)(frame_parameter_binding + 48) & 1) == 0 )
        {
          avail_asn(*(void **)(frame_parameter_binding + 44), 1);
          parameter_frame_offset = parameter_owner->guarded_source_value_44;
          *(_BYTE *)(frame_parameter_binding + 49) = parameter_owner->source_cost_kind_30;
          record_allocation(frame_parameter_binding, 96, parameter_frame_offset);
          mark_frame_lives((int)source_variable, parameter_frame_offset);
        }
      }
    }
  }
  for ( source_variable = (SdsSourceVariableAnalysisCandidate *)current_function_symbol;
        source_variable;
        source_variable = (SdsSourceVariableAnalysisCandidate *)source_variable->location_records_or_unknown_00 )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    local_variable = source_variable;
    if ( source_variable->storage_class_14 == 114 )
    {
      while ( (*next_parameter_record(
                  (SdsNominalRecordCandidate **)&source_variable,
                  (SdsNominalRecordCandidate **)&source_variable))->record_class_14 != 115 )
        ;
    }
    else if ( (source_variable->flags_08 & 0x100) != 0 && source_variable->storage_class_14 != 97 )
    {
      if ( source_variable->storage_class_14 != 96 && source_variable->storage_class_14 != 102 )
        ccm_template_error(str_opt_freq_bad_locvar);
      if ( ((opt_29 == 0 ? 2 : 0x20000) & local_variable->flags_08) != 0
        || has_inline_asm
        || opt_0e && opt_0e <= (unsigned int)(owner_ordinal_count + 1) )
      {
        local_owner = sym_to_objn(source_variable);
        if ( opt_30_scope_lifetimes && local_owner )
        {
          if ( (source_variable->flags_08 & 0x400000) == 0
            || (source_variable->flags_08 & 0x400) != 0
            || local_owner->first_binding_58 )
          {
            if ( (local_owner->binding_success_flags_14 & 0x10) == 0 && ccm_source_lookup(source_variable, 0, 0) && local_owner->first_binding_58 )
            {
              binding = local_owner->first_binding_58;
              single_whole_binding = !binding->next_in_owner_list_candidate
                && !bv_cmp(binding->statement_index_bitmap_2c, local_owner->second_binding_5c->statement_index_bitmap_2c);
              while ( binding )
              {
                if ( !binding->redirect_binding_20 && (binding->binding_flags & 1) == 0 )
                {
                  if ( ccm_source_lookup(source_variable, 0, 0) && alloc_register_binding(source_variable, binding) )
                  {
                    already_placed = 1;
                  }
                  else
                  {
                    spilled_variable = source_variable;
                    __SET_PAIR__(
                      registers_taken,
                      allocation_size,
                      avail_asn(binding->statement_index_bitmap_2c, 1));
                    frame_offset = allocate_frame_slot(&spilled_variable->type_header, nullptr);
                    if ( spilled_variable->storage_class_14 != 102 )
                      source_variable->storage_value_04 = frame_offset;
                    binding->cost_kind_31 = local_owner->source_cost_kind_30;
                    record_allocation((int)binding, 96, frame_offset);
                    if ( single_whole_binding )
                      local_owner->binding_success_flags_14 |= 0x20u;
                    else
                      local_owner->binding_success_flags_14 |= 8u;
                    mark_frame_lives((int)source_variable, frame_offset);
                  }
                }
                binding = binding->next_in_owner_list_candidate;
              }
            }
            else
            {
              address_taken_variable = source_variable;
              if ( source_variable->storage_class_14 != 96 )
                ccm_template_error(str_bad_objn_address);
              if ( (local_owner->binding_success_flags_14 & 0x10) != 0
                || !ccm_source_lookup(source_variable, 0, 0)
                || !alloc_reg_scope((int)source_variable) )
              {
                variable_lifetime = *(_DWORD *)source_variable->unknown_2c;
                source = *(SdsBitmapChunkCandidate **)(variable_lifetime + 16);
                if ( *(_DWORD *)(variable_lifetime + 20) )
                {
                  if ( local_owner->second_binding_5c )
                  {
                    destination = bv_new(statement_count, 0);
                    bv_cpy(destination, local_owner->second_binding_5c->statement_index_bitmap_2c);
                    bv_or(destination, source);
                    source = destination;
                  }
                  __SET_PAIR__(registers_taken, allocation_size, avail_asn(source, 1));
                  frame_offset = allocate_frame_slot(&address_taken_variable->type_header, nullptr);
                  source_variable->storage_value_04 = frame_offset;
                  local_owner->binding_success_flags_14 |= 0x20u;
                  mark_frame_lives(0, frame_offset);
                  if ( local_owner->second_binding_5c )
                    free_bitmap(destination);
                }
                else
                {
                  source_variable->storage_class_14 = 102;
                  source_variable->storage_value_04 = 0;
                }
              }
            }
          }
          else
          {
            source_variable->storage_class_14 = 102;
            source_variable->storage_value_04 = 0;
          }
        }
        else if ( ccm_source_lookup(source_variable, 0, 0) && alloc_reg_scope((int)source_variable) )
        {
          already_placed = 1;
        }
        else
        {
          unscoped_variable = source_variable;
          if ( *(_DWORD *)(*(_DWORD *)source_variable->unknown_2c + 20) )
          {
            __SET_PAIR__(
              registers_taken,
              allocation_size,
              avail_asn((void *)*(_DWORD *)(*(_DWORD *)source_variable->unknown_2c + 16), 1));
            frame_offset = allocate_frame_slot(&unscoped_variable->type_header, nullptr);
            source_variable->storage_value_04 = frame_offset;
            mark_frame_lives(0, frame_offset);
          }
          else
          {
            source_variable->storage_class_14 = 102;
            source_variable->storage_value_04 = 0;
          }
        }
      }
      else
      {
        source_variable->storage_class_14 = 102;
        source_variable->storage_value_04 = 0;
      }
    }
  }
  if ( !opt_29 )
    allocfreq((unsigned int)ccm1q_cost_head, already_placed);
  if ( opt_5b_function_dump )
    dump_binding_allocations();
  repl_actions((int *)phase_graph);
  first_action_handle = get_act_handle(0);
  __SET_PAIR__(registers_taken, allocation_size, get_ian_asn(first_action_handle));
  if ( opt_38 )
  {
    lib_printf(str_ending_opt_freq);
    dump_blocks(phase_graph);
  }
  current_block = saved_current_block;
}
