/* Builds a synthesized body for construction, destruction, copy construction or assignment. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int scope_stack_top;
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern unsigned int __cdecl cxx_has_virtual_base(SdsSymbol *record);
extern SdsExpression *__cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, SdsExpression *, int);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *, char, int, unsigned int *);
extern unsigned int __cdecl cxx_reference_to_pointer_type(SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int, unsigned int);
extern SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *, SdsExpression *, SdsExpression *);
extern int __cdecl check_const_assignments(int);
extern SdsExpression *__cdecl effects_of(int);
extern SdsExpression *__cdecl cxx_synthesize_copy_operation(SdsSymbol *descriptor, SdsExpression *, SdsExpression *type_header, int, int);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_dovcthk[];
SdsExpression *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeader *type_header, int thunk_kind, int original_method);

SdsExpression *__cdecl cxx_build_virtual_cast_thunk_body(SdsTypeHeader *type_header, int thunk_kind, int original_method)
{
  SdsExpression *object_parameter;
  int method_call;
  int checked_call;
  SdsExpression *source_parameter;
  SdsExpression *virtual_base_flag;
  SdsExpression *source_argument;
  SdsSymbol *cursor;
  SdsExpression *generated_body;
  SdsExpression *object_expression;
  SdsTypeHeader destination;
  SdsExpression *source_reference;
  SdsTypeDescriptor *class_descriptor;

  cursor = (SdsSymbol *)ccm_function_descriptor(type_header);
  next_parameter_record(&cursor, &cursor);
  object_parameter = make_variable_node((int)cursor);
  object_expression = make_indirection(object_parameter);
  ccm_header_base_step(&cursor->type_header, &destination);
  class_descriptor = struct_descriptor(&destination);
  if ( cxx_symbol_scope_id(class_descriptor) )
  {
    scope_stack_top -= 4;
    *(unsigned short *)scope_stack_top = cxx_symbol_scope_id(class_descriptor);
    *(unsigned short *)(scope_stack_top + 2) = 0;
  }
  switch ( thunk_kind )
  {
    case 1:
      if ( original_method )
      {
        generated_body = 0;
        if ( cxx_has_virtual_base((SdsSymbol *)class_descriptor) )
          generated_body = make_int_constant(0);
        goto build_method_call;
      }
      if ( cxx_symbol_scope_id(class_descriptor) )
        scope_stack_top += 4;
      return cxx_synthesize_default_constructor((SdsSymbol *)class_descriptor, object_expression, 0);
    case 2:
      generated_body = cxx_synthesize_destructor((SdsSymbol *)class_descriptor, object_expression, 2, 0, 0);
      goto finish_thunk_body;
    case 3:
    case 4:
      next_parameter_record(&cursor, &cursor);
      source_parameter = make_variable_node((int)cursor);
      generated_body = make_indirection(source_parameter);
      source_reference = generated_body;
      cxx_reference_to_pointer_type(generated_body, generated_body);
      generated_body = make_indirection(generated_body);
      if ( original_method )
      {
        if ( thunk_kind == 3 && cxx_has_virtual_base((SdsSymbol *)class_descriptor) )
        {
          source_argument = generated_body;
          virtual_base_flag = make_int_constant(0);
          generated_body = cxx_prepend_call_argument((unsigned int)virtual_base_flag, (unsigned int)source_argument);
        }
build_method_call:
        method_call = cxx_call_with_implicit_object(original_method, (int)object_expression, generated_body);
        checked_call = check_const_assignments(method_call);
        generated_body = effects_of(checked_call);
      }
      else
      {
        generated_body = cxx_synthesize_copy_operation((SdsSymbol *)class_descriptor, object_expression, generated_body, 0, thunk_kind == 4);
      }
      goto finish_thunk_body;
    default:
      ccm_template_error(str_dovcthk);
finish_thunk_body:
      if ( cxx_symbol_scope_id(class_descriptor) )
        scope_stack_top += 4;
      return generated_body;
  }
}
