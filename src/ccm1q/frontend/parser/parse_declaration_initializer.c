#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "ir_data_actions.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int initializer_symbol;
extern int initializer_offset;
extern int initializer_not_file_scope;
extern int initializer_has_code;
extern int initializer_pending_count;
extern int initializer_aggregate;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern int next_token();
extern int cxx_constructor_initializer;
extern int unget_token();
extern int __cdecl expect_token(int);
extern int peek_token();
extern int __cdecl layout_initializer_type(SdsTypeHeader *type_header);
extern void finish_initializer();
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern unsigned int __cdecl cxx_reference_to_pointer_type(SdsTypeHeader *, int);
extern SdsExpression *__cdecl parse_postfix_value(int);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_use_initializer_with_a[];
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char anonymous_name_a[4];
extern int ccm_new_internal_name_id();
extern int initializer_space_kind;
extern unsigned char *__cdecl gensym(unsigned int);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern SdsTypeHeader *__cdecl add_type_qualifier(SdsTypeHeader *type_header, char, int);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern int cxx_begin_full_expression(void);
extern int *__cdecl new_scoped_symbol(int *, char *Source, char);
extern char anonymous_name_b[4];
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl make_tagged_type(int, int);
extern short push_new_scope();
extern int __cdecl add_member_symbol(SdsSymbol *, SdsTypeHeader *, int);
extern void advance_scope_stack();
extern char anonymous_name_c[4];
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl parse_nested(int, int);
extern unsigned int __cdecl place_new_label(int);
extern int home_frames_off;
extern SdsExpression *__cdecl cxx_initialize_reference(SdsTypeHeader *, SdsExpression *, int);
extern int const_assignment_allowed;
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern int __cdecl check_const_assignments(int);
extern SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **, int);
extern int cxx_temporaries_pending;
extern void __cdecl add_or_note_expression(int);
extern int __cdecl cxx_record_const_value(SdsTypeHeader *, unsigned int);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern unsigned int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *);
extern void __cdecl cxx_construct_object(SdsTypeHeader *object_type, int parenthesized);
int __cdecl parse_declaration_initializer(int declared_symbol, int scope_kind, int initializer_flags);

int __cdecl parse_declaration_initializer(int declared_symbol, int scope_kind, int initializer_flags)
{
  SdsExpression *reference_variable;
  int constant_alignment;
  int struct_bytes;
  SdsExpression *target_address;
  SdsExpression *target_pointer;
  SdsExpression *value_address;
  SdsExpression *value_pointer;
  SdsExpression *initializing_assignment;
  char *constant_label_text;
  SdsTypeHeader struct_type;
  SdsTypeHeader constant_type;
  int in_braces;
  SdsTypeHeader *initializer_value;
  int constant_symbol_slot;
  int initialized_target;
  unsigned int *constant_symbol;
  unsigned int constant_label_id;
  int parenthesized;
  int base_code;
  int first_token;
  int member_slot;
  SdsTypeHeader type_header;
  int symbol_view;

  initializer_symbol = declared_symbol;
  initializer_offset = 0;
  initializer_not_file_scope = scope_kind != 1;
  initializer_has_code = 0;
  initializer_pending_count = 0;
  initializer_aggregate = 0;
  symbol_view = declared_symbol;
  copy_words8(&type_header, (unsigned int *)(declared_symbol + 24));
  base_code = type_base_code(&type_header);
  if ( *(unsigned char *)(declared_symbol + 20) == 8 )
  {
    if ( cxx_constructor_initializer )
      first_token = TOKEN_LEFT_PAREN;
    else
      first_token = next_token();
    if ( first_token == TOKEN_ASSIGN && (base_code == 768 || base_code == 10) && peek_token() != TOKEN_LEFT_BRACE )
    {
      if ( next_token() == TOKEN_STRING_LITERAL && base_code == 768 && (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR )
      {
        unget_token();
      }
      else
      {
        unget_token();
        if ( !compiler_options.dialect || base_code != 10 )
          expect_token(TOKEN_LEFT_BRACE);
      }
    }
    if ( layout_initializer_type(&type_header) )
      copy_words8((unsigned int *)(declared_symbol + 24), &type_header);
    if ( first_token == TOKEN_LEFT_PAREN )
      expect_token(TOKEN_RIGHT_PAREN);
    finish_initializer();
    return initializer_not_file_scope && initializer_has_code;
  }
  parenthesized = cxx_constructor_initializer;
  cxx_constructor_initializer = 0;
  initializer_has_code = 1;
  if ( derivation_has_kind8(&type_header) )
  {
    reference_variable = make_variable_node(declared_symbol);
    initialized_target = (int)make_indirection(reference_variable);
    cxx_reference_to_pointer_type(&type_header, initialized_target);
  }
  else
  {
    initialized_target = (int)parse_postfix_value(21);
  }
  if ( !parenthesized )
    expect_token(TOKEN_ASSIGN);
  if ( !compiler_options.dialect || !cxx_is_array_of_constructed_type(&type_header) && !cxx_is_constructed_aggregate(&type_header) )
  {
    if ( base_code == 768 || base_code == 10 && peek_token() == TOKEN_LEFT_BRACE )
    {
      if ( parenthesized )
        ccm_raw_template_message(str_cannot_use_initializer_with_a);
      constant_symbol = (unsigned int *)*ccm_create_internal_symbol(&constant_symbol_slot, anonymous_name_a, 8, 0);
      constant_symbol[2] |= 8u;
      constant_label_id = ccm_new_internal_name_id();
      constant_symbol[3] = constant_label_id;
      copy_words8(constant_symbol + 6, &type_header);
      initializer_space_kind = 4;
      constant_label_text = gensym(constant_label_id);
      constant_alignment = type_alignment(&type_header);
      add_data_label(initializer_space_kind, constant_alignment, constant_label_text);
      initializer_symbol = constant_symbol_slot;
      if ( layout_initializer_type(&type_header) )
        copy_words8((unsigned int *)(declared_symbol + 24), &type_header);
      copy_words8(&constant_type, &type_header);
      if ( initializer_space_kind == 4 )
        add_type_qualifier(&constant_type, 64, 1);
      initializer_value = (SdsTypeHeader *)make_symbol_value((SdsDerivationEntry *)constant_symbol_slot, &constant_type, 0);
      if ( compiler_options.dialect )
        cxx_begin_full_expression();
      if ( base_code == 768 )
      {
        symbol_view = *new_scoped_symbol(&declared_symbol, anonymous_name_b, SDS_SYMBOL_STRUCT_TAG);
        struct_bytes = backend_type_size_bytes(&type_header);
        *(unsigned int *)(symbol_view + 4) = struct_bytes;
        *(unsigned int *)(symbol_view + 8) |= 0x88u;
        make_tagged_type((int)&struct_type, declared_symbol);
        push_new_scope();
        member_slot = add_member_symbol((SdsSymbol *)declared_symbol, &type_header, 0);
        symbol_view = member_slot;
        *(unsigned int *)(member_slot + 4) = 0;
        *(unsigned int *)(symbol_view + 8) |= 8u;
        advance_scope_stack();
        symbol_view = *ccm_create_internal_symbol(&member_slot, anonymous_name_c, SDS_SYMBOL_STRUCT_END, 0);
        *(unsigned int *)(symbol_view + 4) = 0;
        *(unsigned int *)(symbol_view + 8) |= 8u;
        make_pointer_type(&struct_type, &type_header);
        target_address = make_address_of_function(initialized_target);
        target_pointer = backend_convert_expression_type(target_address, &type_header);
        initialized_target = (int)make_indirection(target_pointer);
        value_address = make_address_of_function((int)initializer_value);
        value_pointer = backend_convert_expression_type(value_address, &type_header);
        initializer_value = (SdsTypeHeader *)make_indirection(value_pointer);
      }
    }
    else
    {
      in_braces = 0;
      if ( peek_token() == TOKEN_LEFT_BRACE )
      {
        in_braces = 1;
        expect_token(TOKEN_LEFT_BRACE);
      }
      if ( compiler_options.dialect )
        cxx_begin_full_expression();
      initializer_value = (SdsTypeHeader *)parse_nested(2, 4);
      if ( in_braces )
      {
        if ( compiler_options.dialect && next_token() != TOKEN_COMMA )
          unget_token();
        expect_token(TOKEN_RIGHT_BRACE);
      }
    }
    if ( parenthesized )
      expect_token(TOKEN_RIGHT_PAREN);
    if ( !home_frames_off && !initializer_flags )
      place_new_label(32);
    finish_initializer();
    if ( derivation_has_kind8(&type_header) )
      initializer_value = (SdsTypeHeader *)cxx_initialize_reference(&type_header, (SdsExpression *)initializer_value, -1);
    if ( ccm_qualifier_test(&type_header, 0x40u, 1u) )
      const_assignment_allowed = 1;
    initializing_assignment = make_assignment(EXPR_ASSIGN, (SdsExpression *)initialized_target, (SdsExpression *)initializer_value);
    initialized_target = check_const_assignments((int)initializing_assignment);
    if ( compiler_options.dialect && cxx_temporaries_pending )
      cxx_destroy_temporaries((SdsExpression **)&initialized_target, 0);
    add_or_note_expression(initialized_target);
    const_assignment_allowed = 0;
    *(unsigned int *)(declared_symbol + 8) |= 2u;
    if ( compiler_options.dialect
      && ccm_qualifier_test(&type_header, 0x40u, 1u)
      && ccm_header_is_integer(&type_header)
      && CCM1Q_LOW_U8(initializer_value[1].derivation_index) == 8
      && ccm_header_is_integer(initializer_value) )
    {
      cxx_record_const_value(&type_header, (unsigned int)initializer_value[3].derivation_table);
    }
    return initializer_not_file_scope && initializer_has_code;
  }
  cxx_construct_object(&type_header, parenthesized);
  if ( parenthesized )
    expect_token(TOKEN_RIGHT_PAREN);
  finish_initializer();
  return 1;
}
