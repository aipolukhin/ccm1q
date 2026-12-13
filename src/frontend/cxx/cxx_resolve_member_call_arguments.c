/* Collects call argument nodes, resolves overloads and default arguments, and builds the implicit object or virtual dispatch operand. */
/* The high bit of the nominal byte at +0x07 selects a special member-call signature. The argument
 * encoder and assignability check also inspect this bit. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern char __cdecl report_error_with_value(char *Format, int);
extern char str_number_of_arguments_to_function_e[];
extern int __cdecl ccm_find_internal_symbol(char);
extern char str_number_of_candidate_functions_ex[];
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern char **__cdecl allocate_saved_token_text(char **text_out, unsigned int bytes);
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size);
extern unsigned char selected_call_ranks[CXX_CONVERSION_RANK_BYTES];
extern int __cdecl cxx_rank_call_arguments(SdsSymbol *candidate_record, SdsExpression *const *argument_nodes, unsigned char *conversion_ranks, int supplied_arguments, const SdsSymbol *base_record);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern SdsSymbol *__cdecl cxx_choose_overload_candidate(int *candidate_count, int supplied_arguments, SdsNameListBlock *head, SdsExpression *const *argument_nodes, char *const *conversion_rank_rows, SdsSymbol *base_record);
extern char __cdecl cxx_report_qualified_call_error(SdsSymbol *, char *, SdsTypeHeader *);
extern char str_call_to_function_is_ambiguo[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_cxxcall_local[];
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern unsigned int __cdecl cxx_append_default_call_arguments(SdsExpression *, int formal_index, signed int, SdsTypeHeader *function_type);
extern char __cdecl cxx_replay_member_access(SdsSymbol *pending_member, SdsSymbol *resolved_member);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern char str_non_volatile_function_calle[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern char str_non_const_function_called_f[];
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_this_0[];
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern unsigned int __cdecl cxx_build_base_object_argument(SdsExpression *first, SdsSymbol *derived_class, SdsSymbol *base_record);
extern char str_no_object_for_member_function[];
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern char str_cxxcall_scope[];
extern SdsClassLookupState name_lookup_cache;
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *member_record, SdsClassLookupState *scope);
extern char str_vfcall_2[];
extern char str_pure_virtual_function_calle[];
extern SdsSymbol *cxx_function_record;
extern int __cdecl cxx_is_this_indirection(int);
extern int __cdecl cxx_vtable_pointer_offset(SdsSymbol *record);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern int __cdecl has_side_effects(int);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern unsigned int __cdecl cxx_copy_stable_object_expression(SdsExpression *);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern ccm1q_expression_view *__cdecl make_addition_expression(ccm1q_expression_view *first, ccm1q_expression_view *second);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int, unsigned int);
extern SdsNameListBlock *cxx_referenced_static_functions;
extern unsigned int __cdecl symbol_list_contains(SdsSymbol *, SdsNameListBlock **);
extern int cxx_unknown_formal_derivation(void);
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern int __cdecl set_derivation_at(int, int, int, int);
extern int __cdecl derivation_entry_count(SdsTypeHeader *type_header);
extern char str_no_match_for_function[];
SdsExpression *__cdecl cxx_resolve_member_call_arguments(SdsSymbol **selected_symbol, SdsTypeHeader *callee_type, SdsExpression *argument_tree, SdsExpression *object_expression, SdsSymbol *implicit_base_record, unsigned int call_flags, unsigned int *result_flags);

SdsExpression *__cdecl cxx_resolve_member_call_arguments(
        SdsSymbol **selected_symbol,
        SdsTypeHeader *callee_type,
        SdsExpression *argument_tree,
        SdsExpression *object_expression,
        SdsSymbol *implicit_base_record,
        unsigned int call_flags,
        unsigned int *result_flags)
{
  SdsExpression *receiver_address;
  SdsExpression *offset_argument_pair;
  SdsExpression *vtable_pointer;
  SdsExpression *vtable_slot_address;
  SdsExpression *saved_receiver_copy;
  SdsExpression *receiver_value;
  unsigned int vtable_pointer_offset;
  SdsExpression *vtable_slot_offset;
  SdsTypeHeader method_type;
  int supplied_arguments;
  int unknown_formal_entry;
  signed int formal_count;
  SdsNameListBlock *head;
  char *candidate_rank_buffers[CXX_OVERLOAD_CANDIDATE_LIMIT];
  SdsExpression *i;
  SdsClassLookupState lookup_state;
  SdsExpression *argument_nodes[CXX_CALL_ARGUMENT_LIMIT + 1];
  SdsTypeHeader type_header;
  unsigned int flags;
  unsigned int byte_offset;
  SdsTypeHeader destination;
  SdsExpression *callee_node = (SdsExpression *)callee_type;
  SdsSymbol *pending_member;
  int candidate_count;
  SdsSymbol *first_candidate;
  SdsSymbol *symbol;
  unsigned char conversion_ranks[CXX_CONVERSION_RANK_BYTES];
  int is_static_method;
  SdsSymbol *record;
  void *rank_buffer;
  SdsExpression *virtual_dispatch_target;

  first_candidate = *selected_symbol;
  pending_member = *selected_symbol;
  lib_strcpy(&identifier_text, first_candidate->name);
  if ( first_candidate->record_class == SDS_SYMBOL_MEMBER && (first_candidate->member_function_flags & 8) != 0 && !argument_tree )
    argument_tree = make_int_constant(2u);
  supplied_arguments = 0;
  /* Comma nodes hold the last argument on the right. Save the receiver
     after the arguments, including in the extra slot for a full call. */
  for ( i = argument_tree; i; i = (SdsExpression *)i->value_or_left )
  {
    if ( i->opcode != EXPR_COMMA_KEEP_OPERANDS )
      break;
    if ( supplied_arguments < CXX_CALL_ARGUMENT_LIMIT )
      argument_nodes[supplied_arguments++] = (SdsExpression *)i->high_word_or_right;
  }
  if ( supplied_arguments == CXX_CALL_ARGUMENT_LIMIT )
  {
    report_error_with_value(str_number_of_arguments_to_function_e, CXX_CALL_ARGUMENT_LIMIT);
    candidate_count = -1;
    goto finish_call_resolution;
  }
  if ( i )
    argument_nodes[supplied_arguments++] = i;
  argument_nodes[supplied_arguments] = object_expression;
  candidate_count = 0;
  head = 0;
  record = *selected_symbol;
  if ( first_candidate->record_class == 100 )
    flags = 4;
  else
    flags = 16;
  if ( first_candidate->record_class != 1 || (first_candidate->flags & 0x20) == 0 )
    goto search_overload_group;
  record = (SdsSymbol *)ccm_find_internal_symbol(4);
  if ( record && record->record_class == 100 )
  {
    flags = 4;
search_overload_group:
    symbol = record;
    while ( 1 )
    {
      do
      {
        if ( (flags != 4 || record->record_class == 100) && cxx_rank_call_arguments(record, argument_nodes, conversion_ranks, supplied_arguments, implicit_base_record) )
        {
          if ( candidate_count == CXX_OVERLOAD_CANDIDATE_LIMIT )
          {
            report_error_with_value(str_number_of_candidate_functions_ex, CXX_OVERLOAD_CANDIDATE_LIMIT);
            candidate_count = -1;
            goto finish_call_resolution;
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
      if ( symbol->record_class != SDS_SYMBOL_MEMBER )
        break;
      if ( (symbol->payload & 0x300000) != 0x200000 )
        break;
      record = (SdsSymbol *)ccm_find_internal_symbol(0);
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
        cxx_report_qualified_call_error(symbol, str_call_to_function_is_ambiguo, 0);
        candidate_count = -1;
      }
    }
    copy_words8(&type_header, &symbol->type_header.kind_qualifiers);
    if ( flags == 4 )
    {
      copy_words8(&destination, &symbol->type_header.kind_qualifiers);
      symbol = find_symbol_of_type(0x10u, &destination);
      if ( !symbol )
        ccm_template_error(str_cxxcall_local);
    }
    if ( *selected_symbol != symbol )
    {
      copy_words8(callee_type, &type_header);
      i = (SdsExpression *)callee_node->value_or_left;
      i->value_or_left = (unsigned int)symbol;
      make_pointer_type(&type_header, &i->type_header);
      *selected_symbol = symbol;
    }
    goto count_formal_parameters;
  }
  candidate_count = header_is_function(&(*selected_symbol)->type_header)
     && (record = (SdsSymbol *)ccm_function_descriptor(&(*selected_symbol)->type_header)) != 0
     && (record->parameter_flags & SDS_NOMINAL_UNCHECKED_PARAMETERS) != 0;
  copy_words8(&type_header, &(*selected_symbol)->type_header.kind_qualifiers);
count_formal_parameters:
  formal_count = cxx_count_function_parameters((int *)&flags, &type_header, 8u);
  if ( formal_count < 0 )
    formal_count = -(formal_count + 1);
  if ( object_expression && (*selected_symbol)->record_class != SDS_SYMBOL_MEMBER )
    --formal_count;
  if ( candidate_count && formal_count > supplied_arguments )
    argument_tree = (SdsExpression *)cxx_append_default_call_arguments(argument_tree, supplied_arguments, formal_count, &type_header);
  first_candidate = *selected_symbol;
  if ( first_candidate->record_class == SDS_SYMBOL_MEMBER )
  {
    virtual_dispatch_target = 0;
    is_static_method = (first_candidate->flags & 0x2000000) != 0;
    cxx_replay_member_access(pending_member, *selected_symbol);
    record = 0;
    if ( object_expression )
    {
      ccm_header_base_step(&object_expression->type_header, &destination);
      if ( ((*selected_symbol)->member_function_flags & 0xC) == 0 && (ccm_qualifier_test(&destination, 0x40u, 1u) || ccm_qualifier_test(&destination, 0x80u, 2u)) )
      {
        record = cxx_find_formal_parameter(0, &(*selected_symbol)->type_header, 0);
        if ( record )
        {
          if ( !lib_strcmp(record->name, ccm1q_ref_text_this_0) )
          {
            ccm_header_base_step(&record->type_header, &type_header);
            if ( !ccm_qualifier_test(&destination, 0x40u, 1u) || ccm_qualifier_test(&type_header, 0x40u, 1u) )
            {
              if ( ccm_qualifier_test(&destination, 0x80u, 2u) && !ccm_qualifier_test(&type_header, 0x80u, 2u) )
                cxx_report_qualified_call_error(*selected_symbol, str_non_volatile_function_calle, (SdsTypeHeader *)object_expression);
            }
            else
            {
              cxx_report_qualified_call_error(*selected_symbol, str_non_const_function_called_f, (SdsTypeHeader *)object_expression);
            }
          }
        }
      }
      record = (SdsSymbol *)struct_descriptor(&destination);
      if ( implicit_base_record )
      {
        object_expression = (SdsExpression *)cxx_build_base_object_argument(object_expression, record, implicit_base_record);
        record = (SdsSymbol *)ccm_function_descriptor(&implicit_base_record->type_header);
      }
    }
    else if ( is_static_method )
    {
      if ( implicit_base_record )
        record = (SdsSymbol *)ccm_function_descriptor(&implicit_base_record->type_header);
    }
    else
    {
      cxx_report_qualified_call_error(*selected_symbol, str_no_object_for_member_function, 0);
      is_static_method = 1;
      candidate_count = -1;
    }
    if ( is_static_method || (call_flags & 1) != 0 || (byte_offset = (*selected_symbol)->payload, (byte_offset & 0x10000) == 0) )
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
      i = (SdsExpression *)callee_node->value_or_left;
      i->value_or_left = (unsigned int)*selected_symbol;
    }
    else
    {
      unsigned int vtable_entry_offset = (unsigned short)byte_offset;
      if ( !record )
        ccm_template_error(str_vfcall_2);
      if ( (byte_offset & 0x400000) != 0
        && cxx_function_record
        && (cxx_function_record->member_function_flags & 4) != 0
        && cxx_is_this_indirection((int)object_expression) )
      {
        cxx_report_qualified_call_error(*selected_symbol, str_pure_virtual_function_calle, (SdsTypeHeader *)object_expression);
      }
      byte_offset = cxx_vtable_pointer_offset(record);
      i = (SdsExpression *)callee_node->value_or_left;
      copy_words8(&method_type, i);
      make_pointer_type(&method_type, &type_header);
      destination.kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
      destination.derivation_count = 0;
      if ( has_side_effects((int)object_expression) )
      {
        i = make_temporary(&object_expression->type_header);
        virtual_dispatch_target = make_assignment(EXPR_ASSIGN, i, object_expression);
        object_expression = i;
      }
      vtable_slot_offset = make_typed_constant(vtable_entry_offset, &destination);
      vtable_pointer_offset = byte_offset;
      receiver_address = (SdsExpression *)cxx_copy_stable_object_expression(object_expression);
      offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(receiver_address, vtable_pointer_offset, &type_header);
      vtable_pointer = make_indirection(offset_argument_pair);
      vtable_slot_address = (SdsExpression *)make_addition_expression((ccm1q_expression_view *)vtable_pointer, (ccm1q_expression_view *)vtable_slot_offset);
      i = make_indirection(vtable_slot_address);
      callee_node->value_or_left = (unsigned int)i;
      if ( result_flags )
        *result_flags |= 1u;
    }
    if ( !is_static_method )
    {
      if ( virtual_dispatch_target )
      {
        saved_receiver_copy = copy_expression_tree(object_expression);
        object_expression = make_comma_expression(EXPR_COMMA, virtual_dispatch_target, saved_receiver_copy);
      }
      argument_tree = cxx_prepend_call_argument((unsigned int)object_expression, (unsigned int)argument_tree);
    }
  }
  else
  {
    if ( (first_candidate->flags & 1) != 0 && first_candidate->record_class == 1 && !symbol_list_contains(*selected_symbol, &cxx_referenced_static_functions) )
      append_symbol_to_block_list(*selected_symbol, &cxx_referenced_static_functions);
    if ( object_expression )
    {
      receiver_value = make_indirection(object_expression);
      argument_tree = cxx_prepend_call_argument((unsigned int)receiver_value, (unsigned int)argument_tree);
    }
  }
finish_call_resolution:
  if ( candidate_count <= 0 )
  {
    if ( derivation_entry_count(callee_type) == 1 )
    {
      callee_type->derivation_index = 0;
      callee_type->derivation_table = (SdsDerivationEntry *)cxx_unknown_formal_derivation();
    }
    else
    {
      copy_type_derivations(callee_type, (int)&destination, 0);
      unknown_formal_entry = cxx_unknown_formal_derivation();
      set_derivation_at((int)&destination, 0, 2, *(unsigned int *)(unknown_formal_entry + 4));
      copy_words8(callee_type, &destination);
    }
    (*selected_symbol)->flags |= 0x10000u;
    if ( !candidate_count )
    {
      cxx_report_qualified_call_error(*selected_symbol, str_no_match_for_function, (SdsTypeHeader *)object_expression);
      return 0;
    }
  }
  return argument_tree;
}
