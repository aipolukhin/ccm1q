/* Builds base and member initialization, virtual base pointers and virtual table assignments for a default constructor. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int __cdecl make_tagged_type(int, int);
extern unsigned int __cdecl cxx_allocate_single_object(SdsTypeHeader *type_header);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl cxx_copy_stable_object_expression(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl has_side_effects(int);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_append_virtual_base_initializers(int, int, SdsSymbol *descriptor, SdsSymbol *, int);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl cxx_build_subobject_constructor(SdsTypeHeader *source, SdsSymbol *, SdsSymbol *base_record, int);
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbas[];
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsExpression *__cdecl cxx_build_vtable_initializers(SdsSymbol *, SdsExpression *);
extern char str_vbst[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_ivbp[];
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type);
extern unsigned int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
SdsExpression *__cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, SdsExpression *object_expression, int constructor_mode);

SdsExpression *__cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, SdsExpression *object_expression, int constructor_mode)
{
  SdsExpression *allocation_destination;
  SdsExpression *stabilization_destination;
  SdsExpression *constructed_object;
  SdsExpression *converted_initializers;
  SdsExpression *allocated_address;
  SdsExpression *allocation_failure_value;
  SdsExpression *initializers;
  SdsExpression *node;
  SdsTypeHeader source;
  SdsTypeHeader target_type;
  SdsExpression *allocation_assignment;
  SdsSymbol *member;
  SdsSymbol *cursor;
  SdsExpression *stabilize_object;

  allocation_assignment = 0;
  stabilize_object = 0;
  if ( !object_expression )
  {
    make_tagged_type((int)&source, (int)descriptor);
    node = (SdsExpression *)cxx_allocate_single_object(&source);
    if ( node )
    {
      make_pointer_type(&source, &target_type);
      object_expression = make_temporary(&target_type);
      allocated_address = backend_convert_expression_type(node, &target_type);
      allocation_destination = (SdsExpression *)cxx_copy_stable_object_expression(object_expression);
      allocation_assignment = make_assignment(EXPR_ASSIGN, allocation_destination, allocated_address);
    }
  }
  if ( has_side_effects((int)object_expression) )
  {
    node = make_temporary(&object_expression->type_header);
    stabilization_destination = copy_expression_tree(node);
    stabilize_object = make_assignment(EXPR_ASSIGN, stabilization_destination, object_expression);
    object_expression = node;
    if ( allocation_assignment )
      allocation_assignment = make_comma_expression(EXPR_COMMA, allocation_assignment, stabilize_object);
  }
  initializers = 0;
  if ( !constructor_mode )
  {
    cursor = cxx_find_virtual_base_list(descriptor);
    if ( cursor )
    {
      cxx_append_virtual_base_initializers((int)&initializers, (int)object_expression, descriptor, descriptor, 0);
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( !lib_strcmp(cursor->name, str_vbas) )
        {
          node = (SdsExpression *)cxx_build_subobject_constructor(&object_expression->type_header, cursor, 0, 1);
          append_expression_sequence((SdsExpression **)&initializers, (SdsExpression *)node);
        }
      }
    }
  }
  cursor = descriptor;
  while ( 1 )
  {
    cursor = next_base_class_record(cursor);
    if ( !cursor )
      break;
    if ( (cursor->flags & 0x2000000) == 0 )
    {
      node = (SdsExpression *)cxx_build_subobject_constructor(&object_expression->type_header, 0, cursor, 1);
      append_expression_sequence((SdsExpression **)&initializers, (SdsExpression *)node);
    }
  }
  node = cxx_build_vtable_initializers(descriptor, object_expression);
  append_expression_sequence((SdsExpression **)&initializers, (SdsExpression *)node);
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER || !lib_strcmp(cursor->name, str_vbst) )
      break;
    if ( (member->flags & 0x2002000) == 0
      && !header_is_function(&member->type_header)
      && lib_strcmp(cursor->name, str_ivbp)
      && (cxx_is_constructed_aggregate(&member->type_header) || cxx_is_array_of_constructed_type(&member->type_header)) )
    {
      node = (SdsExpression *)cxx_build_subobject_constructor(&object_expression->type_header, cursor, 0, 0);
      append_expression_sequence((SdsExpression **)&initializers, (SdsExpression *)node);
    }
  }
  if ( allocation_assignment )
  {
    if ( initializers )
    {
      constructed_object = (SdsExpression *)cxx_copy_stable_object_expression(object_expression);
      initializers = make_comma_expression(EXPR_COMMA, initializers, constructed_object);
      allocation_failure_value = (SdsExpression *)cxx_copy_stable_object_expression(object_expression);
      converted_initializers = backend_convert_expression_type(initializers, &target_type);
      return make_conditional(allocation_assignment, converted_initializers, allocation_failure_value);
    }
    else
    {
      return allocation_assignment;
    }
  }
  else if ( initializers && stabilize_object )
  {
    return make_comma_expression(EXPR_COMMA, stabilize_object, initializers);
  }
  return initializers;
}
