/* Builds a call to a declared destructor or a generated destructor sequence. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl cxx_resolve_member_call_arguments(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int, unsigned int *);
extern SdsSymbol *diagnostic_function_symbol;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *, char, int, unsigned int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_dtdobj[];
extern int __cdecl check_const_assignments(int);
extern SdsExpression *__cdecl effects_of(int);
SdsExpression *__cdecl cxx_call_or_synthesize_destructor(SdsExpression *object_expression, SdsTypeHeader *type_header, unsigned int destructor_flags, int call_existing_destructor, unsigned int *cleanup_flags);

SdsExpression *__cdecl cxx_call_or_synthesize_destructor(
        SdsExpression *object_expression,
        SdsTypeHeader *type_header,
        unsigned int destructor_flags,
        int call_existing_destructor,
        unsigned int *cleanup_flags)
{
  SdsExpression *hidden_destructor_argument;
  SdsExpression *resolved_arguments;
  int checked_cleanup;
  SdsExpression *argument_tree;
  SdsTypeHeader destructor_type;
  SdsExpression *callee_node;
  int call_cleanup_flags;
  SdsSymbol *class_record;
  SdsSymbol *class_destructor;

  call_cleanup_flags = 0;
  class_record = (SdsSymbol *)ccm_function_descriptor(type_header);
  class_destructor = cxx_find_class_destructor(class_record);
  if ( class_destructor )
  {
    copy_words8(&destructor_type, &class_destructor->type_header);
    callee_node = make_symbol_value((SdsDerivationEntry *)class_destructor, &destructor_type, 0);
    hidden_destructor_argument = make_int_constant(destructor_flags);
    resolved_arguments = cxx_resolve_member_call_arguments(
           &class_destructor,
           &callee_node->type_header,
           hidden_destructor_argument,
           object_expression,
           0,
           call_existing_destructor,
           &call_cleanup_flags);
    diagnostic_function_symbol = class_destructor;
    argument_tree = bcall(resolved_arguments, callee_node);
  }
  else
  {
    argument_tree = cxx_synthesize_destructor(class_record, object_expression, destructor_flags, call_existing_destructor, &call_cleanup_flags);
  }
  if ( cleanup_flags )
  {
    *cleanup_flags |= call_cleanup_flags;
  }
  else if ( call_cleanup_flags )
  {
    ccm_template_error(str_dtdobj);
  }
  checked_cleanup = check_const_assignments((int)argument_tree);
  return effects_of(checked_cleanup);
}
