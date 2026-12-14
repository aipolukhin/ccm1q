/* Uses the declared constructor when present and otherwise builds the default constructor body. */
#include "cxx_record_types.h"
#include "cxx_parse_state.h"
#include "expression_operands.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol *first_constructor_record(SdsSymbol *descriptor);
SdsExpression *cxx_call_or_synthesize_constructor(SdsExpression *object_expression, SdsTypeHeader *type_header, unsigned int constructor_mode)
{
  SdsExpression *checked_expression;
  SdsExpression *synthesized_initializer;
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
    checked_expression = check_const_assignments(constructor_call);
  }
  else
  {
    synthesized_initializer = cxx_synthesize_default_constructor(descriptor, object_expression, constructor_mode);
    checked_expression = check_const_assignments(synthesized_initializer);
  }
  return effects_of(checked_expression);
}
