/* Builds destruction for recorded expression temporaries and preserves the expression value when requested. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern SdsNameListBlock *cxx_expression_destructor_records;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *);
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern int __cdecl cxx_copy_stable_object_expression(int);
extern SdsExpression *__cdecl cxx_build_implicit_object_call(SdsSymbol *, SdsExpression *, SdsExpression *, unsigned int *);
extern int __cdecl check_const_assignments(int);
extern int __cdecl effects_of(int);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *, SdsExpression *, char, int, unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
extern SdsTypeHeader void_type_header;
extern SdsExpression *__cdecl make_conditional(unsigned char *, SdsExpression *, SdsExpression *);
extern SdsSymbol *__cdecl cxx_find_temporary_companion(const SdsSymbol *);
extern int __cdecl make_indirection(unsigned char *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *);
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
extern int cxx_temporaries_pending;
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern int __cdecl make_temporary(SdsTypeHeader *);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **expression_slot, int preserve_value);

SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **expression_slot, int preserve_value)
{
  SdsExpression *guard_initializers = 0;
  SdsExpression *destructions = 0;
  for ( SdsNameListBlock *block = cxx_expression_destructor_records; block; block = block->next )
  {
    for ( int index = block->count - 1; index >= 0; --index )
    {
      SdsSymbol *temporary_symbol = block->records[index];
      if ( !temporary_symbol )
        continue;
      unsigned int call_flags = 0;
      temporary_symbol->flags |= 0x8000000;
      SdsSymbol *declaring_class = (SdsSymbol *)struct_descriptor(&temporary_symbol->type_header);
      SdsExpression *object_address = make_variable_node((int)temporary_symbol);
      SdsSymbol *destructor = cxx_find_class_destructor(declaring_class);
      SdsExpression *destruction;
      if ( destructor )
      {
        cxx_check_member_access(destructor, 0, declaring_class, 0, 0, 0, 0);
        SdsExpression *argument = make_int_constant(2);
        SdsExpression *address_copy = (SdsExpression *)cxx_copy_stable_object_expression((int)object_address);
        SdsExpression *call = cxx_build_implicit_object_call(destructor, address_copy, argument, &call_flags);
        int checked_call = check_const_assignments((int)call);
        destruction = (SdsExpression *)effects_of(checked_call);
      }
      else
      {
        SdsExpression *address_copy = (SdsExpression *)cxx_copy_stable_object_expression((int)object_address);
        destruction = cxx_synthesize_destructor(declaring_class, address_copy, 2, 0, &call_flags);
      }
      if ( call_flags && destruction )
      {
        SdsExpression *zero = make_int_constant(0);
        SdsExpression *empty = backend_convert_expression_type(zero, &void_type_header);
        SdsExpression *body = backend_convert_expression_type(destruction, &void_type_header);
        destruction = make_conditional((unsigned char *)object_address, body, empty);
      }
      if ( !destruction )
        continue;
      SdsSymbol *guard = cxx_find_temporary_companion(temporary_symbol);
      if ( guard )
      {
        SdsExpression *zero = make_int_constant(0);
        unsigned char *guard_address = (unsigned char *)make_variable_node((int)guard);
        unsigned char *guard_value = (unsigned char *)make_indirection(guard_address);
        SdsExpression *clear_guard = make_assignment(EXPR_ASSIGN, guard_value, zero);
        append_expression_sequence(&guard_initializers, clear_guard);
        zero = make_int_constant(0);
        SdsExpression *empty = backend_convert_expression_type(zero, &void_type_header);
        SdsExpression *body = backend_convert_expression_type(destruction, &void_type_header);
        guard_address = (unsigned char *)make_variable_node((int)guard);
        guard_value = (unsigned char *)make_indirection(guard_address);
        destruction = make_conditional(guard_value, body, empty);
      }
      append_expression_sequence(&destructions, destruction);
    }
  }
  cxx_temporaries_pending = 0;
  SdsExpression *expression = *expression_slot;
  if ( guard_initializers )
  {
    if ( expression )
      expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)guard_initializers, (unsigned char *)expression);
    else
      expression = guard_initializers;
  }
  SdsExpression *saved_value = 0;
  if ( destructions )
  {
    if ( !preserve_value || !*expression_slot || (*expression_slot)->opcode == EXPR_CONSTANT || (*expression_slot)->opcode == EXPR_SYMBOL )
    {
      if ( expression )
        expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)expression, (unsigned char *)destructions);
      else
        expression = destructions;
    }
    else
    {
      saved_value = (SdsExpression *)make_temporary(&(*expression_slot)->type_header);
      unsigned char *destination = (unsigned char *)copy_expression_tree((unsigned int *)saved_value);
      SdsExpression *assignment = make_assignment(EXPR_ASSIGN, destination, expression);
      expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)assignment, (unsigned char *)destructions);
    }
  }
  if ( saved_value )
    expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)expression, (unsigned char *)saved_value);
  *expression_slot = expression;
  return expression;
}
