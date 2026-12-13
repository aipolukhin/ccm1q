/* Finds the table symbol and adds an assignment of its address to the class virtual table pointer. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_vtp_set[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern size_t __cdecl lib_strlen(const char *Str);
extern char identifier_text[256];
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char str_vtbl[];
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table();
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_deferred_definitions;
extern SdsSymbol *__cdecl cxx_find_unmarked_nonpure_virtual(SdsSymbol *class_record);
extern int __cdecl symbol_list_contains(const SdsSymbol *, SdsNameListBlock *const *);
extern SdsSymbol *__cdecl cxx_get_or_declare_vtable_symbol(SdsSymbol *class_record, int look_up_in_class_scope, const SdsTypeHeader *table_type);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_address_of_function(int);
extern int __cdecl cxx_vtable_pointer_offset(SdsSymbol *record);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *);
extern SdsExpression *__cdecl cxx_adjust_member_object(SdsExpression *, unsigned int *, SdsSymbol *, SdsSymbol *);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
int __cdecl cxx_append_vtable_initializer(SdsSymbol *table_owner, SdsSymbol *class_record, SdsSymbol *base_subobject, SdsExpression *object_expression, SdsExpression **assignments);

int __cdecl cxx_append_vtable_initializer(
        SdsSymbol *table_owner,
        SdsSymbol *class_record,
        SdsSymbol *base_subobject,
        SdsExpression *object_expression,
        SdsExpression **assignments)
{
  SdsSymbol *base_class;
  SdsExpression *table_value;
  SdsExpression *offset_argument_pair;
  SdsExpression *table_pointer_member;
  SdsExpression *table_address;
  size_t class_name_length;
  SdsTypeHeader destination;
  SdsDerivationEntry *table_symbol;
  unsigned int byte_offset;
  SdsTypeHeader source;
  SdsExpression *first;
  SdsSymbol *virtual_method;
  SdsSymbol *cursor;

  if ( cxx_find_vtable_pointer(class_record) )
    goto find_virtual_method;
  cursor = next_base_class_record(class_record);
  if ( !cursor )
    ccm_template_error(str_vtp_set);
  base_class = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
  if ( cxx_append_vtable_initializer(table_owner, base_class, cursor, object_expression, assignments) )
    return 1;
find_virtual_method:
  cursor = class_record;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
      return 0;
    virtual_method = cursor;
  }
  while ( !header_is_function(&cursor->type_header) || (virtual_method->member_function_flags & 1) == 0 );
  class_name_length = lib_strlen(identifier_text);
  cxx_append_identifier_component(str_vtbl);
  source.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  source.derivation_count = 2;
  source.derivation_index = -4;
  source.derivation_table = cxx_default_function_derivation_table();
  if ( (table_owner->flags & 0x8000) != 0
    && !cxx_find_unmarked_nonpure_virtual(table_owner)
    && !symbol_list_contains(table_owner, &cxx_deferred_definitions) )
  {
    append_symbol_to_block_list(table_owner, &cxx_deferred_definitions);
  }
  table_symbol = (SdsDerivationEntry *)cxx_get_or_declare_vtable_symbol(table_owner, 0, &source);
  identifier_text[class_name_length] = 0;
  table_value = make_symbol_value(table_symbol, &source, 0);
  table_address = make_address_of_function((int)table_value);
  byte_offset = cxx_vtable_pointer_offset(class_record);
  first = cxx_copy_stable_object_expression((unsigned int *)object_expression);
  if ( base_subobject )
    first = (SdsExpression *)cxx_adjust_member_object(first, &byte_offset, table_owner, base_subobject);
  make_pointer_type(&source, &destination);
  offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(first, byte_offset, &destination);
  table_pointer_member = make_indirection(offset_argument_pair);
  first = make_assignment(EXPR_ASSIGN, table_pointer_member, table_address);
  if ( *assignments )
    *assignments = make_comma_expression(EXPR_COMMA, *assignments, first);
  else
    *assignments = first;
  return 1;
}
