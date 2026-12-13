/* Builds the sequence of member and base destructor calls and optional deallocation. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern int __cdecl has_side_effects(int);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl cxx_build_subobject_destructor(SdsTypeHeader *source, SdsSymbol *, SdsSymbol *base_record, int, int *, int);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbas[];
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern char str_vbst[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_ivbp[];
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type);
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *);
extern unsigned int __cdecl cxx_call_operator_delete(SdsExpression *node, SdsFunctionDescriptor *descriptor);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader void_type_header;
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *object_expression, char destructor_flags, int call_existing_destructor, unsigned int *cleanup_flags);

SdsExpression *__cdecl cxx_synthesize_destructor(
        SdsSymbol *descriptor,
        SdsExpression *object_expression,
        char destructor_flags,
        int call_existing_destructor,
        unsigned int *cleanup_flags)
{
  SdsExpression *stabilization_destination;
  SdsSymbol *virtual_base_cleanup;
  SdsSymbol *base_cleanup;
  SdsSymbol *member_cleanup;
  SdsExpression *stable_object;
  int deallocation;
  SdsExpression *zero_constant;
  SdsExpression *cleanup_value;
  SdsExpression *null_cleanup_value;
  SdsNameListBlock *i;
  SdsNameListBlock *head;
  int j;
  SdsExpression *node;
  SdsNameListBlock *cleanup_block;
  SdsSymbol *member;
  int accumulated_cleanup_flags;
  SdsSymbol *cursor;
  SdsExpression *stabilize_object;

  accumulated_cleanup_flags = 0;
  head = 0;
  stabilize_object = 0;
  if ( has_side_effects((int)object_expression) )
  {
    node = make_temporary(&object_expression->type_header);
    stabilization_destination = copy_expression_tree(node);
    stabilize_object = make_assignment(EXPR_ASSIGN, stabilization_destination, object_expression);
    object_expression = node;
  }
  if ( (destructor_flags & 2) != 0 )
  {
    cursor = cxx_find_virtual_base_list(descriptor);
    if ( cursor )
    {
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( !lib_strcmp(cursor->name, str_vbas) )
        {
          virtual_base_cleanup = (SdsSymbol *)cxx_build_subobject_destructor(&object_expression->type_header, cursor, 0, 0, &accumulated_cleanup_flags, 1);
          append_symbol_to_block_list(virtual_base_cleanup, &head);
        }
      }
    }
  }
  cursor = descriptor;
  if ( !call_existing_destructor )
    call_existing_destructor = cxx_find_class_destructor(descriptor) != 0;
  while ( 1 )
  {
    cursor = next_base_class_record(cursor);
    if ( !cursor )
      break;
    if ( (cursor->flags & 0x2000000) == 0 )
    {
      base_cleanup = (SdsSymbol *)cxx_build_subobject_destructor(&object_expression->type_header, 0, cursor, 0, &accumulated_cleanup_flags, call_existing_destructor);
      append_symbol_to_block_list(base_cleanup, &head);
    }
  }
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
      && cxx_type_needs_destruction(&cursor->type_header) )
    {
      member_cleanup = (SdsSymbol *)cxx_build_subobject_destructor(&object_expression->type_header, cursor, 0, 2, &accumulated_cleanup_flags, 1);
      append_symbol_to_block_list(member_cleanup, &head);
    }
  }
  node = 0;
  for ( i = head; i; i = cleanup_block->next )
  {
    cleanup_block = i;
    for ( j = i->count - 1; j >= 0; --j )
      append_expression_sequence((SdsExpression **)&node, (SdsExpression *)cleanup_block->records[j]);
  }
  if ( (destructor_flags & 1) != 0 )
  {
    stable_object = cxx_copy_stable_object_expression(object_expression);
    deallocation = cxx_call_operator_delete(stable_object, (SdsFunctionDescriptor *)descriptor);
    append_expression_sequence((SdsExpression **)&node, (SdsExpression *)deallocation);
  }
  if ( node && stabilize_object )
    node = make_comma_expression(EXPR_COMMA, stabilize_object, node);
  if ( cleanup_flags )
  {
    *cleanup_flags |= accumulated_cleanup_flags;
  }
  else if ( accumulated_cleanup_flags )
  {
    zero_constant = make_int_constant(0);
    null_cleanup_value = backend_convert_expression_type(zero_constant, &void_type_header);
    cleanup_value = backend_convert_expression_type(node, &void_type_header);
    return make_conditional(object_expression, cleanup_value, null_cleanup_value);
  }
  return node;
}
