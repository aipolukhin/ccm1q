/* 00415784 cxx_resolve_member_call_arguments (READ: IDA. Collects call argument nodes, resolves overloads and default arguments, and builds the implicit object or virtual dispatch operand.) */
/* IDA 00415784. The high bit of the nominal byte at +0x07 selects a special member-call signature. The argument
 * encoder and assignability check also inspect this bit. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern char __cdecl report_error_with_value(char *Format, int) __asm__("FUN_00490090");
extern char str_number_of_arguments_to_function_e[] __asm__("s_number_of_arguments_to_function_e_004a259c");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern char str_number_of_candidate_functions_ex[] __asm__("s_number_of_candidate_functions_ex_004a25c8");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern char **__cdecl allocate_saved_token_text(char **text_out, unsigned int bytes) __asm__("FUN_00429c29");
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size) __asm__("FID_conflict:_memcpy__at_004975a0");
extern unsigned char selected_call_ranks[CXX_CONVERSION_RANK_BYTES] __asm__("DAT_004be710");
extern int __cdecl cxx_rank_call_arguments(SdsNominalRecordCandidate *candidate_record, SdsNodeCandidate *const *argument_nodes, unsigned char *conversion_ranks, int supplied_arguments, const SdsNominalRecordCandidate *base_record) __asm__("FUN_0041720a");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern SdsNominalRecordCandidate *__cdecl cxx_choose_overload_candidate(int *candidate_count, int supplied_arguments, SdsNameListBlock *head, SdsNodeCandidate *const *argument_nodes, char *const *conversion_rank_rows, SdsNominalRecordCandidate *base_record) __asm__("FUN_00416803");
extern char __cdecl cxx_report_qualified_call_error(SdsNominalRecordCandidate *, char *, SdsTypeHeaderCandidate *) __asm__("FUN_0041666c");
extern char str_call_to_function_is_ambiguo[] __asm__("s_call_to_function_'%s'_is_ambiguo_004a24c8");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_cxxcall_local[] __asm__("s_cxxcall_-_local_004a25f4");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern _DWORD __cdecl cxx_append_default_call_arguments(SdsNodeCandidate *, int formal_index, signed int, SdsTypeHeaderCandidate *function_type) __asm__("FUN_00417505");
extern char __cdecl cxx_replay_member_access(SdsNominalRecordCandidate *pending_member, SdsNominalRecordCandidate *resolved_member) __asm__("FUN_0040195d");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern char str_non_volatile_function_calle[] __asm__("s_non-volatile_function_'%s'_calle_004a2520");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern char str_non_const_function_called_f[] __asm__("s_non-const_function_'%s'_called_f_004a24f0");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a2604[] __asm__("DAT_004a2604");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern _DWORD __cdecl cxx_build_base_object_argument(SdsNodeCandidate *first, SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record) __asm__("FUN_0045b677");
extern char str_no_object_for_member_function[] __asm__("s_no_object_for_member_function_'%_004a260c");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern char str_cxxcall_scope[] __asm__("s_cxxcall_-_scope_004a2638");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *member_record, SdsClassLookupState *scope) __asm__("FUN_00414cfe");
extern char str_vfcall_004a2630[] __asm__("s_vfcall_004a2630");
extern char str_pure_virtual_function_calle[] __asm__("s_pure_virtual_function_'%s'_calle_004a2558");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern BOOL __cdecl cxx_is_this_indirection(int a1) __asm__("FUN_00414af0");
extern int __cdecl cxx_vtable_pointer_offset(SdsNominalRecordCandidate *record) __asm__("FUN_0048c7cb");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern _DWORD __cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *) __asm__("FUN_0042c2b1");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_72(ccm1q_node_candidate *first, ccm1q_node_candidate *second) __asm__("FUN_0040d422");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int a1, unsigned int a2) __asm__("FUN_00414a34");
extern SdsNameListBlock *cxx_referenced_static_functions __asm__("DAT_004bc470");
extern _DWORD __cdecl symbol_list_contains(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00432207");
extern int cxx_unknown_formal_derivation(void) __asm__("FUN_00416765");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");
extern char str_no_match_for_function[] __asm__("s_no_match_for_function_'%s'_004a2648");
SdsNodeCandidate *__cdecl cxx_resolve_member_call_arguments(SdsNominalRecordCandidate **selected_symbol, SdsTypeHeaderCandidate *callee_type, SdsNodeCandidate *argument_tree, SdsNodeCandidate *object_expression, SdsNominalRecordCandidate *implicit_base_record, unsigned int call_flags, _DWORD *result_flags) __asm__("FUN_00415784");

SdsNodeCandidate *__cdecl cxx_resolve_member_call_arguments(
        SdsNominalRecordCandidate **selected_symbol,
        SdsTypeHeaderCandidate *callee_type,
        SdsNodeCandidate *argument_tree,
        SdsNodeCandidate *object_expression,
        SdsNominalRecordCandidate *implicit_base_record,
        unsigned int call_flags,
        _DWORD *result_flags)
{
  SdsNodeCandidate *receiver_address;
  SdsNodeCandidate *offset_argument_pair;
  SdsNodeCandidate *vtable_pointer;
  SdsNodeCandidate *vtable_slot_address;
  SdsNodeCandidate *saved_receiver_copy;
  SdsNodeCandidate *receiver_value;
  unsigned int vtable_pointer_offset;
  SdsNodeCandidate *vtable_slot_offset;
  SdsTypeHeaderCandidate method_type;
  int supplied_arguments;
  int unknown_formal_entry;
  signed int formal_count;
  SdsNameListBlock *head;
  char *candidate_rank_buffers[CXX_OVERLOAD_CANDIDATE_LIMIT];
  SdsNodeCandidate *i;
  SdsClassLookupState lookup_state;
  SdsNodeCandidate *argument_nodes[CXX_CALL_ARGUMENT_LIMIT + 1];
  SdsTypeHeaderCandidate type_header;
  unsigned int flags;
  unsigned int byte_offset;
  SdsTypeHeaderCandidate destination;
  SdsNodeCandidate *callee_node = (SdsNodeCandidate *)callee_type;
  SdsNominalRecordCandidate *pending_member;
  int candidate_count;
  SdsNominalRecordCandidate *first_candidate;
  SdsNominalRecordCandidate *symbol;
  unsigned char conversion_ranks[CXX_CONVERSION_RANK_BYTES];
  BOOL is_static_method;
  SdsNominalRecordCandidate *record;
  void *rank_buffer;
  SdsNodeCandidate *virtual_dispatch_target;

  first_candidate = *selected_symbol;
  pending_member = *selected_symbol;
  lib_strcpy(&identifier_text, first_candidate->name_prefix_30);
  if ( first_candidate->record_class_14 == 98 && (first_candidate->flags_06 & 8) != 0 && !argument_tree )
    argument_tree = make_int_constant(2u);
  supplied_arguments = 0;
  /* Comma nodes hold the last argument on the right. Save the receiver
     after the arguments, including in the extra slot for a full call. */
  for ( i = argument_tree; i; i = (SdsNodeCandidate *)i->value_or_left_1c )
  {
    if ( i->opcode != 50 )
      break;
    if ( supplied_arguments < CXX_CALL_ARGUMENT_LIMIT )
      argument_nodes[supplied_arguments++] = (SdsNodeCandidate *)i->value_hi_or_right_20;
  }
  if ( supplied_arguments == CXX_CALL_ARGUMENT_LIMIT )
  {
    report_error_with_value(str_number_of_arguments_to_function_e, CXX_CALL_ARGUMENT_LIMIT);
    candidate_count = -1;
    goto LABEL_119;
  }
  if ( i )
    argument_nodes[supplied_arguments++] = i;
  argument_nodes[supplied_arguments] = object_expression;
  candidate_count = 0;
  head = nullptr;
  record = *selected_symbol;
  if ( first_candidate->record_class_14 == 100 )
    flags = 4;
  else
    flags = 16;
  if ( first_candidate->record_class_14 != 1 || (first_candidate->flags_08 & 0x20) == 0 )
    goto LABEL_29;
  record = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(4);
  if ( record && record->record_class_14 == 100 )
  {
    flags = 4;
LABEL_29:
    symbol = record;
    while ( 1 )
    {
      do
      {
        if ( (flags != 4 || record->record_class_14 == 100) && cxx_rank_call_arguments(record, argument_nodes, conversion_ranks, supplied_arguments, implicit_base_record) )
        {
          if ( candidate_count == CXX_OVERLOAD_CANDIDATE_LIMIT )
          {
            report_error_with_value(str_number_of_candidate_functions_ex, CXX_OVERLOAD_CANDIDATE_LIMIT);
            candidate_count = -1;
            goto LABEL_119;
          }
          if ( candidate_count )
          {
            if ( candidate_count == 1 )
            {
              append_symbol_to_block_list(symbol, &head);
              allocate_saved_token_text(candidate_rank_buffers, supplied_arguments + 1);
              lib_memcpy(candidate_rank_buffers[0], selected_call_ranks, supplied_arguments + 1);
            }
            append_symbol_to_block_list(record, &head);
            allocate_saved_token_text(&candidate_rank_buffers[candidate_count], supplied_arguments + 1);
            rank_buffer = candidate_rank_buffers[candidate_count];
            lib_memcpy(rank_buffer, conversion_ranks, supplied_arguments + 1);
          }
          else
          {
            symbol = record;
            lib_memcpy(selected_call_ranks, conversion_ranks, supplied_arguments + 1);
          }
          ++candidate_count;
        }
        record = cxx_next_same_name_in_scope(record, flags);
      }
      while ( record );
      if ( (call_flags & 2) == 0 )
        break;
      if ( symbol->record_class_14 != 98 )
        break;
      if ( (*(_DWORD *)&symbol->flags_04 & 0x300000) != 0x200000 )
        break;
      record = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
      if ( !record )
        break;
      call_flags &= ~2u;
    }
    if ( candidate_count > 1 )
    {
      if ( supplied_arguments || object_expression )
      {
        symbol = cxx_choose_overload_candidate(&candidate_count, supplied_arguments, head, argument_nodes, candidate_rank_buffers, implicit_base_record);
      }
      else
      {
        cxx_report_qualified_call_error(symbol, str_call_to_function_is_ambiguo, nullptr);
        candidate_count = -1;
      }
    }
    copy_words8(&type_header, &symbol->type_header_18.kind_qualifiers);
    if ( flags == 4 )
    {
      copy_words8(&destination, &symbol->type_header_18.kind_qualifiers);
      symbol = find_symbol_of_type(0x10u, &destination);
      if ( !symbol )
        ccm_template_error(str_cxxcall_local);
    }
    if ( *selected_symbol != symbol )
    {
      copy_words8(callee_type, &type_header);
      i = (SdsNodeCandidate *)callee_node->value_or_left_1c;
      i->value_or_left_1c = (unsigned int)symbol;
      make_pointer_type(&type_header, &i->type_header);
      *selected_symbol = symbol;
    }
    goto LABEL_57;
  }
  candidate_count = header_is_function(&(*selected_symbol)->type_header_18)
     && (record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&(*selected_symbol)->type_header_18)) != nullptr
     && (record->unknown_07 & 0x80u) != 0;
  copy_words8(&type_header, &(*selected_symbol)->type_header_18.kind_qualifiers);
LABEL_57:
  formal_count = cxx_count_function_parameters((int *)&flags, &type_header, 8u);
  if ( formal_count < 0 )
    formal_count = -(formal_count + 1);
  if ( object_expression && (*selected_symbol)->record_class_14 != 98 )
    --formal_count;
  if ( candidate_count && formal_count > supplied_arguments )
    argument_tree = (SdsNodeCandidate *)cxx_append_default_call_arguments(argument_tree, supplied_arguments, formal_count, &type_header);
  first_candidate = *selected_symbol;
  if ( first_candidate->record_class_14 == 98 )
  {
    virtual_dispatch_target = nullptr;
    is_static_method = (first_candidate->flags_08 & 0x2000000) != 0;
    cxx_replay_member_access(pending_member, *selected_symbol);
    record = nullptr;
    if ( object_expression )
    {
      ccm_header_base_step(&object_expression->type_header, &destination);
      if ( ((*selected_symbol)->flags_06 & 0xC) == 0 && (ccm_qualifier_test(&destination, 0x40u, 1u) || ccm_qualifier_test(&destination, 0x80u, 2u)) )
      {
        record = cxx_find_formal_parameter(0, &(*selected_symbol)->type_header_18, 0);
        if ( record )
        {
          if ( !lib_strcmp(record->name_prefix_30, ccm1q_ref_004a2604) )
          {
            ccm_header_base_step(&record->type_header_18, &type_header);
            if ( !ccm_qualifier_test(&destination, 0x40u, 1u) || ccm_qualifier_test(&type_header, 0x40u, 1u) )
            {
              if ( ccm_qualifier_test(&destination, 0x80u, 2u) && !ccm_qualifier_test(&type_header, 0x80u, 2u) )
                cxx_report_qualified_call_error(*selected_symbol, str_non_volatile_function_calle, (SdsTypeHeaderCandidate *)object_expression);
            }
            else
            {
              cxx_report_qualified_call_error(*selected_symbol, str_non_const_function_called_f, (SdsTypeHeaderCandidate *)object_expression);
            }
          }
        }
      }
      record = (SdsNominalRecordCandidate *)struct_descriptor(&destination);
      if ( implicit_base_record )
      {
        object_expression = (SdsNodeCandidate *)cxx_build_base_object_argument(object_expression, record, implicit_base_record);
        record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&implicit_base_record->type_header_18);
      }
    }
    else if ( is_static_method )
    {
      if ( implicit_base_record )
        record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&implicit_base_record->type_header_18);
    }
    else
    {
      cxx_report_qualified_call_error(*selected_symbol, str_no_object_for_member_function, nullptr);
      is_static_method = 1;
      candidate_count = -1;
    }
    if ( is_static_method || (call_flags & 1) != 0 || (byte_offset = *(_DWORD *)&(*selected_symbol)->flags_04, (byte_offset & 0x10000) == 0) )
    {
      if ( object_expression || implicit_base_record )
      {
        lookup_state.depth = 0;
        cxx_push_class_scope(&lookup_state, record);
      }
      else
      {
        if ( !name_lookup_cache.depth )
          ccm_template_error(str_cxxcall_scope);
        cxx_copy_lookup_state(&lookup_state, &name_lookup_cache);
      }
      *selected_symbol = cxx_find_or_declare_qualified_method(*selected_symbol, &lookup_state);
      i = (SdsNodeCandidate *)callee_node->value_or_left_1c;
      i->value_or_left_1c = (unsigned int)*selected_symbol;
    }
    else
    {
      unsigned int vtable_entry_offset = (unsigned __int16)byte_offset;
      if ( !record )
        ccm_template_error(str_vfcall_004a2630);
      if ( (byte_offset & 0x400000) != 0
        && cxx_function_record
        && (cxx_function_record->flags_06 & 4) != 0
        && cxx_is_this_indirection((int)object_expression) )
      {
        cxx_report_qualified_call_error(*selected_symbol, str_pure_virtual_function_calle, (SdsTypeHeaderCandidate *)object_expression);
      }
      byte_offset = cxx_vtable_pointer_offset(record);
      i = (SdsNodeCandidate *)callee_node->value_or_left_1c;
      copy_words8(&method_type, i);
      make_pointer_type(&method_type, &type_header);
      destination.kind_qualifiers = 5;
      destination.derivation_count = 0;
      if ( has_side_effects((int)object_expression) )
      {
        i = make_temporary(&object_expression->type_header);
        virtual_dispatch_target = make_assignment(51, i, object_expression);
        object_expression = i;
      }
      vtable_slot_offset = make_typed_constant(vtable_entry_offset, &destination);
      vtable_pointer_offset = byte_offset;
      receiver_address = (SdsNodeCandidate *)cxx_copy_stable_object_expression(object_expression);
      offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(receiver_address, vtable_pointer_offset, &type_header);
      vtable_pointer = make_indirection(offset_argument_pair);
      vtable_slot_address = (SdsNodeCandidate *)ccm1q_construct_72((ccm1q_node_candidate *)vtable_pointer, (ccm1q_node_candidate *)vtable_slot_offset);
      i = make_indirection(vtable_slot_address);
      callee_node->value_or_left_1c = (unsigned int)i;
      if ( result_flags )
        *result_flags |= 1u;
    }
    if ( !is_static_method )
    {
      if ( virtual_dispatch_target )
      {
        saved_receiver_copy = copy_expression_tree(object_expression);
        object_expression = ccm1q_construct_49_50(49, virtual_dispatch_target, saved_receiver_copy);
      }
      argument_tree = cxx_prepend_call_argument((unsigned int)object_expression, (unsigned int)argument_tree);
    }
  }
  else
  {
    if ( (first_candidate->flags_08 & 1) != 0 && first_candidate->record_class_14 == 1 && !symbol_list_contains(*selected_symbol, &cxx_referenced_static_functions) )
      append_symbol_to_block_list(*selected_symbol, &cxx_referenced_static_functions);
    if ( object_expression )
    {
      receiver_value = make_indirection(object_expression);
      argument_tree = cxx_prepend_call_argument((unsigned int)receiver_value, (unsigned int)argument_tree);
    }
  }
LABEL_119:
  if ( candidate_count <= 0 )
  {
    if ( derivation_entry_count(callee_type) == 1 )
    {
      callee_type->derivation_index = 0;
      callee_type->derivation_table = (SdsDerivationEntryCandidate *)cxx_unknown_formal_derivation();
    }
    else
    {
      copy_type_derivations(callee_type, (int)&destination, 0);
      unknown_formal_entry = cxx_unknown_formal_derivation();
      set_derivation_at((int)&destination, 0, 2, *(_DWORD *)(unknown_formal_entry + 4));
      copy_words8(callee_type, &destination);
    }
    (*selected_symbol)->flags_08 |= 0x10000u;
    if ( !candidate_count )
    {
      cxx_report_qualified_call_error(*selected_symbol, str_no_match_for_function, (SdsTypeHeaderCandidate *)object_expression);
      return nullptr;
    }
  }
  return argument_tree;
}
