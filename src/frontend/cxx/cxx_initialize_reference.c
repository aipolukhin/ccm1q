/* Binds a reference to a compatible object or materializes a temporary with the required initialization and cleanup. */
#include "compiler_abi.h"
#include "options_file.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsSymbol *initializer_aggregate;
extern void __cdecl ccm_header_base_step(SdsTypeHeader *, SdsTypeHeader *);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern char *__cdecl diagnostic_context_text(int);
extern char __cdecl report_error_with_text(char *, int);
extern char str_incompatible_type_for_referenc[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
extern int __cdecl reads_volatile(SdsTypeHeader *);
extern void __cdecl cxx_normalize_member_or_constant_operand(SdsExpression **);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern void __cdecl make_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *, char, int);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern char temporary_reference_name[4];
extern int ccm_new_internal_name_id(void);
extern int __cdecl make_symbol_value(int, int, int);
extern int __cdecl make_temporary(SdsTypeHeader *);
extern SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *);
extern int __cdecl cxx_queue_declared_object_destructor(SdsSymbol *, int);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *);
extern SdsSymbol *initializer_symbol;
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl cxx_copy_construct(SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *);
extern int __cdecl cxx_is_class_temporary(const SdsExpression *);
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeader *);
extern int initializer_has_code;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
extern SdsNameListBlock *initializer_pending_count;
extern SdsNameListBlock *cxx_static_constructor_list;
extern int initializer_not_file_scope;
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern int __cdecl header_is_function(SdsTypeHeader *);
extern int __cdecl base_type_is_array(unsigned char *);
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
extern int __cdecl cxx_conditional_binds_reference(const SdsExpression *, SdsTypeHeader *);
extern int __cdecl type_base_code(SdsTypeHeader *);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *);
SdsExpression *__cdecl cxx_initialize_reference(SdsTypeHeader *reference_type, SdsExpression *initializer, int argument_index);

SdsExpression *__cdecl cxx_initialize_reference(SdsTypeHeader *reference_type, SdsExpression *initializer, int argument_index)
{
  const int declaration_initializer = argument_index == -1;
  initializer_aggregate = 0;
  if ( declaration_initializer )
    argument_index = 0;

  SdsTypeHeader referent_type;
  SdsTypeHeader value_type;
  ccm_header_base_step(reference_type, &referent_type);
  copy_words8((unsigned int *)&value_type, (const unsigned int *)&initializer->type_header);
  if ( derivation_has_kind8(&value_type) && types_assignable((unsigned int *)reference_type, (unsigned int *)&value_type, 1) )
    return initializer;

  int binds_to_base = 0;
  if ( (cxx_find_indirection_operand(initializer) || cxx_conditional_binds_reference(initializer, &referent_type))
    && (types_assignable((unsigned int *)&referent_type, (unsigned int *)&value_type, 32)
     || (type_base_code(&referent_type) == 10 && type_base_code(&value_type) == 10
       && (binds_to_base = pointer_targets_compatible(&value_type, &referent_type)) != 0))
    && (!declaration_initializer || binds_to_base
     || (!cxx_is_constructed_aggregate(&referent_type) && !cxx_type_needs_destruction(&referent_type))
     || !cxx_is_class_temporary(initializer)) )
  {
    if ( !types_assignable((unsigned int *)&referent_type, (unsigned int *)&value_type, 1) )
    {
      const char previous_diagnostic_option = compiler_options.honor_volatile_qualifiers;
      compiler_options.honor_volatile_qualifiers = 1;
      if ( (!ccm_qualifier_test(&referent_type, 0x40, 1) && ccm_qualifier_test(&value_type, 0x40, 1))
        || (!ccm_qualifier_test(&referent_type, 0x80, 2)
         && (reads_volatile(&initializer->type_header) || ccm_qualifier_test(&value_type, 0x80, 2))) )
        report_error_with_text(str_incompatible_type_for_referenc, (int)diagnostic_context_text(argument_index));
      compiler_options.honor_volatile_qualifiers = previous_diagnostic_option;
    }
    if ( initializer->opcode == EXPR_INDIRECTION && derivation_has_kind16((SdsTypeHeader *)initializer->value_or_left) )
      cxx_normalize_member_or_constant_operand(&initializer);
    initializer = cxx_member_address(initializer);
    if ( binds_to_base )
    {
      make_pointer_type(&referent_type, &value_type);
      return backend_convert_expression_type(initializer, &value_type);
    }
    return initializer;
  }
  if ( !ccm_qualifier_test(&referent_type, 0x40, 1) || header_is_function(&referent_type) || base_type_is_array((unsigned char *)&referent_type) )
  {
    report_error_with_text(str_incompatible_type_for_referenc, (int)diagnostic_context_text(argument_index));
    return make_int_constant(0);
  }

  SdsTypeHeader temporary_type;
  SdsExpression *temporary;
  copy_words8((unsigned int *)&temporary_type, (const unsigned int *)&referent_type);
  clear_qualifiers(&temporary_type, 64, 1);
  if ( declaration_initializer && initializer_symbol->record_class != SDS_SYMBOL_FRAME_OBJECT )
  {
    SdsSymbol *temporary_symbol;
    ccm_create_internal_symbol((unsigned int *)&temporary_symbol, temporary_reference_name, 8, 0);
    temporary_symbol->flags |= 9;
    copy_words8((unsigned int *)&temporary_symbol->type_header, (const unsigned int *)&temporary_type);
    *nominal_record_label_slot(temporary_symbol) = ccm_new_internal_name_id();
    initializer_aggregate = temporary_symbol;
    temporary = (SdsExpression *)make_symbol_value((int)temporary_symbol, (int)&temporary_type, 0);
  }
  else
  {
    if ( declaration_initializer || !is_struct_or_union_type(&temporary_type) )
      temporary = (SdsExpression *)make_temporary(&temporary_type);
    else
    {
      SdsSymbol *temporary_symbol = cxx_make_object_temporary(&temporary_type);
      temporary = make_indirection(make_variable_node((int)temporary_symbol));
    }
    if ( declaration_initializer && cxx_type_needs_destruction(&temporary_type) )
    {
      SdsExpression *symbol_expression = (SdsExpression *)temporary->value_or_left;
      cxx_queue_declared_object_destructor((SdsSymbol *)symbol_expression->value_or_left, 4);
    }
  }

  initializer = backend_convert_expression_type(initializer, &temporary_type);
  if ( cxx_is_class_temporary(initializer) || cxx_passes_class_copy(&temporary_type) )
    initializer = cxx_copy_construct(make_address_of_function((int)temporary), initializer);
  else
  {
    SdsExpression *converted = backend_convert_expression_type(initializer, &temporary_type);
    initializer = make_assignment(EXPR_ASSIGN, (unsigned char *)temporary, converted);
  }
  if ( !initializer_aggregate )
  {
    unsigned short *copy = copy_expression_tree((unsigned int *)temporary);
    SdsExpression *address = make_address_of_function((int)copy);
    return (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)initializer, (unsigned char *)address);
  }
  if ( initializer_not_file_scope )
  {
    initializer_has_code = 1;
    append_symbol_to_block_list((SdsSymbol *)initializer, &initializer_pending_count);
  }
  else
    append_symbol_to_block_list((SdsSymbol *)initializer, &cxx_static_constructor_list);
  if ( cxx_type_needs_destruction(&temporary_type) )
    cxx_queue_declared_object_destructor(initializer_aggregate, initializer_not_file_scope == 0 ? 1 : 4);
  return make_address_of_function((int)backend_copy_expression_node(temporary));
}
