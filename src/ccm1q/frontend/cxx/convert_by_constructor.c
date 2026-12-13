#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *descriptor);
extern char identifier_text;
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl cxx_standard_conversion_rank(SdsTypeHeader *, SdsTypeHeader *, SdsExpression *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *record, unsigned int flags);
extern SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *, SdsExpression *, SdsExpression *, unsigned int, int);
extern SdsExpression *__cdecl cxx_complete_temporary_initialization(SdsSymbol *, SdsExpression *);
int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **value_slot, int build_copy, unsigned int *ambiguous_out);

int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **value_slot, int build_copy, unsigned int *ambiguous_out)
{
  SdsTypeDescriptor *class_descriptor_seen;
  SdsExpression *variable_node;
  int temporary_symbol;
  int match_position;
  SdsTypeHeader source_type;
  int marked_count;
  SdsSymbol *converting_constructor;
  int saved_name;
  SdsTypeHeader source;
  int argument_slack;
  SdsSymbol *descriptor;
  SdsSymbol *record;
  int wanted_count;

  if ( ambiguous_out )
    *ambiguous_out = 0;
  descriptor = (SdsSymbol *)struct_descriptor(type_header);
  record = first_constructor_record(descriptor);
  if ( !record )
    return 0;
  copy_words8(&source_type, *value_slot);
  wanted_count = 1;
  converting_constructor = cxx_find_virtual_base_list(descriptor);
  if ( converting_constructor )
    wanted_count = 2;
  saved_name = identifier_text;
  identifier_text = 0;
  while ( 1 )
  {
    match_position = cxx_count_function_parameters(&marked_count, &record->type_header, 8u);
    argument_slack = match_position < 0 ? -(match_position + 1) - marked_count : match_position - marked_count;
    if ( argument_slack == wanted_count || argument_slack < wanted_count && marked_count + argument_slack >= wanted_count )
    {
      converting_constructor = cxx_find_formal_parameter(0, &record->type_header, 8u);
      if ( !converting_constructor || cxx_standard_conversion_rank(&source_type, &converting_constructor->type_header, (SdsExpression *)*value_slot) )
        goto restore_identifier;
      if ( ambiguous_out && is_struct_or_union_type(&source_type) )
      {
        copy_words8(&source, &converting_constructor->type_header.kind_qualifiers);
        if ( derivation_has_kind8(&source) )
          ccm_header_base_step(&source, &source);
        if ( !is_struct_or_union_type(&source) || (class_descriptor_seen = struct_descriptor(&source), class_descriptor_seen != (SdsTypeDescriptor *)descriptor) )
        {
          if ( cxx_convert_class_value(&source_type, &source, 0) )
            break;
        }
      }
    }
    record = cxx_next_same_name_in_scope(record, 0);
    if ( !record )
      goto restore_identifier;
  }
  *ambiguous_out = 1;
restore_identifier:
  identifier_text = saved_name;
  if ( !record )
    return 0;
  if ( build_copy )
  {
    record = (SdsSymbol *)cxx_make_object_temporary(type_header);
    temporary_symbol = (int)*value_slot;
    variable_node = make_variable_node((int)record);
    *value_slot = (unsigned int *)cxx_build_constructor_call(descriptor, variable_node, (SdsExpression *)temporary_symbol, 0, 1);
    *value_slot = (unsigned int *)cxx_complete_temporary_initialization(record, (SdsExpression *)*value_slot);
  }
  return 5;
}
