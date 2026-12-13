/* Calls a matching copy operation or synthesizes the required memberwise copy. */
#include "compiler_abi.h"
#include "compiler_operators.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol *cxx_find_copy_assignment(SdsSymbol *descriptor);
SdsSymbol *cxx_find_copy_constructor(SdsSymbol *descriptor);
SdsExpression *make_int_constant(unsigned int);
SdsExpression *cxx_prepend_call_argument(unsigned int, unsigned int);
unsigned int cxx_has_virtual_base(SdsSymbol *record);
extern int copy_operation_synthesis_state;
char *cxx_class_name_text(SdsSymbol *class_record);
char report_error_with_two_texts(char *Format, int, int);
extern char str_for_class_is_not_accessi[];
extern char str_assignment_operator_4[];
extern char str_copy_constructor_4[];
SdsExpression *cxx_call_with_implicit_object(SdsSymbol *, SdsExpression *, SdsExpression *);
SdsExpression *cxx_synthesize_copy_operation(SdsSymbol *descriptor, SdsExpression *, SdsExpression *type_header, int, int);
unsigned int cxx_copy_stable_object_expression(SdsExpression *);
SdsExpression *make_indirection(SdsExpression *);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *node);
int check_const_assignments(int);
SdsExpression *effects_of(int);
SdsExpression *cxx_call_or_synthesize_copy(SdsExpression *destination_object, SdsExpression *source_object, SdsTypeHeader *type_header, unsigned int copy_flags, int assignment_operation, int access_checked);

SdsExpression *cxx_call_or_synthesize_copy(
        SdsExpression *destination_object,
        SdsExpression *source_object,
        SdsTypeHeader *type_header,
        unsigned int copy_flags,
        int assignment_operation,
        int access_checked)
{
  SdsExpression *stable_destination;
  SdsExpression *hidden_constructor_argument;
  char *class_name;
  int checked_copy;
  SdsExpression *copy_expression;
  SdsSymbol *descriptor;
  SdsSymbol *copy_operation;
  SdsExpression *destination_lvalue;
  SdsExpression *stable_source;

  descriptor = (SdsSymbol *)ccm_function_descriptor(type_header);
  if ( assignment_operation )
    copy_operation = cxx_find_copy_assignment(descriptor);
  else
    copy_operation = cxx_find_copy_constructor(descriptor);
  if ( copy_operation )
  {
    if ( !assignment_operation && cxx_has_virtual_base(descriptor) )
    {
      hidden_constructor_argument = make_int_constant(copy_flags);
      source_object = cxx_prepend_call_argument((unsigned int)hidden_constructor_argument, (unsigned int)source_object);
    }
    if ( !access_checked && (copy_operation->flags & 0x800) != 0 )
    {
      if ( copy_operation_synthesis_state )
      {
        copy_operation_synthesis_state = 2;
      }
      else
      {
        class_name = cxx_class_name_text(descriptor);
        report_error_with_two_texts(
          str_for_class_is_not_accessi,
          (int)&str_assignment_operator_4[(str_copy_constructor_4 - str_assignment_operator_4) & ((assignment_operation != 0) - 1)],
          (int)class_name);
      }
    }
    copy_expression = cxx_call_with_implicit_object((int)copy_operation, (int)destination_object, source_object);
  }
  else
  {
    copy_expression = cxx_synthesize_copy_operation(descriptor, destination_object, source_object, copy_flags, assignment_operation);
    if ( !copy_expression )
    {
      stable_destination = (SdsExpression *)cxx_copy_stable_object_expression(destination_object);
      destination_lvalue = make_indirection(stable_destination);
      stable_source = (SdsExpression *)cxx_copy_stable_object_expression(source_object);
      copy_expression = make_assignment(EXPR_ASSIGN, destination_lvalue, stable_source);
    }
  }
  checked_copy = check_const_assignments((int)copy_expression);
  return effects_of(checked_copy);
}
