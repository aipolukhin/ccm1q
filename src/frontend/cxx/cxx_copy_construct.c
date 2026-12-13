/* Transfers an existing class temporary when possible, otherwise constructs or copies the object into the destination. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl make_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
extern int __cdecl cxx_is_class_temporary(const SdsExpression *);
extern void __cdecl cxx_unqueue_temporary_destructor(SdsSymbol *);
extern SdsExpression *__cdecl cxx_replace_symbol_in_expression(SdsExpression *, const SdsSymbol *, SdsExpression *, int *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *);
extern SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
extern SdsSymbol *__cdecl cxx_find_const_copy_overload(SdsSymbol *, SdsSymbol *, int);
extern SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *, SdsExpression *, SdsExpression *, unsigned int, int);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern char __cdecl report_error_with_text(char *, int);
extern char str_no_copy_constructors_for_ac[];
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeader *);
extern int __cdecl cxx_copy_stable_object_expression(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *);
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern SdsExpression *__cdecl cxx_synthesize_copy_operation(SdsSymbol *, SdsExpression *, SdsExpression *, int, int);
SdsExpression *__cdecl cxx_copy_construct(SdsExpression *destination_address, SdsExpression *source_expression);

SdsExpression *__cdecl cxx_copy_construct(SdsExpression *destination_address, SdsExpression *source_expression)
{
  SdsTypeHeader *source_type = &source_expression->type_header;
  if ( !destination_address )
  {
    SdsTypeHeader destination_type;
    make_pointer_type(source_type, &destination_type);
    SdsExpression *null_pointer = make_int_constant(0);
    destination_address = backend_convert_expression_type(null_pointer, &destination_type);
  }
  if ( cxx_is_class_temporary(source_expression) )
  {
    SdsExpression *indirection = (SdsExpression *)source_expression->high_word_or_right;
    SdsExpression *symbol_expression = (SdsExpression *)indirection->value_or_left;
    SdsSymbol *temporary = (SdsSymbol *)symbol_expression->value_or_left;
    SdsExpression *initialization = (SdsExpression *)source_expression->value_or_left;
    int replaced;
    cxx_unqueue_temporary_destructor(temporary);
    return cxx_replace_symbol_in_expression(initialization, temporary, destination_address, &replaced);
  }

  SdsSymbol *class_record = (SdsSymbol *)struct_descriptor(source_type);
  SdsSymbol *copy_constructor = cxx_find_copy_constructor(class_record);
  if ( copy_constructor )
  {
    if ( !ccm_qualifier_test(source_type, 0x40, 1) || cxx_find_const_copy_overload(copy_constructor, class_record, 0) )
      return cxx_build_constructor_call(class_record, destination_address, source_expression, 0, 1);
    report_error_with_text(str_no_copy_constructors_for_ac, (int)cxx_class_name_text(class_record));
    return make_int_constant(0);
  }
  if ( destination_address->opcode == EXPR_CONSTANT )
    destination_address = 0;
  else if ( !cxx_passes_class_copy(source_type) )
  {
    SdsExpression *lvalue = (SdsExpression *)cxx_copy_stable_object_expression((int)destination_address);
    SdsExpression *destination = make_indirection(lvalue);
    SdsExpression *assignment = make_assignment(EXPR_ASSIGN, (unsigned char *)destination, source_expression);
    return (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)assignment, (unsigned char *)destination_address);
  }
  return cxx_synthesize_copy_operation(class_record, destination_address, source_expression, 0, 0);
}
