/* Ranks viable call candidates using their argument conversion ranks and parameter types. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern unsigned int __cdecl cxx_compare_base_conversion_types(SdsTypeHeader *type_header, SdsTypeHeader *source, SdsTypeHeader *, int);
extern int __cdecl class_object_or_reference(SdsTypeHeader *type_header, int);
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size);
extern unsigned char selected_call_ranks[CXX_CONVERSION_RANK_BYTES];
extern int __cdecl vfree(char *, unsigned int);
extern char *saved_token_pool;
extern char __cdecl cxx_report_qualified_call_error(SdsSymbol *, char *, SdsTypeHeader *);
extern char str_call_to_function_is_ambiguo[];
SdsSymbol *__cdecl cxx_choose_overload_candidate(int *candidate_count, int supplied_arguments, SdsNameListBlock *head, SdsExpression *const *argument_nodes, char *const *conversion_rank_rows, SdsSymbol *base_record);

SdsSymbol *__cdecl cxx_choose_overload_candidate(int *candidate_count, int supplied_arguments, SdsNameListBlock *head, SdsExpression *const *argument_nodes, char *const *conversion_rank_rows, SdsSymbol *base_record)
{
  SdsNameListBlock *block;
  int index;
  int indexa;
  SdsNameListBlock *scan_block;
  SdsNameListBlock *receiver_candidate_block;
  int current_rank;
  int selected_rank;
  int base_preference;
  int formal_qualifiers;
  int formal_receiver_qualifiers;
  SdsTypeHeader formal_type;
  int formal_index;
  int actual_qualifiers;
  int j;
  unsigned int candidate_bit;
  int i;
  unsigned int candidate_mask;
  int has_exact_qualifiers;
  SdsExpression *object_expression;
  SdsTypeHeader type_header;
  SdsTypeHeader destination;
  SdsTypeHeader best_conversion_type;
  SdsSymbol *compiler_list_entry;
  unsigned int active_candidates[CXX_CALL_ARGUMENT_LIMIT + 1];
  /* The final candidate slot also stores the rank. The receiver qualifier
     pass can clear this slot when the call has the maximum argument count. */
  unsigned int *const rank_slot = &active_candidates[CXX_CALL_ARGUMENT_LIMIT];
  SdsSymbol *candidate;
  SdsSymbol *formal_parameter;
  unsigned int flags;
  const char *candidate_ranks;

  block = reverse_symbol_list_blocks(head);
  compiler_list_entry = block->records[0];
  object_expression = argument_nodes[supplied_arguments];
  if ( object_expression )
  {
    if ( base_record )
      make_pointer_type(&base_record->type_header, &destination);
    else
      copy_words8(&destination, &object_expression->type_header);
  }
  for ( index = 0; supplied_arguments >= index && argument_nodes[index]; ++index )
  {
    *rank_slot = 8;
    has_exact_qualifiers = 0;
    candidate_mask = 0;
    candidate_bit = 1;
    copy_words8(&type_header, &argument_nodes[index]->type_header);
    if ( type_header.derivation_count )
      actual_qualifiers = ccm_derivation_kind(&type_header) & 3;
    else
      actual_qualifiers = type_header.kind_qualifiers & 0xC0;
    scan_block = block;
    j = 0;
    for ( i = 0; *candidate_count > i; ++i )
    {
      if ( scan_block->count == j )
      {
        scan_block = scan_block->next;
        j = 0;
      }
      candidate = scan_block->records[j++];
      candidate_ranks = conversion_rank_rows[i];
      current_rank = (signed char)candidate_ranks[index];
      if ( (int)*rank_slot >= current_rank )
      {
        base_preference = 0;
        if ( supplied_arguments == index )
        {
          flags = 0;
          formal_index = 0;
        }
        else
        {
          formal_index = supplied_arguments - 1 - index;
          flags = 8;
          if ( candidate->record_class != SDS_SYMBOL_MEMBER && object_expression )
            ++formal_index;
        }
        if ( !flags && candidate->record_class == SDS_SYMBOL_MEMBER && (candidate->flags & 0x2000000) != 0 )
        {
          copy_words8(&formal_type, &destination);
        }
        else
        {
          formal_parameter = cxx_find_formal_parameter(formal_index, &candidate->type_header, flags);
          if ( formal_parameter )
            copy_words8(&formal_type, &formal_parameter->type_header.kind_qualifiers);
        }
        if ( (int)*rank_slot == current_rank && *rank_slot == 4 && class_object_or_reference(&type_header, 0) )
          base_preference = cxx_compare_base_conversion_types(&formal_type, &type_header, &best_conversion_type, 1);
        if ( (int)*rank_slot > current_rank || (int)*rank_slot == current_rank && base_preference > 0 )
        {
          candidate_mask = candidate_bit;
          *rank_slot = current_rank;
          has_exact_qualifiers = 0;
          if ( !base_preference && *rank_slot == 4 && class_object_or_reference(&type_header, 0) )
            copy_words8(&best_conversion_type, &formal_type);
          base_preference = 0;
        }
        if ( (int)*rank_slot == current_rank && !base_preference )
        {
          if ( current_rank >= 5 )
          {
            candidate_mask |= candidate_bit;
          }
          else
          {
            if ( flags && formal_parameter )
            {
              if ( type_header.derivation_count )
                formal_qualifiers = ccm_derivation_kind(&formal_type) & 3;
              else
                formal_qualifiers = formal_type.kind_qualifiers & 0xC0;
            }
            else
            {
              formal_qualifiers = actual_qualifiers;
            }
            if ( !has_exact_qualifiers && formal_qualifiers && actual_qualifiers == formal_qualifiers )
            {
              has_exact_qualifiers = 1;
              candidate_mask = candidate_bit;
              if ( *rank_slot == 4 )
              {
                if ( class_object_or_reference(&type_header, 0) )
                  copy_words8(&best_conversion_type, &formal_type);
              }
            }
            else if ( has_exact_qualifiers && formal_qualifiers && actual_qualifiers == formal_qualifiers )
            {
              candidate_mask |= candidate_bit;
            }
            else if ( !has_exact_qualifiers && (!formal_qualifiers || actual_qualifiers != formal_qualifiers) )
            {
              candidate_mask |= candidate_bit;
            }
          }
        }
      }
      candidate_bit <<= 1;
    }
    active_candidates[index] = candidate_mask;
  }
  if ( object_expression )
  {
    candidate_mask = active_candidates[supplied_arguments];
    if ( candidate_mask )
    {
      while ( (candidate_mask & 1) == 0 )
        candidate_mask >>= 1;
      if ( candidate_mask != 1 )
      {
        actual_qualifiers = object_expression->type_header.kind_qualifiers & 0xC0;
        *rank_slot = 0;
        candidate_bit = 1;
        candidate_mask = 0;
        receiver_candidate_block = block;
        do
        {
          for ( i = 0; receiver_candidate_block->count > i; ++i )
          {
            if ( (active_candidates[supplied_arguments] & candidate_bit) != 0 )
            {
              candidate = receiver_candidate_block->records[i];
              if ( (candidate->flags & 0x2000000) != 0 )
              {
                formal_receiver_qualifiers = actual_qualifiers;
              }
              else
              {
                candidate = cxx_find_formal_parameter(0, &candidate->type_header, 0);
                formal_receiver_qualifiers = candidate->type_header.kind_qualifiers & 0xC0;
              }
              if ( actual_qualifiers == formal_receiver_qualifiers )
              {
                if ( *rank_slot )
                {
                  candidate_mask |= candidate_bit;
                }
                else
                {
                  *rank_slot = 1;
                  candidate_mask = candidate_bit;
                }
              }
              else if ( !*rank_slot && (!actual_qualifiers || (actual_qualifiers & formal_receiver_qualifiers) != 0) )
              {
                candidate_mask |= candidate_bit;
              }
            }
            candidate_bit <<= 1;
          }
          receiver_candidate_block = receiver_candidate_block->next;
        }
        while ( receiver_candidate_block );
        active_candidates[supplied_arguments] = candidate_mask;
      }
    }
  }
  else
  {
    active_candidates[supplied_arguments] = -1;
  }
  candidate_mask = -1;
  for ( indexa = 0; supplied_arguments >= indexa; ++indexa )
    candidate_mask &= active_candidates[indexa];
  if ( candidate_mask )
  {
    indexa = 0;
    while ( (candidate_mask & 1) == 0 )
    {
      candidate_mask >>= 1;
      ++indexa;
    }
  }
  if ( candidate_mask == 1 )
  {
    candidate_bit = 1u << indexa;
    if ( object_expression )
      ++supplied_arguments;
    for ( i = 0; supplied_arguments > i; ++i )
    {
      candidate_mask = ~candidate_bit & active_candidates[i];
      if ( !candidate_mask )
      {
rank_matching_arity_candidate:
        compiler_list_entry = (SdsSymbol *)get_compiler_list_entry(block, indexa, *candidate_count, 1);
        candidate_ranks = conversion_rank_rows[indexa];
        lib_memcpy(selected_call_ranks, candidate_ranks, supplied_arguments + 1);
        vfree(saved_token_pool, (unsigned int)head);
        return compiler_list_entry;
      }
      formal_index = 0;
      while ( candidate_mask )
      {
        while ( (candidate_mask & 1) == 0 )
        {
          candidate_mask >>= 1;
          ++formal_index;
        }
        for ( j = 0; supplied_arguments > j; ++j )
        {
          if ( j != i )
          {
            candidate_ranks = conversion_rank_rows[indexa];
            selected_rank = (signed char)candidate_ranks[j];
            candidate_ranks = conversion_rank_rows[formal_index];
            if ( (signed char)candidate_ranks[j] <= selected_rank )
              break;
          }
        }
        if ( supplied_arguments == j )
          goto rank_matching_arity_candidate;
        candidate_mask &= ~1u;
      }
    }
  }
  cxx_report_qualified_call_error(compiler_list_entry, str_call_to_function_is_ambiguo, object_expression ? &object_expression->type_header : 0);
  *candidate_count = -1;
  vfree(saved_token_pool, (unsigned int)head);
  return compiler_list_entry;
}
