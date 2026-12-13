/* Converts a pointer expression, including qualifier changes, base subobjects and overloaded function addresses. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl cxx_check_member_function_address(SdsExpression *, int, int);
extern int __cdecl derivation_kind_at(SdsTypeHeader *, int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *, SdsTypeHeader *);
extern char *__cdecl diagnostic_context_text(int);
extern char __cdecl report_error_with_text(char *, int);
extern char str_incompatible_pointer_types[];
extern int __cdecl derivation_has_kind16(SdsTypeHeader *);
extern int __cdecl header_is_function(SdsTypeHeader *);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *, unsigned int);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern char str_incompatible_function_pointers[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *);
extern int __cdecl type_base_code(SdsTypeHeader *);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *, SdsTypeHeader *);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
SdsExpression *__cdecl cxx_convert_pointer(SdsTypeHeader *target_type, SdsExpression *expression, int argument_index);

SdsExpression *__cdecl cxx_convert_pointer(SdsTypeHeader *target_type, SdsExpression *expression, int argument_index)
{
  if ( types_assignable((unsigned int *)target_type, (unsigned int *)&expression->type_header, 16) )
  {
    if ( (expression->opcode == EXPR_SYMBOL || expression->opcode == EXPR_PC_RELATIVE_SYMBOL) && derivation_kind_at(target_type, 1) == 2 )
      cxx_check_member_function_address(expression, argument_index, 0);
    return expression;
  }

  SdsTypeHeader target_pointee;
  SdsTypeHeader source_pointee;
  ccm_header_base_step(target_type, &target_pointee);
  ccm_header_base_step(&expression->type_header, &source_pointee);
  if ( derivation_has_kind16(&expression->type_header) && !header_is_function(&source_pointee) )
  {
    report_error_with_text(str_incompatible_pointer_types, (int)diagnostic_context_text(argument_index));
    return 0;
  }
  if ( ccm_qualifier_test(&target_pointee, 0xc0, 3)
    && types_assignable((unsigned int *)&target_pointee, (unsigned int *)&source_pointee, 32) )
    return backend_convert_expression_type(expression, target_type);
  if ( (target_pointee.kind_qualifiers & 0xc0) != 0 )
  {
    SdsTypeHeader unqualified_target;
    copy_words8((unsigned int *)&unqualified_target, (const unsigned int *)&target_pointee);
    unqualified_target.kind_qualifiers &= 0x3f;
    if ( types_assignable((unsigned int *)&unqualified_target, (unsigned int *)&source_pointee, 1) )
      return backend_convert_expression_type(expression, target_type);
  }
  if ( type_base_code(&target_pointee) == 10 && type_base_code(&source_pointee) == 10
    && pointer_targets_compatible(&source_pointee, &target_pointee) )
    return backend_convert_expression_type(expression, target_type);

  if ( header_is_function(&target_pointee) && header_is_function(&source_pointee)
    && (expression->opcode == EXPR_SYMBOL || expression->opcode == EXPR_PC_RELATIVE_SYMBOL) )
  {
    SdsSymbol *overload = (SdsSymbol *)expression->value_or_left;
    while ( overload && !types_assignable((unsigned int *)&overload->type_header, (unsigned int *)&target_pointee, 1) )
      overload = cxx_next_same_name_in_scope(overload, 0);
    if ( overload )
    {
      expression->value_or_left = (unsigned int)overload;
      cxx_check_member_function_address(expression, argument_index, 0);
      make_pointer_type(&target_pointee, &expression->type_header);
      return expression;
    }
    report_error_with_text(str_incompatible_function_pointers, (int)diagnostic_context_text(argument_index));
  }
  else if ( derivation_has_kind16(&expression->type_header)
    || (ccm_qualifier_test(&source_pointee, 0x40, 1) && !ccm_qualifier_test(&target_pointee, 0x40, 1))
    || (ccm_qualifier_test(&source_pointee, 0x80, 2) && !ccm_qualifier_test(&target_pointee, 0x80, 2))
    || !header_is_void((unsigned char *)&target_pointee) )
  {
    report_error_with_text(str_incompatible_pointer_types, (int)diagnostic_context_text(argument_index));
  }
  else if ( header_is_function(&source_pointee) )
  {
    const int source_width = backend_type_size_bytes(&expression->type_header);
    if ( source_width > backend_type_size_bytes(target_type) )
      report_error_with_text(str_incompatible_pointer_types, (int)diagnostic_context_text(argument_index));
  }
  return backend_convert_expression_type(expression, target_type);
}
