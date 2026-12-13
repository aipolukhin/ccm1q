/* Uses the declared constructor when present and otherwise builds the default constructor body. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern unsigned int __cdecl cxx_has_virtual_base(SdsSymbol *record);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *, SdsExpression *, SdsExpression *);
extern int __cdecl check_const_assignments(int);
extern unsigned int __cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, int, unsigned int);
extern SdsExpression *__cdecl effects_of(int);
SdsExpression *__cdecl cxx_call_or_synthesize_constructor(int object_expression, SdsTypeHeader *type_header, unsigned int constructor_mode);

SdsExpression *__cdecl cxx_call_or_synthesize_constructor(int object_expression, SdsTypeHeader *type_header, unsigned int constructor_mode)
{
  int checked_expression;
  int synthesized_initializer;
  SdsExpression *virtual_base_mode;
  int constructor_call;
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
    constructor_call = cxx_call_with_implicit_object((int)member_record, object_expression, virtual_base_mode);
    checked_expression = check_const_assignments(constructor_call);
  }
  else
  {
    synthesized_initializer = cxx_synthesize_default_constructor(descriptor, object_expression, constructor_mode);
    checked_expression = check_const_assignments(synthesized_initializer);
  }
  return effects_of(checked_expression);
}
