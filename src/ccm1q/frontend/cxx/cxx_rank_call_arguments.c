/* Evaluates each actual argument against a candidate formal list and saves its conversion rank. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeader *, SdsTypeHeader *, SdsExpression *);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **, int, unsigned int *);
int __cdecl cxx_rank_call_arguments(SdsSymbol *candidate_record, SdsExpression *const *argument_nodes, unsigned char *conversion_ranks, int supplied_arguments, const SdsSymbol *base_record);

int __cdecl cxx_rank_call_arguments(SdsSymbol *candidate_record, SdsExpression *const *argument_nodes, unsigned char *conversion_ranks, int supplied_arguments, const SdsSymbol *base_record)
{
  int encoded_parameter_count;
  int actual_count;
  int i;
  int object_conversion_rank;
  int argument_conversion_rank;
  int maximum_count;
  SdsTypeHeader destination;
  SdsExpression *argument_node;
  SdsExpression *receiver;
  SdsTypeHeader type_header;
  int minimum_count;
  int marked_count;
  SdsSymbol *cursor;

  receiver = argument_nodes[supplied_arguments];
  encoded_parameter_count = cxx_count_function_parameters(&marked_count, &candidate_record->type_header, 8u);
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
  if ( receiver && candidate_record->record_class != SDS_SYMBOL_MEMBER )
    actual_count = supplied_arguments + 1;
  if ( actual_count < minimum_count || maximum_count >= 0 && actual_count > maximum_count )
    return 0;
  marked_count = actual_count - supplied_arguments;
  if ( receiver )
  {
    cursor = cxx_find_formal_parameter(0, &candidate_record->type_header, 0);
    if ( cursor )
      copy_words8(&type_header, &cursor->type_header.kind_qualifiers);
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
      cursor = cxx_find_formal_parameter(marked_count, &candidate_record->type_header, 8u);
    }
    else if ( cursor && cursor->record_class != SDS_SYMBOL_FORMAL_END )
    {
      next_parameter_record(&cursor, &cursor);
    }
    if ( cursor && cursor->record_class != SDS_SYMBOL_FORMAL_END )
    {
      argument_node = argument_nodes[i];
      copy_words8(&destination, &argument_node->type_header);
      argument_conversion_rank = cxx_standard_conversion_rank(&destination, &cursor->type_header, argument_node);
    }
    else
    {
      argument_conversion_rank = 7;
    }
    if ( !argument_conversion_rank )
    {
      copy_words8(&type_header, &cursor->type_header.kind_qualifiers);
      if ( type_base_code(&destination) == 10 )
        argument_conversion_rank = cxx_convert_class_value(&destination, &type_header, 0);
      if ( !argument_conversion_rank )
      {
        if ( derivation_has_kind8(&type_header) )
          ccm_header_base_step(&type_header, &type_header);
        if ( type_base_code(&type_header) == 10 )
        {
          unsigned int *value_slot = (unsigned int *)argument_node;
          argument_conversion_rank = convert_by_constructor(&type_header, &value_slot, 0, 0);
        }
      }
      if ( !argument_conversion_rank )
        return 0;
    }
    conversion_ranks[i] = argument_conversion_rank;
  }
  return 1;
}
