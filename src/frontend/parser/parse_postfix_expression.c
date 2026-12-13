#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
#include "options_file.h"
#include "cxx_parse_state.h"

extern int identifier_pending;
int next_token(void);
extern char identifier_text;
extern int cxx_lookup_pending;
extern int cxx_scope_qualifier;
extern SdsClassLookupState name_lookup_cache;
int copy_token_name(void);
int cxx_type_name_follows(void);
int ccm_raw_template_message(char *Source);
extern char str_type_definition_not_allowed_in_t[];
unsigned int parse_type_specifiers(SdsTypeHeader *type_header, char *, char *, unsigned int);
extern char str_storage_class_invalid_in_type_na[];
unsigned int parse_comma_expression(int, unsigned char *);
unsigned int expect_token(int);
int cxx_call_operator(SdsExpression **, unsigned char *);
unsigned int apply_pending_indirection(SdsTypeHeader *, unsigned char *);
unsigned char *decay_operand(unsigned char *);
extern char str_expected_function_to_left_of_par[];
int unget_token(void);
int make_int_constant(int);
int header_is_pointer(SdsTypeHeader *type_header);
int derivation_has_kind16(SdsTypeHeader *type_header);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int header_is_function(SdsTypeHeader *type_header);
void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int cxx_call_object;
int make_indirection(unsigned char *);
int cxx_copy_lookup_state(void *, const void *);
extern int cxx_call_object_flags;
extern int cxx_explicit_scope;
unsigned int parse_expression(int);
SdsExpression *cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
SdsExpression *cxx_resolve_call(SdsTypeHeader *function_type, SdsExpression *arguments, SdsExpression *leading_argument);
extern int diagnostic_function_symbol;
SdsExpression *bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
void cxx_after_call(SdsExpression **);
int backend_type_class(SdsTypeHeader *type_header);
SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern int frame_object_bytes;
int backend_type_size_bytes(SdsTypeHeader *type_header);
int header_is_void(unsigned char *);
SdsExpression *make_addition_expression(SdsExpression *first, SdsExpression *second);
int cxx_resolve_binary_operator(int, SdsExpression **, unsigned char *, SdsExpression **);
SdsExpression *cxx_member_address(SdsExpression *);
unsigned int make_address_of_function(int);
int cxx_resolve_unary_operator(int, SdsExpression **, unsigned char *, int);
void cxx_report_bad_member_access(SdsTypeHeader *);
extern char str_structure_pointer_should_precede[];
extern char str_structure_should_precede_member[];
int derivation_kind_at(SdsTypeHeader *type_header, int index);
extern char str_need_member_after_or[];
SdsSymbol *cxx_find_member(int, SdsTypeHeader *, SdsTypeHeader **, int *);
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
unsigned int find_member_record(SdsSymbol *cursor);
SdsExpression * cxx_member_fallback(SdsExpression *);
unsigned int describe_type_text(SdsTypeHeader *);
int report_error_with_two_texts(char *Format, int, int);
extern char str_has_no_member[];
int listing_note_label(char *Buffer, int);
extern char listing_open;
char cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *, int);
extern char str_type_name_invalid_in_expression[];
int cxx_type_name_expression(SdsExpression **result, int token, SdsSymbol *type_name, int parser_flags);
unsigned int cxx_reference_to_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
int derivation_has_kind8(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
void *cxx_push_class_scope(void *, SdsSymbol *);
char cxx_prefix_scope_to_identifier(const SdsClassLookupState *);
int copy_words8(unsigned int *, unsigned int *);
int ccm_find_internal_symbol(char);
unsigned int declare_implicit_symbol(SdsTypeHeader *type_header, int, unsigned int);
int make_register_node(int, unsigned int *);
int make_typed_constant(int, unsigned int *);
extern unsigned int int_type_header[2];
void normalize_constant(SdsExpression *node);
unsigned int make_variable_node(int);
extern int cxx_class_depth;
SdsSymbol *cxx_this_symbol(void);
SdsExpression *cxx_static_member_value(SdsSymbol *member);
int ccm_template_diagnostic(char *Format, int);
extern char str_primary[];
unsigned int make_symbol_reference(int, SdsTypeHeader *type_header, int);
int report_error_with_text(char *Format, int);
extern char *symbol_use_limit_message;
extern int symbol_use_limit_active;
extern short symbol_use_limit_position;
SdsExpression *cxx_anonymous_union_member_expression(const SdsSymbol *);
int ccm1q_table_failure(char *Format, int);
extern char str_primary_3[];
int cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);
SdsExpression *cxx_adjust_member_object(SdsExpression *, unsigned int *, SdsSymbol *, SdsSymbol *);
unsigned int add_type_qualifier(SdsTypeHeader *type_header, char, int);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
unsigned int make_member_offset_constant(int, SdsTypeHeader *source);
unsigned int make_increment(int, unsigned int, int);
unsigned int parse_declared_type(SdsTypeHeader *, SdsTypeHeader *, int);
unsigned int parse_unary_value(int);
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
SdsSymbol *cxx_lookup_name(int, int, SdsClassLookupState *, SdsTypeHeader **, int *);
SdsSymbol *cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags);
void *cxx_record_pending_name(SdsNameListBlock **);
extern int cxx_pending_names;
extern int cxx_pending_names_count;
int cxx_validate_implicit_member_object(SdsSymbol *);
extern char str_not_followed_by_identifier[];
int implicit_function_derivations(void);
extern char str_undeclared_symbol[];
unsigned int *ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern const SdsScopeEntry *scope_stack_top;
int ccm_install_internal_symbol(int, int);
extern int current_block_scope;
int peek_token(void);
extern int char_kind_code;
int ccm_new_internal_name_id(void);
unsigned int new_valued_label_symbol(int, char);
int type_alignment(SdsTypeHeader *type_header);
unsigned int emit_string_data(int, int, int, unsigned int);
unsigned int *allocate_derivation_table(unsigned int *, int);
int set_derivation(int, int, int, int);
extern int statement_kinds_seen;
extern short char_type_width;
void begin_char_constant(void);
unsigned int next_char_constant_char(char *);
int fits_unsigned(int, int);
extern char str_invalid_character_value[];
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int copy_number_token_text(void);
extern char identifier_text_second;
int convert_decimal_double(unsigned int *, char **, int);
extern char str_constant_invalid_or_overflow[];
int double_is_infinite(const unsigned int *);
int double_is_denormal(const unsigned int *);
char *lib_strchr(const char *Str, int Val);
unsigned int ascii_lower(unsigned int);
extern char ccm_digit_values[256];
int fits_signed(int, int);
extern short int_type_width;
extern short ccm_type_widths[];
extern char str_this_illegal_outside_nonstatic[];
int report_syntax_error(char *Source);
extern char str_invalid_expression[];
SdsTypeHeader *parse_postfix_expression(int parse_flags, unsigned char *pending_indirection, int after_scope_operator)
{
  unsigned int cxx_class_descriptor;
  unsigned char *this_object_node;
  SdsExpression *cast_operand;
  int string_label_id;
  int string_alignment;
  int increment_operand;
  int decrement_operand;
  SdsExpression *literal;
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
  int string_data_label;
  SdsTypeHeader *cxx_scope_symbol;
  char type_storage_flag_2[4];
  char char_constant_end[4];
  SdsTypeHeader *cxx_descriptor;
  int cxx_scope_flags;
  int cxx_call_flags;
  SdsTypeHeader *source;
  SdsClassLookupState saved_lookup;
  int token;
  int (*fits_test)(int, int);
  SdsSymbol *cxx_overload_symbol;
  int inner_flags;
  int is_hex_constant;
  SdsTypeHeader destination;
  SdsTypeHeader *type_header;
  SdsTypeHeader member_type;
  int requires_nonregister_path;
  int suffix_char;
  SdsSymbol *symbol_record;
  SdsExpression *second;
  int constant_kind;
  int digit_value;
  SdsSymbol *found_symbol;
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
    name_lookup_cache.depth = -1;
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
        if ( ((SdsExpression *)source)->opcode == EXPR_ADD || ((SdsExpression *)type_header)->opcode == EXPR_MULTIPLY )
          ((SdsExpression *)type_header)->flags_or_third = 1;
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
              if ( ((SdsExpression *)type_header)->opcode == EXPR_SYMBOL || ((SdsExpression *)type_header)->opcode == EXPR_PC_RELATIVE_SYMBOL )
                found_symbol = (SdsSymbol *)((SdsExpression *)type_header)->value_or_left;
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
                  cxx_copy_lookup_state(&saved_lookup, &name_lookup_cache);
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
                    cxx_copy_lookup_state(&name_lookup_cache, &saved_lookup);
                  if ( (unsigned char)found_symbol->record_class != SDS_SYMBOL_MEMBER && cxx_overload_symbol )
                    found_symbol = cxx_overload_symbol;
                  second = (SdsExpression *)cxx_resolve_member_call(&found_symbol, source, second, (SdsExpression *)call_object_value, (SdsSymbol *)cxx_call_flags, cxx_call_scope_explicit != 0);
                }
                else
                {
                  second = (SdsExpression *)cxx_resolve_call(source, second, (SdsExpression *)call_object_value);
                }
              }
              diagnostic_function_symbol = (int)found_symbol;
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
              ((SdsExpression *)source)->flags &= ~EXPR_EXPLICIT_CAST;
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
              ((SdsExpression *)source)->flags &= ~EXPR_EXPLICIT_CAST;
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
                found_symbol = cxx_find_member(token, &destination, &cxx_scope_symbol, &cxx_scope_flags);
              }
              else
              {
                member_struct_descriptor = complete_struct_descriptor(&destination);
                found_symbol = (SdsSymbol *)find_member_record((SdsSymbol *)member_struct_descriptor);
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
              cxx_check_member_access(found_symbol, cxx_explicit_scope, name_lookup_cache.scopes[name_lookup_cache.depth - 1], cxx_scope_symbol, cxx_scope_flags, source, 0);
              symbol_record = found_symbol;
              if ( (unsigned char)found_symbol->record_class == SDS_SYMBOL_TYPEDEF
                || (unsigned char)symbol_record->record_class == SDS_SYMBOL_STRUCT_TAG
                || (unsigned char)symbol_record->record_class == SDS_SYMBOL_UNION_TAG
                || (unsigned char)symbol_record->record_class == SDS_SYMBOL_ENUM_TAG )
              {
parse_type_name_record:
                if ( !compiler_options.dialect || !cxx_type_name_expression((SdsExpression **)&source, TOKEN_IDENTIFIER, found_symbol, inner_flags) )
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
              if ( (symbol_record->flags & SDS_MEMBER_HAS_CONSTANT_VALUE) != 0 )
                goto build_typed_constant;
              if ( (symbol_record->flags & SDS_MEMBER_STATIC) != 0 && !header_is_function(&symbol_record->type_header) )
              {
                name_lookup_cache.depth = 0;
                if ( cxx_scope_symbol )
                  cxx_descriptor = (SdsTypeHeader *)ccm_function_descriptor(&((SdsSymbol *)cxx_scope_symbol)->type_header);
                else
                  cxx_descriptor = (SdsTypeHeader *)struct_descriptor(&destination);
                cxx_push_class_scope(&name_lookup_cache, (SdsSymbol *)cxx_descriptor);
lookup_qualified_identifier:
                cxx_prefix_scope_to_identifier(&name_lookup_cache);
                copy_words8(&destination, (unsigned int *)&found_symbol->type_header);
                found_symbol = (SdsSymbol *)ccm_find_internal_symbol(name_lookup_cache.scopes[0]->lookup_scope == 0 ? 0 : 4);
                if ( !found_symbol || (unsigned char)found_symbol->record_class != SDS_SYMBOL_INTEGRAL_CONSTANT )
                {
                  if ( found_symbol )
                    copy_words8(&destination, (unsigned int *)&found_symbol->type_header);
                  found_symbol = (SdsSymbol *)declare_implicit_symbol(&destination, parse_flags & 4, 1);
                }
dispatch_identifier_use:
                symbol_record = found_symbol;
                switch ( (unsigned char)found_symbol->record_class )
                {
                  case SDS_SYMBOL_EXTERNAL_DECLARATION:
                  case SDS_SYMBOL_DEFINITION:
                  case SDS_SYMBOL_FUNCTION_ENTRY:
                    goto select_function_or_union_reference;
                  case SDS_SYMBOL_FRAME_OBJECT:
                    goto check_symbol_scope_limit;
                  case SDS_SYMBOL_REGISTER_OBJECT:
                    symbol_record = found_symbol;
                    found_symbol->flags |= SDS_SYMBOL_REFERENCED;
                    source = (SdsTypeHeader *)make_register_node(symbol_record->payload, (unsigned int *)&symbol_record->type_header);
                    goto finish_primary_expression;
                  case SDS_SYMBOL_MEMBER:
                    if ( !compiler_options.dialect || (symbol_record->flags & SDS_MEMBER_HAS_CONSTANT_VALUE) != 0 )
                    {
                      if ( compiler_options.dialect && name_lookup_cache.depth )
                      {
                        cxx_check_member_access(
                          found_symbol,
                          cxx_explicit_scope,
                          name_lookup_cache.scopes[name_lookup_cache.depth - 1],
                          cxx_scope_symbol,
                          cxx_scope_flags,
                          0,
                          0);
                        symbol_record = found_symbol;
                      }
build_typed_constant:
                      copy_words8(&destination, (unsigned int *)&symbol_record->type_header);
                      source = (SdsTypeHeader *)make_typed_constant(symbol_record->payload, int_type_header);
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
                      && (short)cxx_class_depth == name_lookup_cache.depth
                      && (cxx_descriptor = (SdsTypeHeader *)cxx_this_symbol()) != 0 )
                    {
                      ccm_header_base_step(&((SdsSymbol *)cxx_descriptor)->type_header, &destination);
                      this_object_node = (unsigned char *)make_variable_node((int)cxx_descriptor);
                      source = (SdsTypeHeader *)make_indirection(this_object_node);
                    }
                    else
                    {
                      source = 0;
                    }
                    cxx_check_member_access(
                      found_symbol,
                      cxx_explicit_scope,
                      name_lookup_cache.scopes[name_lookup_cache.depth - 1],
                      cxx_scope_symbol,
                      cxx_scope_flags,
                      source,
                      1);
                    if ( cxx_explicit_scope )
                    {
                      source = (SdsTypeHeader *)cxx_static_member_value(found_symbol);
                      goto finish_primary_expression;
                    }
                    break;
                  case SDS_SYMBOL_TYPEDEF:
                  case SDS_SYMBOL_STRUCT_TAG:
                  case SDS_SYMBOL_UNION_TAG:
                  case SDS_SYMBOL_ENUM_TAG:
                    goto parse_type_name_record;
                  case SDS_SYMBOL_OVERLOAD_SET:
                    cxx_overload_symbol = found_symbol;
                    found_symbol = (SdsSymbol *)ccm_find_internal_symbol(16);
                    if ( !found_symbol )
                      ccm_template_diagnostic(str_primary, (int)&identifier_text);
                    symbol_record = found_symbol;
select_function_or_union_reference:
                    if ( !compiler_options.dialect || (symbol_record->flags & SDS_SYMBOL_ANONYMOUS_UNION_ALIAS) == 0 )
                      goto build_symbol_reference;
                    goto build_anonymous_union_reference;
                  case SDS_SYMBOL_INTEGRAL_CONSTANT:
                    if ( (symbol_record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 )
                    {
build_symbol_reference:
                      copy_words8(&destination, (unsigned int *)&symbol_record->type_header);
                      source = (SdsTypeHeader *)make_symbol_reference((int)found_symbol, &destination, 0);
                      *pending_indirection = 1;
                    }
                    else
                    {
check_symbol_scope_limit:
                      if ( symbol_use_limit_active && symbol_record->lookup_scope < (int)(unsigned short)symbol_use_limit_position )
                        report_error_with_text(symbol_use_limit_message, (int)&identifier_text);
                      if ( compiler_options.dialect && (symbol_record->flags & SDS_SYMBOL_ANONYMOUS_UNION_ALIAS) != 0 )
                      {
build_anonymous_union_reference:
                        source = (SdsTypeHeader *)cxx_anonymous_union_member_expression(found_symbol);
                      }
                      else
                      {
                        found_symbol->flags |= SDS_SYMBOL_REFERENCED;
                        source = (SdsTypeHeader *)make_variable_node((int)found_symbol);
                        *pending_indirection = 1;
                      }
                    }
                    goto finish_primary_expression;
                  default:
                    ccm1q_table_failure(str_primary_3, symbol_record->record_class);
                    goto finish_primary_expression;
                }
              }
set_implicit_call_object:
              if ( compiler_options.dialect && header_is_function(&found_symbol->type_header) )
              {
                call_object_value = source;
                cxx_call_flags = (int)cxx_scope_symbol;
                cxx_call_scope_explicit = cxx_explicit_scope;
                if ( cxx_scope_symbol )
                {
                  cxx_descriptor = (SdsTypeHeader *)ccm_function_descriptor(&((SdsSymbol *)cxx_scope_symbol)->type_header);
                }
                else if ( source )
                {
                  cxx_descriptor = (SdsTypeHeader *)struct_descriptor(&destination);
                }
                else
                {
                  cxx_descriptor = (SdsTypeHeader *)name_lookup_cache.scopes[name_lookup_cache.depth - 1];
                }
                copy_words8(&destination, (unsigned int *)&found_symbol->type_header);
                source = (SdsTypeHeader *)make_symbol_reference((int)found_symbol, &destination, 0);
                cxx_bind_member_function(source, &destination, (SdsSymbol *)cxx_descriptor);
                ccm_header_base_step(&destination, source);
                source = (SdsTypeHeader *)make_indirection(source);
              }
              else
              {
                call_object_value = 0;
                cxx_call_flags = 0;
                cxx_call_scope_explicit = 0;
                member_offset = found_symbol->payload;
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
                copy_words8(&member_type, (unsigned int *)&found_symbol->type_header);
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
        ((SdsExpression *)source)->flags |= EXPR_EXPLICIT_CAST;
      return source;
    case TOKEN_SCOPE:
      token = next_token();
      if ( token == TOKEN_IDENTIFIER || token == TOKEN_KEYWORD_OPERATOR )
      {
        name_lookup_cache.depth = -1;
        if ( token == TOKEN_IDENTIFIER )
          copy_token_name();
        found_symbol = cxx_lookup_name(token, 1, &name_lookup_cache, &cxx_scope_symbol, &cxx_scope_flags);
        if ( !found_symbol )
          found_symbol = cxx_undeclared_name(1, parse_flags);
record_identifier_reference:
        if ( listing_open )
          listing_note_label(&identifier_text, 0);
        if ( cxx_pending_names_count )
          cxx_record_pending_name((SdsNameListBlock **)&cxx_pending_names);
        if ( compiler_options.dialect && (unsigned char)found_symbol->record_class == SDS_SYMBOL_MEMBER && cxx_validate_implicit_member_object(found_symbol) )
        {
          cxx_check_member_access(found_symbol, cxx_explicit_scope, name_lookup_cache.scopes[name_lookup_cache.depth - 1], cxx_scope_symbol, cxx_scope_flags, 0, 0);
          if ( cxx_scope_symbol )
          {
            name_lookup_cache.depth = 0;
            cxx_class_descriptor = ccm_function_descriptor(&((SdsSymbol *)cxx_scope_symbol)->type_header);
            cxx_push_class_scope(&name_lookup_cache, (SdsSymbol *)cxx_class_descriptor);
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
        found_symbol = cxx_lookup_name(token, 0, &name_lookup_cache, &cxx_scope_symbol, &cxx_scope_flags);
        if ( !found_symbol )
          found_symbol = cxx_undeclared_name(1, parse_flags);
      }
      else
      {
        found_symbol = (SdsSymbol *)ccm_find_internal_symbol(0);
        if ( !found_symbol
          || ((found_symbol->flags & SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE) != 0)
          && scope_stack_top->scope_number != found_symbol->payload )
        {
          if ( peek_token() == TOKEN_LEFT_PAREN )
          {
            destination.kind_qualifiers = CCM1Q_TYPE_KIND_INT | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
            destination.derivation_count = 1;
            destination.derivation_table = (SdsDerivationEntry *)implicit_function_derivations();
            destination.derivation_index = 0;
            found_symbol = (SdsSymbol *)declare_implicit_symbol(&destination, parse_flags & 4, 0);
          }
          else
          {
            report_error_with_text(str_undeclared_symbol, (int)&identifier_text);
            if ( scope_stack_top->scope_number && !found_symbol )
            {
              ccm_create_internal_symbol((unsigned int *)&found_symbol, &identifier_text, SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
              symbol_record = found_symbol;
              found_symbol->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
              symbol_record->type_header.derivation_count = 0;
              symbol_record->flags |= SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE;
              symbol_record->lookup_scope = 0;
              symbol_record->payload = scope_stack_top->scope_number;
              ccm_install_internal_symbol((int)found_symbol, 1);
            }
            if ( !found_symbol || scope_stack_top->scope_number && ccm_find_internal_symbol(8) )
              ccm_create_internal_symbol((unsigned int *)&found_symbol, &identifier_text, scope_stack_top->scope_number ? SDS_SYMBOL_OVERLOAD_SET : SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
            symbol_record = found_symbol;
            found_symbol->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
            symbol_record->type_header.derivation_count = 0;
            symbol_record->declaration_block_scope = current_block_scope;
          }
        }
      }
      goto record_identifier_reference;
    case TOKEN_STRING_LITERAL:
      destination.kind_qualifiers = char_kind_code | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS | CCM1Q_TYPE_CONST;
      destination.derivation_count = 0;
      string_label_id = ccm_new_internal_name_id();
      found_symbol = (SdsSymbol *)new_valued_label_symbol(string_label_id, SDS_SYMBOL_DEFINITION);
      string_label_number = found_symbol->generated_label;
      string_alignment = type_alignment(&destination);
      string_data_label = emit_string_data(1, string_alignment, string_label_number, 0);
      found_symbol->flags |= SDS_SYMBOL_INTERNAL_LINKAGE | SDS_SYMBOL_SUPPRESS_OUTPUT;
      if ( (found_symbol->flags & SDS_SYMBOL_HAS_TYPE_RECORD) != 0 )
        found_symbol->name[0] = '\0';
      destination.derivation_count = 1;
      destination.derivation_index = 0;
      allocate_derivation_table(&destination.derivation_table, 1);
      set_derivation((int)&destination, 0, 3, string_data_label);
      source = (SdsTypeHeader *)make_symbol_reference((int)found_symbol, &destination, 1);
      *pending_indirection = 1;
      statement_kinds_seen |= 0x80u;
      goto parse_postfix_suffixes;
    case TOKEN_CHARACTER_LITERAL:
      char_count = 0;
      char_bits = 8 * char_type_width;
      source = (SdsTypeHeader *)make_int_constant(0);
      type_header = source;
      literal = (SdsExpression *)source;
      begin_char_constant();
      for (;;)
      {
        char_value = next_char_constant_char(char_constant_end);
        if ( !char_constant_end[0] )
        {
          ++char_count;
          if ( fits_unsigned(char_value, char_bits) )
          {
            literal->value_or_left <<= char_bits;
            literal->value_or_left += char_value;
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
          type_header->kind_qualifiers = char_kind_code | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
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
      literal = (SdsExpression *)source;
      copy_number_token_text();
      is_hex_constant = identifier_text == '0' && (identifier_text_second == 'x' || identifier_text_second == 'X');
      if ( !is_hex_constant )
      {
        for ( text_cursor = &identifier_text; *text_cursor && *text_cursor != '.' && *text_cursor != 'e' && *text_cursor != 'E'; ++text_cursor )
          ;
        if ( *text_cursor )
        {
          number_end = &identifier_text;
          digit_value = convert_decimal_double(&literal->value_or_left, &number_end, -1);
          if ( number_end == &identifier_text
            || digit_value == 1
            || digit_value == -1
            || double_is_infinite(&literal->value_or_left)
            || double_is_denormal(&literal->value_or_left) )
          {
            report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          }
          if ( *number_end == 'f' || *number_end == 'F' )
          {
            constant_kind = CCM1Q_TYPE_KIND_FLOAT;
            ++number_end;
          }
          else if ( *number_end == 'l' || *number_end == 'L' )
          {
            constant_kind = CCM1Q_TYPE_KIND_LONG_DOUBLE;
            ++number_end;
          }
          else
          {
            constant_kind = CCM1Q_TYPE_KIND_DOUBLE;
          }
          if ( *number_end )
            report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          type_header->kind_qualifiers = constant_kind;
          normalize_constant((SdsExpression *)type_header);
          goto parse_postfix_suffixes;
        }
      }
      type_header->kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
      constant_kind = CCM1Q_TYPE_KIND_INT;
      for ( text_cursor = lib_strchr(&identifier_text, 0); ; *text_cursor = 0 )
      {
        suffix_char = ascii_lower(*--text_cursor);
        if ( suffix_char != 'l' && suffix_char != 'u' )
          break;
        if ( suffix_char == 'l' )
          constant_kind = CCM1Q_TYPE_KIND_LONG;
        else
          type_header->kind_qualifiers = CCM1Q_TYPE_UNSIGNED;
      }
      if ( identifier_text == '0' )
      {
        fits_test = fits_unsigned;
        for ( text_cursor = &identifier_text + 2 - !is_hex_constant; ; ++text_cursor )
        {
          if ( !*text_cursor )
            goto choose_integer_constant_type;
          digit_value = (unsigned char)ccm_digit_values[(unsigned char)*text_cursor];
          if ( is_hex_constant )
          {
            literal->value_or_left *= 16;
            if ( digit_value >= 16 )
              goto report_invalid_integer_constant;
          }
          else
          {
            literal->value_or_left *= 8;
            if ( digit_value >= 8 )
              goto report_invalid_integer_constant;
          }
          literal->value_or_left += digit_value;
        }
      }
      if ( type_header->kind_qualifiers )
        fits_test = fits_unsigned;
      else
        fits_test = fits_signed;
      for ( text_cursor = &identifier_text; *text_cursor; ++text_cursor )
      {
        literal->value_or_left *= 10;
        digit_value = (unsigned char)ccm_digit_values[(unsigned char)*text_cursor];
        if ( digit_value >= 10 )
        {
report_invalid_integer_constant:
          report_error_with_text(str_constant_invalid_or_overflow, (int)&identifier_text);
          break;
        }
        literal->value_or_left += digit_value;
      }
choose_integer_constant_type:
      if ( !fits_test((int)literal->value_or_left, 8 * int_type_width) )
        constant_kind = CCM1Q_TYPE_KIND_LONG;
      if ( !fits_unsigned((int)literal->value_or_left, 8 * ccm_type_widths[constant_kind] - 1) )
        type_header->kind_qualifiers = CCM1Q_TYPE_UNSIGNED;
      type_header->kind_qualifiers |= constant_kind;
      normalize_constant((SdsExpression *)type_header);
      goto parse_postfix_suffixes;
    case TOKEN_KEYWORD_THIS:
      found_symbol = cxx_this_symbol();
      if ( found_symbol )
      {
        source = (SdsTypeHeader *)make_variable_node((int)found_symbol);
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
