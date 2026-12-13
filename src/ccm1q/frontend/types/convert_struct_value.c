#include "compiler_abi.h"
extern int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **, int, unsigned int *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl cxx_copy_construct(SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl cxx_complete_temporary_initialization(SdsSymbol *, SdsExpression *);
extern int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern unsigned int __cdecl diagnostic_context_text(int);
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_constructor_conversion_ambigui[];
int __cdecl convert_struct_value(SdsTypeHeader *type_header, const SdsTypeHeader **value_slot, int context);

int __cdecl convert_struct_value(SdsTypeHeader *type_header, const SdsTypeHeader **value_slot, int context)
{
  SdsTypeDescriptor *target_descriptor;
  SdsExpression *variable_node;
  SdsTypeDescriptor *class_descriptor_seen;
  int context_text;
  SdsTypeHeader *value_header;
  int class_name;
  int by_constructor;
  unsigned int *saved_value;
  SdsTypeHeader value_type;
  int ambiguous;
  int temporary_symbol;

  if ( !is_struct_or_union_type(*value_slot) )
    return convert_by_constructor(type_header, (unsigned int **)value_slot, 1, 0);
  copy_words8(&value_type, *value_slot);
  target_descriptor = struct_descriptor(type_header);
  if ( target_descriptor == struct_descriptor(&value_type) )
  {
    temporary_symbol = (int)cxx_make_object_temporary(type_header);
    value_header = (SdsTypeHeader *)*value_slot;
    variable_node = make_variable_node(temporary_symbol);
    *value_slot = (const SdsTypeHeader *)cxx_copy_construct((SdsExpression *)variable_node, (SdsExpression *)value_header);
    *value_slot = (const SdsTypeHeader *)cxx_complete_temporary_initialization((SdsSymbol *)temporary_symbol, (SdsExpression *)*value_slot);
    return 1;
  }
  by_constructor = 1;
  saved_value = *value_slot;
  if ( cxx_convert_class_value(&value_type, type_header, (SdsExpression **)value_slot) )
  {
    by_constructor = 0;
    value_slot = (const SdsTypeHeader **)&saved_value;
  }
  ambiguous = 0;
  if ( convert_by_constructor(type_header, (unsigned int **)value_slot, by_constructor, context == 0 ? &ambiguous : 0) )
  {
    if ( !by_constructor && !ambiguous )
    {
      class_descriptor_seen = struct_descriptor(type_header);
      class_name = (int)cxx_class_name_text((SdsSymbol *)class_descriptor_seen);
      context_text = diagnostic_context_text(context);
      report_error_with_two_texts(str_constructor_conversion_ambigui, context_text, class_name);
    }
  }
  else if ( by_constructor )
  {
    return 0;
  }
  return 1;
}
