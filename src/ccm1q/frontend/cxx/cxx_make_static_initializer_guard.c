/* Declares the static initializer guard symbol, emits its storage and returns the guard assignment expression. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
#include "compiler_operators.h"
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_init_2[];
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern SdsSymbol *ccm1q_ref_symbol_out;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader shift_count_type;
extern int ccm_new_internal_name_id();
extern unsigned char *__cdecl gensym(unsigned int);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
SdsExpression *__cdecl cxx_make_static_initializer_guard(SdsSymbol *object_record);

SdsExpression *__cdecl cxx_make_static_initializer_guard(SdsSymbol *object_record)
{
  unsigned int guard_alignment;
  SdsExpression *guard_expression;
  unsigned int guard_size;
  char *guard_label;
  SdsExpression *initialized_value;
  char *saved_identifier;
  SdsSymbol *guard_record;

  saved_identifier = backend_save_operand_text(&identifier_text);
  lib_strcpy(&identifier_text, str_init_2);
  cxx_append_identifier_component(object_record->name);
  ccm_create_internal_symbol((int *)&ccm1q_ref_symbol_out, &identifier_text, 8, 0);
  guard_record = ccm1q_ref_symbol_out;
  ccm1q_ref_symbol_out->flags |= 9u;
  copy_words8(&guard_record->type_header.kind_qualifiers, &shift_count_type);
  *nominal_record_label_slot(guard_record) = ccm_new_internal_name_id();
  guard_label = gensym(*nominal_record_label_slot(guard_record));
  guard_size = backend_type_size_bytes(&shift_count_type);
  guard_alignment = type_alignment(&shift_count_type);
  add_data_space(3u, 0, guard_alignment, guard_size, guard_label);
  ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
  initialized_value = make_int_constant(1u);
  guard_expression = make_symbol_value((SdsDerivationEntry *)ccm1q_ref_symbol_out, &shift_count_type, 0);
  return make_assignment(EXPR_ASSIGN, guard_expression, initialized_value);
}
