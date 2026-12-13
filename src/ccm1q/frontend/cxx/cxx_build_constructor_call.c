/* Builds and checks a constructor call, adding the virtual base argument for classes that require it. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *);
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int, unsigned int);
extern int __cdecl cxx_has_virtual_base(SdsSymbol *);
extern SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *, SdsExpression *, SdsExpression *);
extern int __cdecl check_const_assignments(int);
extern int __cdecl effects_of(int);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern char __cdecl report_error_with_text(char *, int);
extern char str_no_constructor_defined_for_class[];
SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *class_record, SdsExpression *object_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);

SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *class_record, SdsExpression *object_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access)
{
  SdsSymbol *constructor = first_constructor_record(class_record);
  if ( !constructor )
  {
    report_error_with_text(str_no_constructor_defined_for_class, (int)cxx_class_name_text(class_record));
    return 0;
  }
  if ( check_access )
    cxx_check_member_access(constructor, 0, class_record, 0, 0, 0, 0);
  if ( cxx_has_virtual_base(class_record) )
  {
    SdsExpression *base_argument = make_int_constant(virtual_base_argument);
    arguments = cxx_prepend_call_argument((unsigned int)base_argument, (unsigned int)arguments);
  }
  SdsExpression *call = cxx_call_with_implicit_object(constructor, object_address, arguments);
  int checked_call = check_const_assignments((int)call);
  return (SdsExpression *)effects_of(checked_call);
}
