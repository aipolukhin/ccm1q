/* Uses the declared constructor when present and otherwise builds the default constructor body. */
#include "cxx_record_types.h"
#include "expression_operands.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol *first_constructor_record(SdsSymbol *descriptor);
SdsExpression *make_int_constant(unsigned int);
unsigned int cxx_has_virtual_base(SdsSymbol *record);
char cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
int check_const_assignments(int);
unsigned int cxx_synthesize_default_constructor(SdsSymbol *descriptor, int, unsigned int);
SdsExpression *effects_of(int);
SdsExpression *cxx_call_or_synthesize_constructor(SdsExpression *object_expression, SdsTypeHeader *type_header, unsigned int constructor_mode)
{
  int checked_expression;
  int synthesized_initializer;
  SdsExpression *virtual_base_mode;
  SdsExpression *constructor_call;
  SdsSymbol *descriptor;
  SdsSymbol *member_record;

  descriptor = (SdsSymbol *)ccm_function_descriptor(type_header);
  member_record = first_constructor_record(descriptor);
  if ( member_record )
  {
    virtual_base_mode = 0;
    if ( cxx_has_virtual_base(descriptor) )
      virtual_base_mode = make_int_constant(constructor_mode);
    cxx_check_member_access(member_record, 0, descriptor, 0, 0, 0, 0);
    constructor_call = cxx_call_with_implicit_object(member_record, object_expression, virtual_base_mode);
    checked_expression = check_const_assignments((int)constructor_call);
  }
  else
  {
    synthesized_initializer = cxx_synthesize_default_constructor(descriptor, (int)object_expression, constructor_mode);
    checked_expression = check_const_assignments(synthesized_initializer);
  }
  return effects_of(checked_expression);
}
