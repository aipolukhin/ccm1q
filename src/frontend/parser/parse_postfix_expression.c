#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "expression_parser.h"
#include "assembly_output.h"
#include "host_scalar_types.h"
#include "driver_diagnostics.h"
#include "instruction_rules.h"
#include "ir_action_codes.h"
#include "cxx_record_types.h"
#include "declarator_types.h"
#include "ascii_text.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "record_copy.h"
#include "frontend_scope.h"
#include "symbol_lookup.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
#include "options_file.h"
#include "cxx_parse_state.h"

extern int identifier_pending;
int next_token(void);
extern char identifier_text[256];
extern int cxx_lookup_pending;
extern int cxx_scope_qualifier;
extern SdsClassLookupState name_lookup_cache;
int cxx_type_name_follows(void);
extern char str_type_definition_not_allowed_in_t[];
extern char str_storage_class_invalid_in_type_na[];
int cxx_call_operator(SdsExpression **, unsigned char *);
extern char str_expected_function_to_left_of_par[];
int unget_token(void);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int header_is_function(SdsTypeHeader *type_header);
void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int cxx_explicit_scope;
SdsExpression *cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
SdsExpression *cxx_resolve_call(SdsTypeHeader *function_type, SdsExpression *arguments, SdsExpression *leading_argument);
SdsExpression *bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
void cxx_after_call(SdsExpression **);
extern int frame_object_bytes;
SdsExpression *make_addition_expression(SdsExpression *first, SdsExpression *second);
int cxx_resolve_binary_operator(int, SdsExpression **, unsigned char *, SdsExpression **);
SdsExpression *cxx_member_address(SdsExpression *);
int cxx_resolve_unary_operator(int, SdsExpression **, unsigned char *, int);
void cxx_report_bad_member_access(SdsTypeHeader *);
extern char str_structure_pointer_should_precede[];
extern char str_structure_should_precede_member[];
int derivation_kind_at(SdsTypeHeader *type_header, int index);
extern char str_need_member_after_or[];
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
SdsExpression * cxx_member_fallback(SdsExpression *);
unsigned int describe_type_text(SdsTypeHeader *);
extern char str_has_no_member[];
extern char listing_open;
extern char str_type_name_invalid_in_expression[];
int cxx_type_name_expression(SdsExpression **result, int token, SdsSymbol *type_name, int parser_flags);
int derivation_has_kind8(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
extern unsigned int int_type_header[2];
void normalize_constant(SdsExpression *node);
extern SdsClassLookupState cxx_class_depth;
SdsSymbol *cxx_this_symbol(void);
SdsExpression *cxx_static_member_value(SdsSymbol *member);
int ccm_template_diagnostic(char *Format, int);
extern char str_primary[];
extern char *symbol_use_limit_message;
extern int symbol_use_limit_active;
extern short symbol_use_limit_position;
SdsExpression *cxx_anonymous_union_member_expression(const SdsSymbol *);
int ccm1q_table_failure(char *Format, int);
extern char str_primary_3[];
int cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);
SdsExpression *cxx_adjust_member_object(SdsExpression *, unsigned int *, SdsSymbol *, SdsSymbol *);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
SdsSymbol *cxx_undeclared_name(int allow_implicit_declaration, unsigned char parse_flags);
void *cxx_record_pending_name(SdsNameListBlock **);
extern int cxx_pending_names;
extern int cxx_pending_names_count;
int cxx_validate_implicit_member_object(SdsSymbol *);
extern char str_not_followed_by_identifier[];
extern char str_undeclared_symbol[];
extern SdsScopeEntry *scope_stack_top;
int peek_token(void);
extern int char_kind_code;
int ccm_new_internal_name_id(void);
int new_valued_label_symbol(int label_number, int symbol_class);
unsigned int emit_string_data(int, int, int, unsigned int);
extern int statement_kinds_seen;
extern short char_type_width;
void begin_char_constant(void);
extern char str_invalid_character_value[];
int convert_decimal_double(unsigned int *, char **, int);
extern char str_constant_invalid_or_overflow[];
int double_is_infinite(const unsigned int *);
int double_is_denormal(const unsigned int *);
char *lib_strchr(const char *Str, int Val);
extern char ccm_digit_values[256];
extern short int_type_width;
extern short ccm_type_widths[];
extern char str_this_illegal_outside_nonstatic[];
extern char str_invalid_expression[];

static SdsExpression *read_string_literal(unsigned char *pending_indirection)
{
  SdsTypeHeader character_type;
  SdsSymbol *symbol;
  unsigned int string_bytes;
  int alignment;

  character_type.kind_qualifiers = char_kind_code | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS | CCM1Q_TYPE_CONST;
  character_type.derivation_count = 0;
  symbol = (SdsSymbol *)new_valued_label_symbol(ccm_new_internal_name_id(), SDS_SYMBOL_DEFINITION);
  alignment = type_alignment(&character_type);
  string_bytes = emit_string_data(1, alignment, symbol->generated_label, 0);
  symbol->flags |= SDS_SYMBOL_INTERNAL_LINKAGE | SDS_SYMBOL_SUPPRESS_OUTPUT;
  if (symbol->flags & SDS_SYMBOL_HAS_TYPE_RECORD)
    symbol->name[0] = 0;
  character_type.derivation_count = 1;
  character_type.derivation_index = 0;
  character_type.derivation_table = allocate_derivation_table(1);
  set_derivation(&character_type, 0, SDS_DERIVATION_ARRAY, string_bytes);
  SdsExpression *node = make_symbol_reference(symbol, &character_type, 1);
  *pending_indirection = 1;
  statement_kinds_seen |= SDS_INLINE_BODY_DECLARATION;
  return node;
}

static SdsExpression *read_character_literal(void)
{
  SdsExpression *literal = make_int_constant(0);
  int character_count = 0;
  int character_bits = 8 * char_type_width;

  begin_char_constant();
  for (;;) {
    unsigned char end[4];
    int character = next_char_constant_char(end);

    if (end[0])
      break;
    ++character_count;
    if (!fits_unsigned(character, character_bits)) {
      ccm_raw_template_message(str_invalid_character_value);
      break;
    }
    literal->constant_word <<= character_bits;
    literal->constant_word += character;
  }
  if (character_count == 1) {
    if (compiler_options.dialect) {
      literal->type_header.kind_qualifiers = char_kind_code | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
    } else {
      SdsTypeHeader promoted_type;
      SdsTypeHeader character_type;

      copy_type_header(&character_type, &literal->type_header);
      character_type.kind_qualifiers = char_kind_code;
      copy_type_header(&promoted_type, &literal->type_header);
      literal = backend_convert_expression_type(literal, &character_type);
      literal = backend_convert_expression_type(literal, &promoted_type);
    }
  }
  normalize_constant(literal);
  return literal;
}

static void read_floating_literal(SdsExpression *literal, char *spelling)
{
  char *end = spelling;
  int status = convert_decimal_double(literal->constant_words, &end, -1);
  int kind = CCM1Q_TYPE_KIND_DOUBLE;

  if (end == spelling || status == 1 || status == -1 ||
      double_is_infinite(literal->constant_words) || double_is_denormal(literal->constant_words))
    report_error_with_text(str_constant_invalid_or_overflow, (int)spelling);
  if (*end == 'f' || *end == 'F') {
    kind = CCM1Q_TYPE_KIND_FLOAT;
    ++end;
  } else if (*end == 'l' || *end == 'L') {
    kind = CCM1Q_TYPE_KIND_LONG_DOUBLE;
    ++end;
  }
  if (*end)
    report_error_with_text(str_constant_invalid_or_overflow, (int)spelling);
  literal->type_header.kind_qualifiers = kind;
}

static void read_integer_literal(SdsExpression *literal, char *spelling, int hexadecimal)
{
  int kind = CCM1Q_TYPE_KIND_INT;
  unsigned int radix = 10;
  int (*fits_width)(int, int) = fits_signed;
  char *cursor = lib_strchr(spelling, 0);
  unsigned int qualifiers = 0;

  while (cursor != spelling) {
    int suffix = ascii_lower(cursor[-1]);
    if (suffix == 'l')
      kind = CCM1Q_TYPE_KIND_LONG;
    else if (suffix == 'u')
      qualifiers = CCM1Q_TYPE_UNSIGNED;
    else
      break;
    *--cursor = 0;
  }
  cursor = spelling;
  if (*spelling == '0') {
    radix = hexadecimal ? 16 : 8;
    cursor = spelling + (hexadecimal ? 2 : 1);
    fits_width = fits_unsigned;
  } else if (qualifiers) {
    fits_width = fits_unsigned;
  }

  for (; *cursor; ++cursor) {
    unsigned int digit = (unsigned char)ccm_digit_values[(unsigned char)*cursor];

    literal->constant_word *= radix;
    if (digit >= radix) {
      report_error_with_text(str_constant_invalid_or_overflow, (int)spelling);
      break;
    }
    literal->constant_word += digit;
  }
  if (!fits_width((int)literal->constant_word, 8 * int_type_width))
    kind = CCM1Q_TYPE_KIND_LONG;
  if (!fits_unsigned((int)literal->constant_word, 8 * ccm_type_widths[kind] - 1))
    qualifiers = CCM1Q_TYPE_UNSIGNED;
  literal->type_header.kind_qualifiers = kind | qualifiers;
}

static SdsExpression *read_number_literal(void)
{
  SdsExpression *literal = make_int_constant(0);
  int hexadecimal;
  const char *cursor;

  copy_number_token_text();
  hexadecimal = identifier_text[0] == '0' && (identifier_text[1] == 'x' || identifier_text[1] == 'X');
  cursor = identifier_text;
  if (!hexadecimal) {
    while (*cursor && *cursor != '.' && *cursor != 'e' && *cursor != 'E')
      ++cursor;
  }
  if (!hexadecimal && *cursor)
    read_floating_literal(literal, identifier_text);
  else
    read_integer_literal(literal, identifier_text, hexadecimal);
  normalize_constant(literal);
  return literal;
}

/* Explicit qualification and the implicit object survive the lookup of arguments. */
typedef struct SdsPostfixCall {
  SdsExpression *object;
  SdsSymbol *base_path;
  int explicitly_qualified;
} SdsPostfixCall;

static SdsExpression *read_call_arguments(int parse_flags)
{
  SdsExpression *arguments;

  if (next_token() == TOKEN_RIGHT_PAREN)
    return 0;
  unget_token();
  arguments = parse_expression(parse_flags | SDS_EXPRESSION_KEEP_ARGUMENT_COMMAS);
  arguments = decay_operand(arguments);
  expect_token(TOKEN_RIGHT_PAREN);
  return arguments;
}

static int read_postfix_call(SdsExpression **value, unsigned char *pending_indirection,
                             int parse_flags, SdsPostfixCall *call, SdsSymbol *overload)
{
  SdsExpression *callee;
  SdsExpression *arguments;
  SdsTypeHeader function_type;
  SdsSymbol *symbol;
  SdsClassLookupState saved_lookup;

  if (compiler_options.dialect && cxx_call_operator(value, pending_indirection))
    return 1;

  callee = decay_operand(apply_pending_indirection(*value, pending_indirection));
  if ((!header_is_pointer(&callee->type_header) && !derivation_has_kind16(&callee->type_header)) ||
      (ccm_header_base_step(&callee->type_header, &function_type), !header_is_function(&function_type))) {
    ccm_raw_template_message(str_expected_function_to_left_of_par);
    unget_token();
    *value = make_int_constant(0);
    return 0;
  }

  symbol = (callee->opcode == EXPR_SYMBOL || callee->opcode == EXPR_PC_RELATIVE_SYMBOL)
           ? callee->symbol : 0;
  if (compiler_options.dialect && !symbol && derivation_has_kind16(&callee->type_header)) {
    make_pointer_type(&function_type, &callee->type_header);
    call->object = cxx_call_object;
    call->base_path = 0;
    call->explicitly_qualified = 0;
  }
  callee = make_indirection(callee);
  if (compiler_options.dialect && symbol) {
    cxx_copy_lookup_state(&saved_lookup, &name_lookup_cache);
    if (cxx_explicit_scope && !call->explicitly_qualified) {
      call->object = cxx_call_object;
      call->base_path = cxx_call_base_path;
      call->explicitly_qualified = 1;
    }
  }

  arguments = read_call_arguments(parse_flags);
  if (compiler_options.dialect) {
    if (symbol) {
      if (!call->object)
        cxx_copy_lookup_state(&name_lookup_cache, &saved_lookup);
      if (symbol->record_class != SDS_SYMBOL_MEMBER && overload)
        symbol = overload;
      arguments = cxx_resolve_member_call(&symbol, &callee->type_header, arguments,
                                         call->object, call->base_path, call->explicitly_qualified != 0);
    } else {
      arguments = cxx_resolve_call(&callee->type_header, arguments, call->object);
    }
  }

  diagnostic_function_symbol = symbol;
  *value = bcall(arguments, callee);
  if (compiler_options.dialect)
    cxx_after_call(value);
  if (!header_is_void(&(*value)->type_header)) {
    SdsTypeHeader *type = &(*value)->type_header;
    int requires_nonregister_path;

    backend_select_result_rule(backend_type_class(type), &requires_nonregister_path);
    if (requires_nonregister_path)
      frame_object_bytes += backend_type_size_bytes(type);
  }
  cxx_call_object = 0;
  cxx_call_base_path = 0;
  return 1;
}

SdsExpression *parse_postfix_expression(int parse_flags, unsigned char *pending_indirection, int after_scope_operator)
{
  unsigned int cxx_class_descriptor;
  SdsExpression *this_object_node;
  SdsExpression *cast_operand;
  SdsExpression *increment_operand;
  SdsExpression *decrement_operand;
  SdsExpression *subscript_base;
  SdsExpression *subscript_sum;
  SdsExpression *cxx_address_operand;
  SdsExpression *address_operand;
  SdsExpression *arrow_operand;
  SdsTypeDescriptor *member_struct_descriptor;
  int type_description;
  SdsTypeDescriptor *cxx_member_descriptor;
  SdsExpression *offset_constant;
  SdsExpression *member_sum;
  SdsExpression *subscript_index;
  SdsSymbol *cxx_member_scope;
  SdsSymbol *cxx_scope_symbol;
  unsigned char inline_specifier;
  SdsSymbol *cxx_descriptor;
  int cxx_scope_flags;
  SdsExpression *source;
  SdsPostfixCall call;
  int token;
  SdsSymbol *cxx_overload_symbol;
  int inner_flags;
  SdsTypeHeader destination;
  SdsTypeHeader *type_header;
  SdsTypeHeader member_type;
  SdsSymbol *symbol_record;
  SdsExpression *second;
  SdsSymbol *found_symbol;
  int member_offset;
  unsigned char storage_class;

  *pending_indirection = 0;
  if ( (parse_flags & SDS_EXPRESSION_HAVE_IDENTIFIER) != 0 )
  {
    identifier_pending = 0;
    if ( identifier_text[0] )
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
      if ( parse_type_specifiers(&destination, &storage_class, &inline_specifier, 0) && compiler_options.dialect )
        ccm_raw_template_message(str_type_definition_not_allowed_in_t);
      if ( storage_class || inline_specifier )
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);
      if ( !destination.kind_qualifiers )
      {
parse_parenthesized_expression:
        if ( identifier_pending )
          source = parse_comma_expression(inner_flags | SDS_EXPRESSION_HAVE_IDENTIFIER, pending_indirection);
        else
          source = parse_comma_expression(inner_flags, pending_indirection);
        expect_token(TOKEN_RIGHT_PAREN);
        type_header = &source->type_header;
        if ( source->opcode == EXPR_ADD || source->opcode == EXPR_MULTIPLY )
          source->parenthesized = 1;
parse_postfix_suffixes:
        if ( (parse_flags & SDS_EXPRESSION_PRIMARY_ONLY) != 0 )
          return source;
        call = (SdsPostfixCall){0};
        while ( 1 )
        {
          token = next_token();
          switch ( token )
          {
            case TOKEN_LEFT_PAREN:
              if (!read_postfix_call(&source, pending_indirection, inner_flags, &call, cxx_overload_symbol))
                return source;
clear_overloaded_call_symbol:
              cxx_overload_symbol = 0;
              break;
            case TOKEN_LEFT_BRACKET:
              source->flags &= ~EXPR_EXPLICIT_CAST;
              second = parse_expression(inner_flags);
              if ( !compiler_options.dialect || !cxx_resolve_binary_operator(token, &source, pending_indirection, &second) )
              {
                subscript_index = second;
                subscript_base = apply_pending_indirection(source, pending_indirection);
                subscript_sum = make_addition_expression(subscript_base, subscript_index);
                source = make_indirection(subscript_sum);
              }
              expect_token(TOKEN_RIGHT_BRACKET);
              goto clear_overloaded_call_symbol;
            case TOKEN_DOT:
              if ( compiler_options.dialect )
              {
                cxx_address_operand = apply_pending_indirection(source, pending_indirection);
                source = cxx_member_address(cxx_address_operand);
              }
              else
              {
                address_operand = apply_pending_indirection(source, pending_indirection);
                source = make_address_of_function(address_operand);
              }
              goto check_callable_type;
            case TOKEN_ARROW:
              source->flags &= ~EXPR_EXPLICIT_CAST;
              if ( compiler_options.dialect )
              {
                while ( cxx_resolve_unary_operator(token, &source, pending_indirection, 0) )
                  ;
              }
              arrow_operand = apply_pending_indirection(source, pending_indirection);
              source = decay_operand(arrow_operand);
check_callable_type:
              type_header = &source->type_header;
              if ( !header_is_pointer(source)
                || derivation_kind_at(type_header, 1)
                || (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_STRUCT && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_UNION )
              {
                if ( compiler_options.dialect && token == TOKEN_ARROW && header_is_pointer(type_header) )
                {
                  cxx_report_bad_member_access(&source->type_header);
                  source = make_int_constant(0);
                }
                else
                {
                  ccm_raw_template_message(&str_structure_pointer_should_precede[(str_structure_should_precede_member - str_structure_pointer_should_precede) & ((token == TOKEN_ARROW) - 1)]);
                  if ( next_token() == TOKEN_IDENTIFIER )
                    copy_token_name();
                  else
                    unget_token();
                  source = make_int_constant(0);
                }
                goto clear_overloaded_call_symbol;
              }
              token = next_token();
              if ( token != TOKEN_IDENTIFIER && (!compiler_options.dialect || token != TOKEN_KEYWORD_OPERATOR && token != TOKEN_TILDE) )
              {
                ccm_raw_template_message(str_need_member_after_or);
                unget_token();
                source = make_int_constant(0);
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
                found_symbol = find_member_record((SdsSymbol *)member_struct_descriptor);
              }
              if ( !found_symbol )
              {
                if ( compiler_options.dialect && cxx_lookup_pending )
                {
                  source = cxx_member_fallback(source);
                }
                else
                {
                  type_description = describe_type_text(&destination);
                  report_error_with_two_texts(str_has_no_member, type_description, (int)identifier_text);
                  source = make_int_constant(0);
                }
                goto clear_overloaded_call_symbol;
              }
              if ( listing_open )
                listing_note_label(identifier_text, 0);
              if ( !compiler_options.dialect )
                goto set_implicit_call_object;
              cxx_check_member_access(found_symbol, cxx_explicit_scope, name_lookup_cache.scopes[name_lookup_cache.depth - 1], cxx_scope_symbol, cxx_scope_flags, &source->type_header, 0);
              symbol_record = found_symbol;
              if ( (unsigned char)found_symbol->record_class == SDS_SYMBOL_TYPEDEF
                || (unsigned char)symbol_record->record_class == SDS_SYMBOL_STRUCT_TAG
                || (unsigned char)symbol_record->record_class == SDS_SYMBOL_UNION_TAG
                || (unsigned char)symbol_record->record_class == SDS_SYMBOL_ENUM_TAG )
              {
parse_type_name_record:
                if ( !compiler_options.dialect || !cxx_type_name_expression(&source, TOKEN_IDENTIFIER, found_symbol, inner_flags) )
                {
                  ccm_raw_template_message(str_type_name_invalid_in_expression);
                  source = make_int_constant(0);
                }
finish_primary_expression:
                if ( compiler_options.dialect )
                {
                  if ( *pending_indirection )
                  {
                    ccm_header_base_step(&source->type_header, &destination);
                    if ( derivation_has_kind8(&destination) )
                    {
                      source = make_indirection(source);
                      type_header = &source->type_header;
                      cxx_reference_to_pointer_type(&source->type_header, &source->type_header);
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
                  cxx_descriptor = (SdsSymbol *)ccm_function_descriptor(&cxx_scope_symbol->type_header);
                else
                  cxx_descriptor = (SdsSymbol *)struct_descriptor(&destination);
                cxx_push_class_scope(&name_lookup_cache, cxx_descriptor);
lookup_qualified_identifier:
                cxx_prefix_scope_to_identifier(&name_lookup_cache);
                copy_type_header(&destination, &found_symbol->type_header);
                found_symbol = ccm_find_internal_symbol(name_lookup_cache.scopes[0]->lookup_scope == 0 ? 0 : 4);
                if ( !found_symbol || (unsigned char)found_symbol->record_class != SDS_SYMBOL_INTEGRAL_CONSTANT )
                {
                  if ( found_symbol )
                    copy_type_header(&destination, &found_symbol->type_header);
                  found_symbol = declare_implicit_symbol(&destination, parse_flags & 4, 1);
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
                    source = make_register_node(symbol_record->payload, &symbol_record->type_header);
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
                      copy_type_header(&destination, &symbol_record->type_header);
                      source = make_typed_constant(symbol_record->payload, int_type_header);
                      type_header = &source->type_header;
                      if ( compiler_options.dialect )
                      {
                        copy_type_header(type_header, &destination);
                      }
                      else
                      {
                        type_header->kind_qualifiers = CCM1Q_TYPE_KIND_INT;
                        type_header->derivation_count = 0;
                      }
                      normalize_constant(source);
                      goto finish_primary_expression;
                    }
                    if ( !cxx_explicit_scope
                      && cxx_class_depth.depth == name_lookup_cache.depth
                      && (cxx_descriptor = cxx_this_symbol()) != 0 )
                    {
                      ccm_header_base_step(&cxx_descriptor->type_header, &destination);
                      this_object_node = make_variable_node(cxx_descriptor);
                      source = make_indirection(this_object_node);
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
                      source ? &source->type_header : 0,
                      1);
                    if ( cxx_explicit_scope )
                    {
                      source = cxx_static_member_value(found_symbol);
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
                    found_symbol = ccm_find_internal_symbol(16);
                    if ( !found_symbol )
                      ccm_template_diagnostic(str_primary, (int)identifier_text);
                    symbol_record = found_symbol;
select_function_or_union_reference:
                    if ( !compiler_options.dialect || (symbol_record->flags & SDS_SYMBOL_ANONYMOUS_UNION_ALIAS) == 0 )
                      goto build_symbol_reference;
                    goto build_anonymous_union_reference;
                  case SDS_SYMBOL_INTEGRAL_CONSTANT:
                    if ( (symbol_record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 )
                    {
build_symbol_reference:
                      copy_type_header(&destination, &symbol_record->type_header);
                      source = make_symbol_reference(found_symbol, &destination, 0);
                      *pending_indirection = 1;
                    }
                    else
                    {
check_symbol_scope_limit:
                      if ( symbol_use_limit_active && symbol_record->lookup_scope < (int)(unsigned short)symbol_use_limit_position )
                        report_error_with_text(symbol_use_limit_message, (int)identifier_text);
                      if ( compiler_options.dialect && (symbol_record->flags & SDS_SYMBOL_ANONYMOUS_UNION_ALIAS) != 0 )
                      {
build_anonymous_union_reference:
                        source = cxx_anonymous_union_member_expression(found_symbol);
                      }
                      else
                      {
                        found_symbol->flags |= SDS_SYMBOL_REFERENCED;
                        source = make_variable_node(found_symbol);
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
                call.object = source;
                call.base_path = cxx_scope_symbol;
                call.explicitly_qualified = cxx_explicit_scope;
                if ( cxx_scope_symbol )
                {
                  cxx_descriptor = (SdsSymbol *)ccm_function_descriptor(&cxx_scope_symbol->type_header);
                }
                else if ( source )
                {
                  cxx_descriptor = (SdsSymbol *)struct_descriptor(&destination);
                }
                else
                {
                  cxx_descriptor = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
                }
                copy_type_header(&destination, &found_symbol->type_header);
                source = make_symbol_reference(found_symbol, &destination, 0);
                cxx_bind_member_function(&source->type_header, &destination, cxx_descriptor);
                ccm_header_base_step(&destination, &source->type_header);
                source = make_indirection(source);
              }
              else
              {
                call = (SdsPostfixCall){0};
                member_offset = found_symbol->payload;
                if ( compiler_options.dialect && cxx_scope_symbol )
                {
                  cxx_member_scope = cxx_scope_symbol;
                  cxx_member_descriptor = complete_struct_descriptor(&destination);
                  source = cxx_adjust_member_object(source, (unsigned int *)&member_offset, (SdsSymbol *)cxx_member_descriptor, cxx_member_scope);
                }
                type_header = &source->type_header;
                source->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
                type_header->derivation_count = 1;
                type_header->derivation_index = -4;
                copy_type_header(&member_type, &found_symbol->type_header);
                if ( ccm_qualifier_test(&destination, 0x40u, 1u) )
                  add_type_qualifier(&member_type, CCM1Q_TYPE_CONST, SDS_DERIVATION_CONST);
                if ( ccm_qualifier_test(&destination, 0x80u, 2u) )
                  add_type_qualifier(&member_type, CCM1Q_TYPE_VOLATILE, SDS_DERIVATION_VOLATILE);
                offset_constant = make_member_offset_constant(member_offset, &member_type);
                member_sum = make_addition_expression(source, offset_constant);
                source = make_indirection(member_sum);
                if ( derivation_has_kind8(&member_type) )
                {
                  type_header = &source->type_header;
                  cxx_reference_to_pointer_type(&source->type_header, &source->type_header);
                  source = make_indirection(source);
                }
              }
              goto clear_overloaded_call_symbol;
            case TOKEN_INCREMENT:
              if ( !compiler_options.dialect || !cxx_resolve_unary_operator(token, &source, pending_indirection, 1) )
              {
                increment_operand = apply_pending_indirection(source, pending_indirection);
                source = make_increment(increment_operand, 1, 1);
              }
              goto clear_overloaded_call_symbol;
            case TOKEN_DECREMENT:
              if ( !compiler_options.dialect || !cxx_resolve_unary_operator(token, &source, pending_indirection, 1) )
              {
                decrement_operand = apply_pending_indirection(source, pending_indirection);
                source = make_increment(decrement_operand, 0, 1);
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
      cast_operand = parse_unary_value(inner_flags);
      source = convert_for_address(cast_operand, &member_type);
      if ( !compiler_options.dialect || !derivation_has_kind8(&member_type) )
        source->flags |= EXPR_EXPLICIT_CAST;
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
          listing_note_label(identifier_text, 0);
        if ( cxx_pending_names_count )
          cxx_record_pending_name((SdsNameListBlock **)&cxx_pending_names);
        if ( compiler_options.dialect && (unsigned char)found_symbol->record_class == SDS_SYMBOL_MEMBER && cxx_validate_implicit_member_object(found_symbol) )
        {
          cxx_check_member_access(found_symbol, cxx_explicit_scope, name_lookup_cache.scopes[name_lookup_cache.depth - 1], cxx_scope_symbol, cxx_scope_flags, 0, 0);
          if ( cxx_scope_symbol )
          {
            name_lookup_cache.depth = 0;
            cxx_class_descriptor = ccm_function_descriptor(&cxx_scope_symbol->type_header);
            cxx_push_class_scope(&name_lookup_cache, (SdsSymbol *)cxx_class_descriptor);
          }
          goto lookup_qualified_identifier;
        }
        goto dispatch_identifier_use;
      }
      unget_token();
      source = make_int_constant(0);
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
        found_symbol = ccm_find_internal_symbol(0);
        if ( !found_symbol
          || ((found_symbol->flags & SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE) != 0)
          && scope_stack_top->scope_number != found_symbol->payload )
        {
          if ( peek_token() == TOKEN_LEFT_PAREN )
          {
            destination.kind_qualifiers = CCM1Q_TYPE_KIND_INT | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
            destination.derivation_count = 1;
            destination.derivation_table = implicit_function_derivations();
            destination.derivation_index = 0;
            found_symbol = declare_implicit_symbol(&destination, parse_flags & 4, 0);
          }
          else
          {
            report_error_with_text(str_undeclared_symbol, (int)identifier_text);
            if ( scope_stack_top->scope_number && !found_symbol )
            {
              found_symbol = ccm_create_internal_symbol(identifier_text, SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
              symbol_record = found_symbol;
              found_symbol->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
              symbol_record->type_header.derivation_count = 0;
              symbol_record->flags |= SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE;
              symbol_record->lookup_scope = 0;
              symbol_record->payload = scope_stack_top->scope_number;
              ccm_install_internal_symbol(found_symbol, 1);
            }
            if ( !found_symbol || scope_stack_top->scope_number && ccm_find_internal_symbol(8) )
              found_symbol = ccm_create_internal_symbol(identifier_text, scope_stack_top->scope_number ? SDS_SYMBOL_OVERLOAD_SET : SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
            symbol_record = found_symbol;
            found_symbol->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
            symbol_record->type_header.derivation_count = 0;
            symbol_record->declaration_block_scope = (unsigned int)current_block_scope;
          }
        }
      }
      goto record_identifier_reference;
    case TOKEN_STRING_LITERAL:
      source = read_string_literal(pending_indirection);
      goto parse_postfix_suffixes;
    case TOKEN_CHARACTER_LITERAL:
      source = read_character_literal();
      goto parse_postfix_suffixes;
    case TOKEN_NUMBER_TEXT:
      source = read_number_literal();
      goto parse_postfix_suffixes;
    case TOKEN_KEYWORD_THIS:
      found_symbol = cxx_this_symbol();
      if ( found_symbol )
      {
        source = make_variable_node(found_symbol);
        *pending_indirection = 1;
      }
      else
      {
        ccm_raw_template_message(str_this_illegal_outside_nonstatic);
        source = make_int_constant(0);
      }
      goto parse_postfix_suffixes;
    default:
      if ( !compiler_options.dialect || !cxx_type_name_expression(&source, token, (SdsSymbol *)0, inner_flags) )
      {
        report_syntax_error(str_invalid_expression);
        source = make_int_constant(1);
      }
      goto parse_postfix_suffixes;
  }
}
