/* 0041720a cxx_rank_call_arguments (READ: IDA. Evaluates each actual argument against a candidate formal list and saves its conversion rank.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, SdsNodeCandidate *) __asm__("FUN_00414f4b");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **) __asm__("FUN_00414e8b");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **, int, _DWORD *) __asm__("FUN_00427089");
int __cdecl cxx_rank_call_arguments(SdsNominalRecordCandidate *candidate_record, SdsNodeCandidate *const *argument_nodes, unsigned char *conversion_ranks, int supplied_arguments, const SdsNominalRecordCandidate *base_record) __asm__("FUN_0041720a");

int __cdecl cxx_rank_call_arguments(SdsNominalRecordCandidate *candidate_record, SdsNodeCandidate *const *argument_nodes, unsigned char *conversion_ranks, int supplied_arguments, const SdsNominalRecordCandidate *base_record)
{
  int encoded_parameter_count;
  int actual_count;
  int i;
  int object_conversion_rank;
  int argument_conversion_rank;
  int maximum_count;
  SdsTypeHeaderCandidate destination;
  SdsNodeCandidate *argument_node;
  SdsNodeCandidate *receiver;
  SdsTypeHeaderCandidate type_header;
  int minimum_count;
  int marked_count;
  SdsNominalRecordCandidate *cursor;

  receiver = argument_nodes[supplied_arguments];
  encoded_parameter_count = cxx_count_function_parameters(&marked_count, &candidate_record->type_header_18, 8u);
  if ( encoded_parameter_count < 0 )
  {
    minimum_count = -(encoded_parameter_count + 1) - marked_count;
    maximum_count = -1;
  }
  else
  {
    minimum_count = encoded_parameter_count - marked_count;
    maximum_count = encoded_parameter_count;
  }
  actual_count = supplied_arguments;
  if ( receiver && candidate_record->record_class_14 != 98 )
    actual_count = supplied_arguments + 1;
  if ( actual_count < minimum_count || maximum_count >= 0 && actual_count > maximum_count )
    return 0;
  marked_count = actual_count - supplied_arguments;
  if ( receiver )
  {
    cursor = cxx_find_formal_parameter(0, &candidate_record->type_header_18, 0);
    if ( cursor )
      copy_words8(&type_header, &cursor->type_header_18.kind_qualifiers);
    if ( marked_count )
    {
      ccm_header_base_step(&receiver->type_header, &destination);
      object_conversion_rank = cxx_standard_conversion_rank(&destination, &type_header, receiver);
      if ( !object_conversion_rank )
        return 0;
    }
    else if ( base_record )
    {
      object_conversion_rank = 4;
    }
    else
    {
      object_conversion_rank = 1;
    }
    conversion_ranks[supplied_arguments] = object_conversion_rank;
  }
  for ( i = supplied_arguments - 1; i >= 0; --i )
  {
    if ( supplied_arguments - 1 == i )
    {
      cursor = cxx_find_formal_parameter(marked_count, &candidate_record->type_header_18, 8u);
    }
    else if ( cursor && cursor->record_class_14 != 115 )
    {
      next_parameter_record(&cursor, &cursor);
    }
    if ( cursor && cursor->record_class_14 != 115 )
    {
      argument_node = argument_nodes[i];
      copy_words8(&destination, &argument_node->type_header);
      argument_conversion_rank = cxx_standard_conversion_rank(&destination, &cursor->type_header_18, argument_node);
    }
    else
    {
      argument_conversion_rank = 7;
    }
    if ( !argument_conversion_rank )
    {
      copy_words8(&type_header, &cursor->type_header_18.kind_qualifiers);
      if ( type_base_code(&destination) == 10 )
        argument_conversion_rank = cxx_convert_class_value(&destination, &type_header, nullptr);
      if ( !argument_conversion_rank )
      {
        if ( derivation_has_kind8(&type_header) )
          ccm_header_base_step(&type_header, &type_header);
        if ( type_base_code(&type_header) == 10 )
        {
          _DWORD *value_slot = (_DWORD *)argument_node;
          argument_conversion_rank = convert_by_constructor(&type_header, &value_slot, 0, nullptr);
        }
      }
      if ( !argument_conversion_rank )
        return 0;
    }
    conversion_ranks[i] = argument_conversion_rank;
  }
  return 1;
}
