/* 00416803 cxx_choose_overload_candidate (READ: IDA. Ranks viable call candidates using their argument conversion ranks and parameter types.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head) __asm__("FUN_0043208d");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern _DWORD __cdecl cxx_compare_base_conversion_types(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *, int) __asm__("FUN_004178c4");
extern BOOL __cdecl class_object_or_reference(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_00417813");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size) __asm__("FID_conflict:_memcpy__at_004975a0");
extern unsigned char selected_call_ranks[CXX_CONVERSION_RANK_BYTES] __asm__("DAT_004be710");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern char *saved_token_pool __asm__("DAT_004a2b34");
extern char __cdecl cxx_report_qualified_call_error(SdsNominalRecordCandidate *, char *, SdsTypeHeaderCandidate *) __asm__("FUN_0041666c");
extern char str_call_to_function_is_ambiguo[] __asm__("s_call_to_function_'%s'_is_ambiguo_004a24c8");
SdsNominalRecordCandidate *__cdecl cxx_choose_overload_candidate(int *candidate_count, int supplied_arguments, SdsNameListBlock *head, SdsNodeCandidate *const *argument_nodes, char *const *conversion_rank_rows, SdsNominalRecordCandidate *base_record) __asm__("FUN_00416803");

SdsNominalRecordCandidate *__cdecl cxx_choose_overload_candidate(int *candidate_count, int supplied_arguments, SdsNameListBlock *head, SdsNodeCandidate *const *argument_nodes, char *const *conversion_rank_rows, SdsNominalRecordCandidate *base_record)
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
  SdsTypeHeaderCandidate formal_type;
  int formal_index;
  int actual_qualifiers;
  int j;
  unsigned int candidate_bit;
  int i;
  unsigned int candidate_mask;
  int has_exact_qualifiers;
  SdsNodeCandidate *object_expression;
  SdsTypeHeaderCandidate type_header;
  SdsTypeHeaderCandidate destination;
  SdsTypeHeaderCandidate best_conversion_type;
  SdsNominalRecordCandidate *compiler_list_entry;
  unsigned int active_candidates[CXX_CALL_ARGUMENT_LIMIT + 1];
  /* The PE stores the rank and mask slot 64 at [ebp-0x14].
     At 64 arguments the receiver qualifier pass clears that mask. */
  unsigned int *const rank_slot = &active_candidates[CXX_CALL_ARGUMENT_LIMIT];
  SdsNominalRecordCandidate *candidate;
  SdsNominalRecordCandidate *formal_parameter;
  unsigned int flags;
  const char *candidate_ranks;

  block = reverse_symbol_list_blocks(head);
  compiler_list_entry = block->records[0];
  object_expression = argument_nodes[supplied_arguments];
  if ( object_expression )
  {
    if ( base_record )
      make_pointer_type(&base_record->type_header_18, &destination);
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
          if ( candidate->record_class_14 != 98 && object_expression )
            ++formal_index;
        }
        if ( !flags && candidate->record_class_14 == 98 && (candidate->flags_08 & 0x2000000) != 0 )
        {
          copy_words8(&formal_type, &destination);
        }
        else
        {
          formal_parameter = cxx_find_formal_parameter(formal_index, &candidate->type_header_18, flags);
          if ( formal_parameter )
            copy_words8(&formal_type, &formal_parameter->type_header_18.kind_qualifiers);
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
              if ( (candidate->flags_08 & 0x2000000) != 0 )
              {
                formal_receiver_qualifiers = actual_qualifiers;
              }
              else
              {
                candidate = cxx_find_formal_parameter(0, &candidate->type_header_18, 0);
                formal_receiver_qualifiers = candidate->type_header_18.kind_qualifiers & 0xC0;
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
LABEL_117:
        compiler_list_entry = (SdsNominalRecordCandidate *)get_compiler_list_entry(block, indexa, *candidate_count, 1);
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
          goto LABEL_117;
        candidate_mask &= ~1u;
      }
    }
  }
  cxx_report_qualified_call_error(compiler_list_entry, str_call_to_function_is_ambiguo, object_expression ? &object_expression->type_header : nullptr);
  *candidate_count = -1;
  vfree(saved_token_pool, (unsigned int)head);
  return compiler_list_entry;
}
