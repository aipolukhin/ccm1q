#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "cxx_parse_state.h"
extern int identifier_pending;
extern int next_token(void);
extern char identifier_text;
extern int cxx_lookup_pending;
extern int cxx_scope_qualifier;
extern int name_lookup_cache[];
extern int copy_token_name(void);
extern int cxx_type_name_follows(void);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_type_definition_not_allowed_in_t[];
extern unsigned int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, char *, char *, unsigned int);
extern char str_storage_class_invalid_in_type_na[];
extern unsigned int __cdecl parse_comma_expression(int, unsigned char *);
extern unsigned int __cdecl expect_token(int);
extern int __cdecl cxx_call_operator(SdsExpression **, unsigned char *);
extern unsigned int __cdecl apply_pending_indirection(SdsTypeHeader *, unsigned char *);
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern char str_expected_function_to_left_of_par[];
extern int __cdecl unget_token(void);
extern int __cdecl make_int_constant(int);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int cxx_call_object;
extern int __cdecl make_indirection(unsigned char *);
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern int cxx_call_object_flags;
extern int cxx_explicit_scope;
extern unsigned int __cdecl parse_expression(int);
extern SdsExpression *__cdecl cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
extern SdsExpression *__cdecl cxx_resolve_call(SdsTypeHeader *function_type, SdsExpression *arguments, SdsExpression *leading_argument);
extern int diagnostic_function_symbol;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
extern void __cdecl cxx_after_call(SdsExpression **);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern int frame_object_bytes;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl header_is_void(unsigned char *);
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern int __cdecl cxx_resolve_binary_operator(int, SdsExpression **, unsigned char *, SdsExpression **);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern unsigned int __cdecl make_address_of_function(int);
extern int __cdecl cxx_resolve_unary_operator(int, SdsExpression **, unsigned char *, int);
extern void __cdecl cxx_report_bad_member_access(SdsTypeHeader *);
extern char str_structure_pointer_should_precede[];
extern char str_structure_should_precede_member[];
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern char str_need_member_after_or[];
extern SdsSymbol *__cdecl cxx_find_member(int, SdsTypeHeader *, SdsTypeHeader **, int *);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern unsigned int __cdecl find_member_record(SdsSymbol *cursor);
extern SdsExpression * __cdecl cxx_member_fallback(SdsExpression *);
extern unsigned int __cdecl describe_type_text(SdsTypeHeader *);
extern int __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_has_no_member[];
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *, int);
extern char str_type_name_invalid_in_expression[];
extern int __cdecl cxx_type_name_expression(SdsExpression **result, int token, SdsSymbol *type_name, int parser_flags);
extern unsigned int __cdecl cxx_reference_to_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void *__cdecl cxx_push_class_scope(void *, SdsSymbol *);
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_find_internal_symbol(char);
extern int cxx_name_context;
extern unsigned int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int, unsigned int);
extern int __cdecl make_register_node(int, unsigned int *);
extern int __cdecl make_typed_constant(int, unsigned int *);
extern unsigned int int_type_header[2];
extern void __cdecl normalize_constant(SdsExpression *node);
extern unsigned int __cdecl make_variable_node(int);
extern int cxx_class_depth;
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern SdsExpression *__cdecl cxx_static_member_value(SdsSymbol *member);
extern int __cdecl ccm_template_diagnostic(char *Format, int);
extern char str_primary[];
extern unsigned int __cdecl make_symbol_reference(int, SdsTypeHeader *type_header, int);
extern int __cdecl report_error_with_text(char *Format, int);
extern char *symbol_use_limit_message;
extern int symbol_use_limit_active;
extern short symbol_use_limit_position;
extern SdsExpression *__cdecl cxx_anonymous_union_member_expression(const SdsSymbol *);
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_primary_3[];
extern int __cdecl cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);
extern SdsExpression *__cdecl cxx_adjust_member_object(SdsExpression *, unsigned int *, SdsSymbol *, SdsSymbol *);
extern unsigned int __cdecl add_type_qualifier(SdsTypeHeader *type_header, char, int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern unsigned int __cdecl make_member_offset_constant(int, SdsTypeHeader *source);
extern unsigned int __cdecl make_increment(int, unsigned int, int);
extern unsigned int __cdecl parse_declared_type(SdsTypeHeader *, SdsTypeHeader *, int);
extern unsigned int __cdecl parse_unary_value(int);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsSymbol *__cdecl cxx_lookup_name(int, int, SdsClassLookupState *, SdsTypeHeader **, int *);
extern SdsSymbol *__cdecl cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags);
extern void *__cdecl cxx_record_pending_name(SdsNameListBlock **);
extern int cxx_pending_names;
extern int cxx_pending_names_count;
extern int __cdecl cxx_validate_implicit_member_object(SdsSymbol *);
extern char str_not_followed_by_identifier[];
extern int implicit_function_derivations(void);
extern char str_undeclared_symbol[];
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int scope_stack_top;
extern int __cdecl ccm_install_internal_symbol(int, int);
extern int current_block_scope;
extern int peek_token(void);
extern int char_kind_code;
extern int ccm_new_internal_name_id();
extern unsigned int __cdecl new_valued_label_symbol(int, char);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern unsigned int __cdecl emit_string_data(int, int, int, unsigned int);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *, int);
extern int __cdecl set_derivation(int, int, int, int);
extern int statement_kinds_seen;
extern short char_type_width;
extern void begin_char_constant(void);
extern unsigned int __cdecl next_char_constant_char(char *);
extern int __cdecl fits_unsigned(int, int);
extern char str_invalid_character_value[];
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int copy_number_token_text(void);
extern char identifier_text_second;
extern unsigned int __cdecl convert_decimal_double(SdsDerivationEntry **, char **, int);
extern char str_constant_invalid_or_overflow[];
extern int __cdecl double_is_infinite(const unsigned int *);
extern int __cdecl double_is_denormal(const unsigned int *);
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern unsigned int __cdecl ascii_lower(unsigned int);
extern char ccm_digit_values[256];
extern int __cdecl fits_signed(int, int);
extern short int_type_width;
extern short ccm_type_widths[];
extern char str_this_illegal_outside_nonstatic[];
extern int __cdecl report_syntax_error(char *Source);
extern char str_invalid_expression[];
SdsTypeHeader *__cdecl parse_postfix_expression(int parse_flags, unsigned char *pending_indirection, int after_scope_operator);

SdsTypeHeader *__cdecl parse_postfix_expression(int parse_flags, unsigned char *pending_indirection, int after_scope_operator)
{
  unsigned int cxx_class_descriptor;
  unsigned char *this_object_node;
  SdsExpression *cast_operand;
  int string_label_id;
  int string_alignment;
  int increment_operand;
  int decrement_operand;
  SdsExpression *subscript_base;
  SdsExpression *subscript_sum;
  SdsTypeHeader *cxx_address_operand;
  int address_operand;
  unsigned char *arrow_operand;
  SdsTypeDescriptor *member_struct_descriptor;
  int type_description;
  SdsTypeDescriptor *cxx_member_descriptor;
  SdsExpression *offset_constant;
  SdsExpression *member_sum;
  unsigned char *call_operand;
  unsigned char *argument_list;
  int call_result_class;
  int string_label_number;
  SdsExpression *subscript_index;
  SdsTypeHeader *cxx_member_scope;
  SdsTypeHeader char_constant_type;
  SdsTypeHeader target_type;
  int char_count;
  int char_value;
  int char_bits;
  char *number_end;
  int shadowing_symbol;
  int string_data_label;
  SdsTypeHeader *cxx_scope_symbol;
  char type_storage_flag_2[4];
  char char_constant_end[4];
  SdsTypeHeader *cxx_descriptor;
  int cxx_scope_flags;
  int cxx_call_flags;
  SdsTypeHeader *source;
  unsigned char cxx_saved_lookup[68];
  int token;
  int (__cdecl *fits_test)(int, int);
  int cxx_overload_symbol;
  int inner_flags;
  int is_hex_constant;
  SdsTypeHeader destination;
  SdsTypeHeader *type_header;
  SdsTypeHeader member_type;
  int requires_nonregister_path;
  int suffix_char;
  int symbol_record;
  SdsExpression *second;
  int constant_kind;
  int digit_value;
  int found_symbol;
  int member_offset;
  int cxx_call_scope_explicit;
  char *text_cursor;
  char type_storage_flag_1[4];
  SdsTypeHeader *call_object_value;

  *pending_indirection = 0;
  if ( (parse_flags & 1) != 0 )
  {
    identifier_pending = 0;
    if ( identifier_text )
      token = TOKEN_IDENTIFIER;
    else
      token = next_token();
  }
  else
  {
    cxx_lookup_pending = 0;
    cxx_scope_qualifier = 0;
    CCM1Q_LOW_U16(name_lookup_cache[0]) = -1;
    if ( after_scope_operator )
    {
      token = TOKEN_SCOPE;
    }
    else
    {
      token = next_token();
      if ( token == TOKEN_IDENTIFIER )
        copy_token_name();
    }
  }
  inner_flags = parse_flags & 4;
  cxx_overload_symbol = 0;
  switch ( token )
  {
    case TOKEN_LEFT_PAREN:
      if ( compiler_options.dialect && !cxx_type_name_follows() )
        goto parse_parenthesized_expression;
      if ( parse_type_specifiers(&destination, type_storage_flag_1, type_storage_flag_2, 0) && compiler_options.dialect )
        ccm_raw_template_message(str_type_definition_not_allowed_in_t);
      if ( type_storage_flag_1[0] || type_storage_flag_2[0] )
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);
      if ( !destination.kind_qualifiers )
      {
parse_parenthesized_expression:
        if ( identifier_pending )
          source = (SdsTypeHeader *)parse_comma_expression(inner_flags | 1, pending_indirection);
        else
          source = (SdsTypeHeader *)parse_comma_expression(inner_flags, pending_indirection);
        expect_token(TOKEN_RIGHT_PAREN);
        type_header = source;
        if ( CCM1Q_LOW_U8(source[1].derivation_index) == 72 || CCM1Q_LOW_U8(type_header[1].derivation_index) == 74 )
          type_header[4].derivation_table = (SdsDerivationEntry *)1;
parse_postfix_suffixes:
        if ( (parse_flags & 0x10) != 0 )
          return source;
        call_object_value = 0;
        cxx_call_flags = 0;
        cxx_call_scope_explicit = 0;
        while ( 1 )
        {
          token = next_token();
          switch ( token )
          {
            case TOKEN_LEFT_PAREN:
              if ( compiler_options.dialect && cxx_call_operator((SdsExpression **)&source, pending_indirection) )
                goto clear_overloaded_call_symbol;
              call_operand = (unsigned char *)apply_pending_indirection(source, pending_indirection);
              source = (SdsTypeHeader *)decay_operand(call_operand);
              type_header = source;
              if ( !header_is_pointer(source) && !derivation_has_kind16(type_header)
                || (ccm_header_base_step(type_header, &destination), !header_is_function(&destination)) )
              {
                ccm_raw_template_message(str_expected_function_to_left_of_par);
                unget_token();
                return (SdsTypeHeader *)make_int_constant(0);
              }
              if ( CCM1Q_LOW_U8(type_header[1].derivation_index) == 12 || CCM1Q_LOW_U8(type_header[1].derivation_index) == 13 )
                found_symbol = (int)type_header[3].derivation_table;
              else
                found_symbol = 0;
              if ( compiler_options.dialect && !found_symbol && derivation_has_kind16(type_header) )
              {
                make_pointer_type(&destination, source);
                call_object_value = (SdsTypeHeader *)cxx_call_object;
                cxx_call_flags = 0;
                cxx_call_scope_explicit = 0;
              }
              source = (SdsTypeHeader *)make_indirection(source);
              if ( compiler_options.dialect )
              {
                if ( found_symbol )
                {
                  cxx_copy_lookup_state((void *)(cxx_saved_lookup), (const void *)(name_lookup_cache));
                  if ( cxx_explicit_scope )
                  {
                    if ( !cxx_call_scope_explicit )
                    {
                      call_object_value = (SdsTypeHeader *)cxx_call_object;
                      cxx_call_flags = cxx_call_object_flags;
                      cxx_call_scope_explicit = 1;
                    }
                  }
                }
              }
              if ( next_token() == TOKEN_RIGHT_PAREN )
              {
                second = 0;
              }
              else
              {
                unget_token();
                argument_list = (unsigned char *)parse_expression(inner_flags | 2);
                second = (SdsExpression *)decay_operand(argument_list);
                expect_token(TOKEN_RIGHT_PAREN);
              }
              if ( compiler_options.dialect )
              {
                if ( found_symbol )
                {
                  if ( !call_object_value )
                    cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_saved_lookup));
                  if ( *(unsigned char *)(found_symbol + 20) != 98 && cxx_overload_symbol )
                    found_symbol = cxx_overload_symbol;
                  second = (SdsExpression *)cxx_resolve_member_call((SdsSymbol **)&found_symbol, source, second, (SdsExpression *)call_object_value, (SdsSymbol *)cxx_call_flags, cxx_call_scope_explicit != 0);
                }
                else
                {
                  second = (SdsExpression *)cxx_resolve_call(source, second, (SdsExpression *)call_object_value);
                }
              }
              diagnostic_function_symbol = found_symbol;
              source = (SdsTypeHeader *)bcall(second, (SdsExpression *)source);
              if ( compiler_options.dialect )
                cxx_after_call((SdsExpression **)&source);
              if ( !header_is_void(source) )
              {
                call_result_class = backend_type_class(source);
                backend_select_result_rule(call_result_class, &requires_nonregister_path);
                if ( requires_nonregister_path )
                  frame_object_bytes += backend_type_size_bytes(source);
              }
              cxx_call_object = 0;
              cxx_call_object_flags = 0;
clear_overloaded_call_symbol:
              cxx_overload_symbol = 0;
              break;
            case TOKEN_LEFT_BRACKET:
              *(unsigned short *)&source[1].kind_qualifiers &= ~0x100u;
              second = (SdsExpression *)parse_expression(inner_flags);
              if ( !compiler_options.dialect || !cxx_resolve_binary_operator(token, (SdsExpression **)&source, pending_indirection, &second) )
              {
                subscript_index = second;
                subscript_base = (SdsExpression *)apply_pending_indirection(source, pending_indirection);
                subscript_sum = make_addition_expression(subscript_base, subscript_index);
                source = (SdsTypeHeader *)make_indirection(subscript_sum);
              }
              expect_token(TOKEN_RIGHT_BRACKET);
              goto clear_overloaded_call_symbol;
            case TOKEN_DOT:
              if ( compiler_options.dialect )
              {
                cxx_address_operand = (SdsTypeHeader *)apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeader *)cxx_member_address((SdsExpression *)cxx_address_operand);
              }
              else
              {
                address_operand = apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeader *)make_address_of_function(address_operand);
              }
              goto check_callable_type;
            case TOKEN_ARROW:
              *(unsigned short *)&source[1].kind_qualifiers &= ~0x100u;
              if ( compiler_options.dialect )
              {
                while ( cxx_resolve_unary_operator(token, (SdsExpression **)&source, pending_indirection, 0) )
                  ;
              }
              arrow_operand = (unsigned char *)apply_pending_indirection(source, pending_indirection);
              source = (SdsTypeHeader *)decay_operand(arrow_operand);
check_callable_type:
              type_header = source;
              if ( !header_is_pointer(source)
                || derivation_kind_at(type_header, 1)
                || (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_STRUCT && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_UNION )
              {
                if ( compiler_options.dialect && token == TOKEN_ARROW && header_is_pointer(type_header) )
                {
                  cxx_report_bad_member_access(source);
                  source = (SdsTypeHeader *)make_int_constant(0);
                }
                else
                {
                  ccm_raw_template_message(&str_structure_pointer_should_precede[(str_structure_should_precede_member - str_structure_pointer_should_precede) & ((token == TOKEN_ARROW) - 1)]);
                  if ( next_token() == TOKEN_IDENTIFIER )
                    copy_token_name();
                  else
                    unget_token();
                  source = (SdsTypeHeader *)make_int_constant(0);
                }
                goto clear_overloaded_call_symbol;
              }
              token = next_token();
              if ( token != TOKEN_IDENTIFIER && (!compiler_options.dialect || token != TOKEN_KEYWORD_OPERATOR && token != TOKEN_TILDE) )
              {
                ccm_raw_template_message(str_need_member_after_or);
                unget_token();
                source = (SdsTypeHeader *)make_int_constant(0);
                goto clear_overloaded_call_symbol;
              }
              if ( token == TOKEN_IDENTIFIER )
                copy_token_name();
              ccm_header_base_step(type_header, &destination);
              if ( compiler_options.dialect )
              {
                found_symbol = (int)cxx_find_member(token, &destination, &cxx_scope_symbol, &cxx_scope_flags);
              }
              else
              {
                member_struct_descriptor = complete_struct_descriptor(&destination);
                found_symbol = find_member_record((SdsSymbol *)member_struct_descriptor);
              }
              if ( !found_symbol )
              {
                if ( compiler_options.dialect && cxx_lookup_pending )
                {
                  source = (SdsTypeHeader *)cxx_member_fallback((SdsExpression *)source);
                }
                else
                {
                  type_description = describe_type_text(&destination);
                  report_error_with_two_texts(str_has_no_member, type_description, (int)&identifier_text);
                  source = (SdsTypeHeader *)make_int_constant(0);
                }
                goto clear_overloaded_call_symbol;
              }
              if ( listing_open )
                listing_note_label(&identifier_text, 0);
              if ( !compiler_options.dialect )
                goto set_implicit_call_object;
              cxx_check_member_access((SdsSymbol *)found_symbol, cxx_explicit_scope, (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])], (SdsTypeHeader *)cxx_scope_symbol, cxx_scope_flags, source, 0);
              symbol_record = found_symbol;
              if ( *(unsigned char *)(found_symbol + 20) == 99
                || *(unsigned char *)(symbol_record + 20) == 116
                || *(unsigned char *)(symbol_record + 20) == 118
                || *(unsigned char *)(symbol_record + 20) == 120 )
              {
parse_type_name_record:
                if ( !compiler_options.dialect || !cxx_type_name_expression((SdsExpression **)&source, 57, (SdsSymbol *)found_symbol, inner_flags) )
                {
                  ccm_raw_template_message(str_type_name_invalid_in_expression);
                  source = (SdsTypeHeader *)make_int_constant(0);
                }
finish_primary_expression:
                if ( compiler_options.dialect )
                {
                  if ( *pending_indirection )
                  {
                    ccm_header_base_step(source, &destination);
                    if ( derivation_has_kind8(&destination) )
                    {
                      source = (SdsTypeHeader *)make_indirection(source);
                      type_header = source;
                      cxx_reference_to_pointer_type(source, source);
                    }
                  }
                }
                goto parse_postfix_suffixes;
              }
              if ( (*(unsigned char *)(symbol_record + 9) & 4) != 0 )
                goto build_typed_constant;
              if ( (*(unsigned char *)(symbol_record + 11) & 2) != 0 && !header_is_function((SdsTypeHeader *)(symbol_record + 24)) )
              {
                CCM1Q_LOW_U16(name_lookup_cache[0]) = 0;
                if ( cxx_scope_symbol )
                  cxx_descriptor = (SdsTypeHeader *)ccm_function_descriptor(cxx_scope_symbol + 3);
                else
                  cxx_descriptor = (SdsTypeHeader *)struct_descriptor(&destination);
                cxx_push_class_scope(name_lookup_cache, (SdsSymbol *)cxx_descriptor);
lookup_qualified_identifier:
                cxx_prefix_scope_to_identifier((const SdsClassLookupState *)name_lookup_cache);
                copy_words8(&destination, (unsigned int *)(found_symbol + 24));
                found_symbol = ccm_find_internal_symbol(*(unsigned short *)(cxx_name_context + 16) == 0 ? 0 : 4);
                if ( !found_symbol || *(unsigned char *)(found_symbol + 20) != 103 )
                {
                  if ( found_symbol )
                    copy_words8(&destination, (unsigned int *)(found_symbol + 24));
                  found_symbol = declare_implicit_symbol(&destination, parse_flags & 4, 1);
                }
dispatch_identifier_use:
                symbol_record = found_symbol;
                switch ( *(unsigned char *)(found_symbol + 20) )
                {
                  case 1:
                  case 8:
                  case 0x10:
                    goto select_function_or_union_reference;
                  case 0x60:
                    goto check_symbol_scope_limit;
                  case 0x61:
                    symbol_record = found_symbol;
                    *(unsigned int *)(found_symbol + 8) |= 2u;
                    source = (SdsTypeHeader *)make_register_node(*(unsigned int *)(symbol_record + 4), (unsigned int *)(symbol_record + 24));
                    goto finish_primary_expression;
                  case 0x62:
                    if ( !compiler_options.dialect || (*(unsigned char *)(symbol_record + 9) & 4) != 0 )
                    {
                      if ( compiler_options.dialect && CCM1Q_LOW_U16(name_lookup_cache[0]) )
                      {
                        cxx_check_member_access(
                          (SdsSymbol *)found_symbol,
                          cxx_explicit_scope,
                          (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])],
                          (SdsTypeHeader *)cxx_scope_symbol,
                          cxx_scope_flags,
                          0,
                          0);
                        symbol_record = found_symbol;
                      }
build_typed_constant:
                      copy_words8(&destination, (unsigned int *)(symbol_record + 24));
                      source = (SdsTypeHeader *)make_typed_constant(*(unsigned int *)(symbol_record + 4), int_type_header);
                      type_header = source;
                      if ( compiler_options.dialect )
                      {
                        copy_words8(type_header, &destination);
                      }
                      else
                      {
                        type_header->kind_qualifiers = CCM1Q_TYPE_KIND_INT;
                        type_header->derivation_count = 0;
                      }
                      normalize_constant((SdsExpression *)type_header);
                      goto finish_primary_expression;
                    }
                    if ( !cxx_explicit_scope
                      && (short)cxx_class_depth == CCM1Q_LOW_I16(name_lookup_cache[0])
                      && (cxx_descriptor = (SdsTypeHeader *)cxx_this_symbol()) != 0 )
                    {
                      ccm_header_base_step(cxx_descriptor + 3, &destination);
                      this_object_node = (unsigned char *)make_variable_node(cxx_descriptor);
                      source = (SdsTypeHeader *)make_indirection(this_object_node);
                    }
                    else
                    {
                      source = 0;
                    }
                    cxx_check_member_access(
                      (SdsSymbol *)found_symbol,
                      cxx_explicit_scope,
                      (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])],
                      (SdsTypeHeader *)cxx_scope_symbol,
                      cxx_scope_flags,
                      source,
                      1);
                    if ( cxx_explicit_scope )
                    {
                      source = (SdsTypeHeader *)cxx_static_member_value((SdsSymbol *)found_symbol);
                      goto finish_primary_expression;
                    }
                    break;
                  case 0x63:
                  case 0x74:
                  case 0x76:
                  case 0x78:
                    goto parse_type_name_record;
                  case 0x64:
                    cxx_overload_symbol = found_symbol;
                    found_symbol = ccm_find_internal_symbol(16);
                    if ( !found_symbol )
                      ccm_template_diagnostic(str_primary, (int)&identifier_text);
                    symbol_record = found_symbol;
select_function_or_union_reference:
                    if ( !compiler_options.dialect || (*(unsigned char *)(symbol_record + 9) & 0x20) == 0 )
                      goto build_symbol_reference;
                    goto build_anonymous_union_reference;
                  case 0x67:
                    if ( (*(unsigned char *)(symbol_record + 8) & 1) != 0 )
                    {
build_symbol_reference:
                      copy_words8(&destination, (unsigned int *)(symbol_record + 24));
                      source = (SdsTypeHeader *)make_symbol_reference(found_symbol, &destination, 0);
                      *pending_indirection = 1;
                    }
                    else
                    {
check_symbol_scope_limit:
                      if ( symbol_use_limit_active && *(unsigned short *)(symbol_record + 16) < (int)(unsigned short)symbol_use_limit_position )
                        report_error_with_text(symbol_use_limit_message, (int)&identifier_text);
                      if ( compiler_options.dialect && (*(unsigned char *)(symbol_record + 9) & 0x20) != 0 )
                      {
build_anonymous_union_reference:
                        source = (SdsTypeHeader *)cxx_anonymous_union_member_expression((SdsSymbol *)found_symbol);
                      }
                      else
                      {
                        *(unsigned int *)(found_symbol + 8) |= 2u;
                        source = (SdsTypeHeader *)make_variable_node(found_symbol);
                        *pending_indirection = 1;
                      }
                    }
                    goto finish_primary_expression;
                  default:
                    ccm1q_table_failure(str_primary_3, *(char *)(symbol_record + 20));
                    goto finish_primary_expression;
                }
              }
set_implicit_call_object:
              if ( compiler_options.dialect && header_is_function((SdsTypeHeader *)(found_symbol + 24)) )
              {
                call_object_value = source;
                cxx_call_flags = (int)cxx_scope_symbol;
                cxx_call_scope_explicit = cxx_explicit_scope;
                if ( cxx_scope_symbol )
                {
                  cxx_descriptor = (SdsTypeHeader *)ccm_function_descriptor(cxx_scope_symbol + 3);
                }
                else if ( source )
                {
                  cxx_descriptor = (SdsTypeHeader *)struct_descriptor(&destination);
                }
                else
                {
                  cxx_descriptor = (SdsTypeHeader *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])];
                }
                copy_words8(&destination, (unsigned int *)(found_symbol + 24));
                source = (SdsTypeHeader *)make_symbol_reference(found_symbol, &destination, 0);
                cxx_bind_member_function(source, &destination, (SdsSymbol *)cxx_descriptor);
                ccm_header_base_step(&destination, source);
                source = (SdsTypeHeader *)make_indirection(source);
              }
              else
              {
                call_object_value = 0;
                cxx_call_flags = 0;
                cxx_call_scope_explicit = 0;
                member_offset = *(unsigned int *)(found_symbol + 4);
                if ( compiler_options.dialect && cxx_scope_symbol )
                {
                  cxx_member_scope = cxx_scope_symbol;
                  cxx_member_descriptor = complete_struct_descriptor(&destination);
                  source = (SdsTypeHeader *)cxx_adjust_member_object((SdsExpression *)source, (unsigned int *)&member_offset, (SdsSymbol *)cxx_member_descriptor, (SdsSymbol *)cxx_member_scope);
                }
                type_header = source;
                source->kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
                type_header->derivation_count = 1;
                type_header->derivation_index = -4;
                copy_words8(&member_type, (unsigned int *)(found_symbol + 24));
                if ( ccm_qualifier_test(&destination, 0x40u, 1u) )
                  add_type_qualifier(&member_type, 64, 1);
                if ( ccm_qualifier_test(&destination, 0x80u, 2u) )
                  add_type_qualifier(&member_type, 128, 2);
                offset_constant = (SdsExpression *)make_member_offset_constant(member_offset, &member_type);
                member_sum = make_addition_expression((SdsExpression *)source, offset_constant);
                source = (SdsTypeHeader *)make_indirection(member_sum);
                if ( derivation_has_kind8(&member_type) )
                {
                  type_header = source;
                  cxx_reference_to_pointer_type(source, source);
                  source = (SdsTypeHeader *)make_indirection(source);
                }
              }
              goto clear_overloaded_call_symbol;
            case TOKEN_INCREMENT:
              if ( !compiler_options.dialect || !cxx_resolve_unary_operator(token, (SdsExpression **)&source, pending_indirection, 1) )
              {
                increment_operand = apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeader *)make_increment(increment_operand, 1, 1);
              }
              goto clear_overloaded_call_symbol;
            case TOKEN_DECREMENT:
              if ( !compiler_options.dialect || !cxx_resolve_unary_operator(token, (SdsExpression **)&source, pending_indirection, 1) )
              {
                decrement_operand = apply_pending_indirection(source, pending_indirection);
                source = (SdsTypeHeader *)make_increment(decrement_operand, 0, 1);
              }
              goto clear_overloaded_call_symbol;
            default:
              unget_token();
              return source;
          }
        }
      }
      parse_declared_type(&destination, &member_type, 2);
      expect_token(TOKEN_RIGHT_PAREN);
      cast_operand = (SdsExpression *)parse_unary_value(inner_flags);
      source = (SdsTypeHeader *)convert_for_address(cast_operand, &member_type);
      if ( !compiler_options.dialect || !derivation_has_kind8(&member_type) )
        *(unsigned short *)&source[1].kind_qualifiers |= 0x100u;
      return source;
    case TOKEN_SCOPE:
      token = next_token();
      if ( token == TOKEN_IDENTIFIER || token == TOKEN_KEYWORD_OPERATOR )
      {
        CCM1Q_LOW_U16(name_lookup_cache[0]) = -1;
        if ( token == TOKEN_IDENTIFIER )
          copy_token_name();
        found_symbol = cxx_lookup_name(token, 1, (SdsClassLookupState *)name_lookup_cache, &cxx_scope_symbol, &cxx_scope_flags);
        if ( !found_symbol )
          found_symbol = (int)cxx_undeclared_name(1, parse_flags);
record_identifier_reference:
        if ( listing_open )
          listing_note_label(&identifier_text, 0);
        if ( cxx_pending_names_count )
          cxx_record_pending_name((SdsNameListBlock **)&cxx_pending_names);
        if ( compiler_options.dialect && *(unsigned char *)(found_symbol + 20) == 98 && cxx_validate_implicit_member_object((SdsSymbol *)found_symbol) )
        {
          cxx_check_member_access((SdsSymbol *)found_symbol, cxx_explicit_scope, (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])], (SdsTypeHeader *)cxx_scope_symbol, cxx_scope_flags, 0, 0);
          if ( cxx_scope_symbol )
          {
            CCM1Q_LOW_U16(name_lookup_cache[0]) = 0;
            cxx_class_descriptor = ccm_function_descriptor(cxx_scope_symbol + 3);
            cxx_push_class_scope(name_lookup_cache, (SdsSymbol *)cxx_class_descriptor);
          }
          goto lookup_qualified_identifier;
        }
        goto dispatch_identifier_use;
      }
      unget_token();
      source = (SdsTypeHeader *)make_int_constant(0);
      ccm_raw_template_message(str_not_followed_by_identifier);
      goto parse_postfix_suffixes;
    case TOKEN_IDENTIFIER:
    case TOKEN_KEYWORD_OPERATOR:
      if ( compiler_options.dialect )
      {
        found_symbol = cxx_lookup_name(token, 0, (SdsClassLookupState *)name_lookup_cache, &cxx_scope_symbol, &cxx_scope_flags);
        if ( !found_symbol )
          found_symbol = (int)cxx_undeclared_name(1, parse_flags);
      }
      else
      {
        found_symbol = ccm_find_internal_symbol(0);
        if ( !found_symbol
          || (symbol_record = found_symbol, (*(unsigned char *)(found_symbol + 8) & 0x20) != 0)
          && *(unsigned short *)scope_stack_top != *(unsigned int *)(symbol_record + 4) )
        {
          if ( peek_token() == TOKEN_LEFT_PAREN )
          {
            destination.kind_qualifiers = 20;
            destination.derivation_count = 1;
            destination.derivation_table = (SdsDerivationEntry *)implicit_function_derivations();
            destination.derivation_index = 0;
            found_symbol = declare_implicit_symbol(&destination, parse_flags & 4, 0);
          }
          else
          {
            report_error_with_text(str_undeclared_symbol, (int)&identifier_text);
            if ( *(unsigned short *)scope_stack_top && !found_symbol )
            {
              ccm_create_internal_symbol(&found_symbol, &identifier_text, 1, 1);
              symbol_record = found_symbol;
              *(unsigned char *)(found_symbol + 24) = 4;
              *(unsigned char *)(symbol_record + 25) = 0;
              *(unsigned int *)(symbol_record + 8) |= 0x20u;
              *(unsigned short *)(symbol_record + 16) = 0;
              *(unsigned int *)(symbol_record + 4) = *(unsigned short *)scope_stack_top;
              ccm_install_internal_symbol(found_symbol, 1);
            }
            if ( !found_symbol || *(unsigned short *)scope_stack_top && (shadowing_symbol = ccm_find_internal_symbol(8)) != 0 )
              ccm_create_internal_symbol(&found_symbol, &identifier_text, *(unsigned short *)scope_stack_top == 0 ? 1 : 100, 1);
            symbol_record = found_symbol;
            *(unsigned char *)(found_symbol + 24) = 4;
            *(unsigned char *)(symbol_record + 25) = 0;
            *(unsigned int *)(symbol_record + 44) = current_block_scope;
          }
        }
      }
      goto record_identifier_reference;
    case TOKEN_STRING_LITERAL:
      destination.kind_qualifiers = char_kind_code | 0x50;
      destination.derivation_count = 0;
      string_label_id = ccm_new_internal_name_id();
      found_symbol = new_valued_label_symbol(string_label_id, 8);
      string_label_number = *(unsigned int *)(found_symbol + 12);
      string_alignment = type_alignment(&destination);
      string_data_label = emit_string_data(1, string_alignment, string_label_number, 0);
      *(unsigned int *)(found_symbol + 8) |= 9u;
      if ( (*(unsigned char *)(found_symbol + 8) & 0x40) != 0 )
        *(unsigned char *)(found_symbol + 48) = 0;
      destination.derivation_count = 1;
      destination.derivation_index = 0;
      allocate_derivation_table(&destination.derivation_table, 1);
      set_derivation((int)&destination, 0, 3, string_data_label);
      source = (SdsTypeHeader *)make_symbol_reference(found_symbol, &destination, 1);
      *pending_indirection = 1;
      statement_kinds_seen |= 0x80u;
      goto parse_postfix_suffixes;
    case TOKEN_CHARACTER_LITERAL:
      char_count = 0;
      char_bits = 8 * char_type_width;
      source = (SdsTypeHeader *)make_int_constant(0);
      type_header = source;
      begin_char_constant();
      while ( 2 )
      {
        char_value = next_char_constant_char(char_constant_end);
        if ( !char_constant_end[0] )
        {
          ++char_count;
          if ( fits_unsigned(char_value, char_bits) )
          {
            type_header[3].derivation_table = (SdsDerivationEntry *)((int)type_header[3].derivation_table << char_bits);
            type_header[3].derivation_table = (SdsDerivationEntry *)((char *)type_header[3].derivation_table
                                                                            + char_value);
            continue;
          }
          ccm_raw_template_message(str_invalid_character_value);
        }
        break;
      }
      if ( char_count == 1 )
      {
        if ( compiler_options.dialect )
        {
          type_header->kind_qualifiers = char_kind_code | 0x10;
        }
        else
        {
          copy_words8(&target_type, type_header);
          target_type.kind_qualifiers = char_kind_code;
          copy_words8(&char_constant_type, type_header);
          source = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)source, &target_type);
          source = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)source, &char_constant_type);
          type_header = source;
        }
      }
      normalize_constant((SdsExpression *)type_header);
      goto parse_postfix_suffixes;
    case TOKEN_NUMBER_TEXT:
      source = (SdsTypeHeader *)make_int_constant(0);
      type_header = source;
      copy_number_token_text();
      is_hex_constant = identifier_text == 48 && (identifier_text_second == 120 || identifier_text_second == 88);
      if ( !is_hex_constant )
      {
        for ( text_cursor = &identifier_text; *text_cursor && *text_cursor != 46 && *text_cursor != 101 && *text_cursor != 69; ++text_cursor )
          ;
        if ( *text_cursor )
        {
          number_end = &identifier_text;
          digit_value = convert_decimal_double(&type_header[3].derivation_table, &number_end, -1);
          if ( number_end == &identifier_text
            || digit_value == 1
            || digit_value == -1
            || double_is_infinite((const unsigned int *)&type_header[3].derivation_table)
            || double_is_denormal((const unsigned int *)&type_header[3].derivation_table) )
          {
            report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          }
          if ( *number_end == 102 || *number_end == 70 )
          {
            constant_kind = 6;
            ++number_end;
          }
          else if ( *number_end == 108 || *number_end == 76 )
          {
            constant_kind = 8;
            ++number_end;
          }
          else
          {
            constant_kind = 7;
          }
          if ( *number_end )
            report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          type_header->kind_qualifiers = constant_kind;
          normalize_constant((SdsExpression *)type_header);
          goto parse_postfix_suffixes;
        }
      }
      type_header->kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
      constant_kind = 4;
      for ( text_cursor = lib_strchr(&identifier_text, 0); ; *text_cursor = 0 )
      {
        suffix_char = ascii_lower(*--text_cursor);
        if ( suffix_char != 108 && suffix_char != 117 )
          break;
        if ( suffix_char == 108 )
          constant_kind = 5;
        else
          type_header->kind_qualifiers = 32;
      }
      if ( identifier_text == 48 )
      {
        fits_test = fits_unsigned;
        for ( text_cursor = &identifier_text + 2 - !is_hex_constant; ; ++text_cursor )
        {
          if ( !*text_cursor )
            goto choose_integer_constant_type;
          digit_value = (unsigned char)ccm_digit_values[(unsigned char)*text_cursor];
          if ( is_hex_constant )
          {
            type_header[3].derivation_table = (SdsDerivationEntry *)((int)type_header[3].derivation_table * 16);
            if ( digit_value >= 16 )
              goto report_invalid_integer_constant;
          }
          else
          {
            type_header[3].derivation_table = (SdsDerivationEntry *)((int)type_header[3].derivation_table * 8);
            if ( digit_value >= 8 )
              goto report_invalid_integer_constant;
          }
          type_header[3].derivation_table = (SdsDerivationEntry *)((char *)type_header[3].derivation_table + digit_value);
        }
      }
      if ( type_header->kind_qualifiers )
        fits_test = fits_unsigned;
      else
        fits_test = fits_signed;
      for ( text_cursor = &identifier_text; *text_cursor; ++text_cursor )
      {
        type_header[3].derivation_table = (SdsDerivationEntry *)((int)type_header[3].derivation_table * 10);
        digit_value = (unsigned char)ccm_digit_values[(unsigned char)*text_cursor];
        if ( digit_value >= 10 )
        {
report_invalid_integer_constant:
          report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          break;
        }
        type_header[3].derivation_table = (SdsDerivationEntry *)((char *)type_header[3].derivation_table + digit_value);
      }
choose_integer_constant_type:
      if ( !fits_test((int)type_header[3].derivation_table, 8 * int_type_width) )
        constant_kind = 5;
      if ( !fits_unsigned((int)type_header[3].derivation_table, 8 * ccm_type_widths[constant_kind] - 1) )
        type_header->kind_qualifiers = 32;
      type_header->kind_qualifiers |= constant_kind;
      normalize_constant((SdsExpression *)type_header);
      goto parse_postfix_suffixes;
    case TOKEN_KEYWORD_THIS:
      found_symbol = cxx_this_symbol();
      if ( found_symbol )
      {
        source = (SdsTypeHeader *)make_variable_node(found_symbol);
        *pending_indirection = 1;
      }
      else
      {
        ccm_raw_template_message(str_this_illegal_outside_nonstatic);
        source = (SdsTypeHeader *)make_int_constant(0);
      }
      goto parse_postfix_suffixes;
    default:
      if ( !compiler_options.dialect || !cxx_type_name_expression((SdsExpression **)&source, token, (SdsSymbol *)0, inner_flags) )
      {
        report_syntax_error(str_invalid_expression);
        source = (SdsTypeHeader *)make_int_constant(1);
      }
      goto parse_postfix_suffixes;
  }
}
