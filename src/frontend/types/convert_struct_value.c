#include "compiler_abi.h"
#include "type_queries.h"
#include "record_copy.h"
#include "expression_operands.h"

int convert_by_constructor(SdsTypeHeader *type_header, unsigned int **, int, unsigned int *);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
SdsSymbol *cxx_make_object_temporary(SdsTypeHeader *);
SdsExpression *make_variable_node(int);
SdsExpression *cxx_copy_construct(SdsExpression *, SdsExpression *);
SdsExpression *cxx_complete_temporary_initialization(SdsSymbol *, SdsExpression *);
int cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
char *cxx_class_name_text(SdsSymbol *);
unsigned int diagnostic_context_text(int);
char report_error_with_two_texts(char *Format, int, int);
extern char str_constructor_conversion_ambigui[];
int convert_struct_value(SdsTypeHeader *type_header, SdsExpression **value_slot, int context)
{
  SdsTypeDescriptor *target_descriptor;
  SdsExpression *variable_node;
  SdsTypeDescriptor *class_descriptor_seen;
  int context_text;
  int class_name;
  int by_constructor;
  SdsExpression *saved_value;
  SdsTypeHeader value_type;
  unsigned int ambiguous;
  SdsSymbol *temporary_symbol;

  if ( !is_struct_or_union_type(*value_slot) )
    return convert_by_constructor(type_header, (unsigned int **)value_slot, 1, 0);
  value_type = (*value_slot)->type_header;
  target_descriptor = struct_descriptor(type_header);
  if ( target_descriptor == struct_descriptor(&value_type) )
  {
    temporary_symbol = cxx_make_object_temporary(type_header);
    variable_node = make_variable_node((int)temporary_symbol);
    *value_slot = cxx_copy_construct(variable_node, *value_slot);
    *value_slot = cxx_complete_temporary_initialization(temporary_symbol, *value_slot);
    return 1;
  }
  by_constructor = 1;
  saved_value = *value_slot;
  if ( cxx_convert_class_value(&value_type, type_header, value_slot) )
  {
    by_constructor = 0;
    value_slot = &saved_value;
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
