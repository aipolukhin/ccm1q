#include "compiler_abi.h"
#include "declarator_types.h"
#include "scanner_token_source.h"
#include "expression_parser.h"
#include "driver_diagnostics.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "memory_options.h"
#include "frontend_scope.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"

int next_token(void);
extern int cxx_explicit_scope;
extern int identifier_pending;
extern char identifier_text;
extern char str_in_declarator_not_followed_by_i[];
extern int cxx_lookup_pending;
extern char str_abstract_declarator_contains[];
extern char str_not_followed_by_identifier[];
extern SdsClassLookupState cxx_class_depth;
extern char str_identifier_not_followed_by[];
extern char str_specified_tmptr_single_but_tmp_4[];
extern char str_specified_tmptr_single_but_tmp_6[];
extern char virtual_member_pointer_declaration_required[];
void cxx_incomplete_member_pointer(SdsSymbol *owner);
extern char str_type_declaration_nested_too_deep[];
extern char str_in_declarator_not_followed_by_i_3[];
extern SdsClassLookupState name_lookup_cache;
extern char str_operator_not_valid_in_this_decla[];
void cxx_parse_operator_name(int *, SdsTypeHeader *);
extern int cxx_operator_symbol;
extern char cxx_operator_type;
extern int cxx_scope_qualifier;
int unget_token(void);
int peek_token(void);
int cxx_lookahead_member_pointer_declarator(void);
extern char str_dimension_too_large[];
extern char str_dimension_must_be_positive_use_l[];
extern char str_dimension_must_be_integral_const[];
extern char str_dimension_must_be_integral[];
extern SdsVirtualPool *node_pool;
SdsSymbol *cxx_member_function_scope(const SdsDerivationEntry *, int);
extern int cxx_constructor_initializer;
int cxx_paren_is_initializer(void);
extern SdsSymbol *cxx_current_class;
SdsFunctionDescriptor *parse_parameter_list(char *diagnostic_context, SdsSymbol *);
extern char str_old_style_function_definition_il[];
extern char str_old_style_function_definition_is[];
extern char str_missing_identifier_in_declarator[];
enum { SDS_ARRAY_BOUND_MASK = 0x0FFFFFFF };

static int parse_array_bound(int row_count, int declarator_flags)
{
  SdsExpression *dimension_expression;
  SdsExpression *dimension_mark;
  int dimension;
  SdsExpression *dimension_node;
  SdsTypeHeader *dimension_type;
  SdsFunctionNameState saved_name_state;
  int token_value;

  dimension = 0;
  if ( !row_count )
    variable_dimension = 0;
  token_value = next_token();
  if ( token_value != TOKEN_RIGHT_BRACKET )
  {
    unget_token();
    save_function_name(&saved_name_state);
    dimension_mark = allocate_expression();
    dimension_expression = parse_expression(0);
    dimension_node = decay_operand(dimension_expression);
    dimension_type = &dimension_node->type_header;
    if ( dimension_node->opcode == EXPR_CONSTANT && ccm_header_is_integer(dimension_type) )
    {
      if ( (int)dimension_node->constant_word >= 0 )
      {
        dimension = dimension_node->constant_word & SDS_ARRAY_BOUND_MASK;
        if ( dimension_node->constant_word != (unsigned int)dimension )
        {
          dimension = 1;
          ccm_raw_template_message(str_dimension_too_large);
        }
      }
      else
      {
        ccm_raw_template_message(str_dimension_must_be_positive_use_l);
      }
    }
    else if ( (declarator_flags & SDS_DECLARATOR_VARIABLE_BOUND) == 0 || row_count )
    {
      ccm_raw_template_message(str_dimension_must_be_integral_const);
    }
    else if ( ccm_header_is_integer(dimension_type) )
    {
      variable_dimension = dimension_node;
    }
    else
    {
      ccm_raw_template_message(str_dimension_must_be_integral);
    }
    if ( row_count || !variable_dimension )
      vfree(node_pool, (unsigned int)dimension_mark);
    restore_function_name(&saved_name_state);
    expect_token(TOKEN_RIGHT_BRACKET);
  }
  return dimension;
}

/* An initializer parenthesis remains pending for the object declaration. */
static SdsFunctionDescriptor *parse_function_suffix(const SdsDerivationEntry *rows,
                                                    int row_count, int declarator_flags)
{
  SdsSymbol *saved_class;
  SdsSymbol *member_function_scope;
  SdsFunctionDescriptor *parameters_descriptor;
  SdsFunctionNameState saved_name_state;
  SdsClassLookupState saved_lookup;
  int token_value;

  member_function_scope = 0;
  if ( compiler_options.dialect )
    member_function_scope = cxx_member_function_scope(rows, row_count);
  token_value = next_token();
  if ( token_value == TOKEN_RIGHT_PAREN )
  {
    parameters_descriptor = begin_parameter_scope(member_function_scope);
  }
  else
  {
    unget_token();
    if ( compiler_options.dialect && (declarator_flags & SDS_DECLARATOR_DIRECT_INIT) != 0 && cxx_paren_is_initializer() )
    {
      cxx_constructor_initializer = 1;
      return 0;
    }
    push_numbered_scope();
    save_function_name(&saved_name_state);
    if ( compiler_options.dialect && cxx_explicit_scope && name_lookup_cache.depth )
    {
      saved_class = cxx_current_class;
      cxx_copy_lookup_state(&saved_lookup, &cxx_class_depth);
      cxx_current_class = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
      cxx_copy_lookup_state(&cxx_class_depth, &name_lookup_cache);
    }
    parameters_descriptor = parse_parameter_list(saved_name_state.identifier, member_function_scope);
    restore_function_name(&saved_name_state);
    if ( compiler_options.dialect && cxx_explicit_scope && name_lookup_cache.depth )
    {
      cxx_current_class = saved_class;
      cxx_copy_lookup_state(&cxx_class_depth, &saved_lookup);
    }
    advance_counter();
    if ( (parameters_descriptor->flags_and_parameter_count & 1) == 0 && compiler_options.dialect )
    {
      if ( member_function_scope )
        ccm_raw_template_message(str_old_style_function_definition_il);
      else
        report_warning_message(str_old_style_function_definition_is);
    }
    expect_token(TOKEN_RIGHT_PAREN);
  }
  if ( member_function_scope )
  {
    SdsSymbol *first_parameter = parameters_descriptor->formal_records;
    for (;;)
    {
      token_value = next_token();
      if ( token_value != TOKEN_KEYWORD_CONST && token_value != TOKEN_KEYWORD_VOLATILE )
        break;
      if ( token_value == TOKEN_KEYWORD_CONST )
        first_parameter->type_header.kind_qualifiers |= CCM1Q_TYPE_CONST;
      else
        first_parameter->type_header.kind_qualifiers |= CCM1Q_TYPE_VOLATILE;
    }
    unget_token();
  }
  return parameters_descriptor;
}

static void read_declarator_suffixes(SdsDerivationEntry *rows, int *row_count,
                                      int capacity, int declarator_flags, int token)
{
  while (token == TOKEN_LEFT_BRACKET || token == TOKEN_LEFT_PAREN) {
    if (token == TOKEN_LEFT_BRACKET) {
      int bound = parse_array_bound(*row_count, declarator_flags);
      if (*row_count < capacity) {
        rows[*row_count].kind_or_flags = SDS_DERIVATION_ARRAY;
        rows[(*row_count)++].array_bound = bound;
      } else {
        ccm_raw_template_message(str_type_declaration_nested_too_deep);
      }
    } else {
      SdsFunctionDescriptor *descriptor;
      if (declarator_flags & SDS_DECLARATOR_STOP_BEFORE_PARAMETERS)
        return;
      descriptor = parse_function_suffix(rows, *row_count, declarator_flags);
      if (!descriptor)
        return;
      if (*row_count < capacity) {
        rows[*row_count].kind_or_flags = SDS_DERIVATION_FUNCTION;
        rows[(*row_count)++].function_descriptor = descriptor;
      } else {
        ccm_raw_template_message(str_type_declaration_nested_too_deep);
      }
    }
    token = next_token();
  }
}

void parse_declarator(SdsDerivationEntry *rows, int *row_count, int row_capacity, int declarator_flags)
{
  char member_pointer_mode;
  int prefix_rows;
  SdsClassLookupState saved_lookup;
  int token_value;
  SdsSymbol *member_pointer_class;
  int token_or_qualifier;
  int prefix_row_kind;
  char reported;

  prefix_rows = 0;
  reported = 0;
  if ( !identifier_pending )
  {
    token_value = next_token();
    cxx_explicit_scope = 0;
    goto parse_pointer_prefix;
  }
  if ( (declarator_flags & SDS_DECLARATOR_PREFIX_ONLY) != 0 )
    return;
  identifier_pending = 0;
  if ( identifier_text )
  {
    token_value = TOKEN_IDENTIFIER;
    goto handle_declarator_name;
  }
  token_value = next_token();
  if ( token_value == TOKEN_KEYWORD_OPERATOR )
    goto parse_pointer_prefix;
  if ( token_value == TOKEN_TILDE || cxx_lookup_pending && token_value == TOKEN_IDENTIFIER )
  {
    if ( token_value != TOKEN_IDENTIFIER && next_token() != TOKEN_IDENTIFIER )
    {
      ccm_raw_template_message(str_in_declarator_not_followed_by_i);
      goto parse_pointer_prefix;
    }
    copy_token_name();
    cxx_lookup_pending = 1;
handle_declarator_name:
    if ( (declarator_flags & SDS_DECLARATOR_ABSTRACT) != 0 )
    {
      report_error_with_text(str_abstract_declarator_contains, &identifier_text);
      identifier_text = 0;
    }
    goto read_declarator_suffix;
  }
  ccm_raw_template_message(str_not_followed_by_identifier);
  while ( 1 )
  {
parse_pointer_prefix:
    if ( token_value != TOKEN_STAR && (!compiler_options.dialect || token_value != TOKEN_AMPERSAND && token_value != TOKEN_IDENTIFIER) )
      goto parse_direct_declarator;
    if ( token_value != TOKEN_IDENTIFIER )
    {
      if ( token_value == TOKEN_STAR )
        prefix_row_kind = SDS_DERIVATION_POINTER;
      else
        prefix_row_kind = SDS_DERIVATION_REFERENCE;
      goto read_pointer_qualifiers;
    }
    cxx_copy_lookup_state(&saved_lookup, &cxx_class_depth);
    copy_token_name();
    cxx_explicit_scope = cxx_lookup_scope_name(&saved_lookup, &token_or_qualifier, 0);
    if ( !cxx_explicit_scope || token_or_qualifier != TOKEN_SCOPE )
    {
      if ( (declarator_flags & SDS_DECLARATOR_PREFIX_ONLY) != 0 )
      {
        reported = 1;
        report_error_with_text(str_identifier_not_followed_by, &identifier_text);
      }
      goto parse_direct_declarator;
    }
    token_value = next_token();
    if ( token_value != TOKEN_STAR )
      break;
    cxx_explicit_scope = 0;
    prefix_row_kind = SDS_DERIVATION_MEMBER_POINTER;
read_pointer_qualifiers:
    while ( 1 )
    {
      token_value = next_token();
      if ( token_value != TOKEN_KEYWORD_CONST && token_value != TOKEN_KEYWORD_VOLATILE )
        break;
      if ( token_value == TOKEN_KEYWORD_CONST )
        prefix_row_kind |= SDS_DERIVATION_CONST;
      else
        prefix_row_kind |= SDS_DERIVATION_VOLATILE;
    }
    if ( prefix_rows + *row_count < row_capacity )
    {
      SdsDerivationEntry *row = &rows[row_capacity - ++prefix_rows];
      row->kind_or_flags = prefix_row_kind;
      if ( (prefix_row_kind & SDS_DERIVATION_MEMBER_POINTER) != 0 )
      {
        member_pointer_class = saved_lookup.scopes[saved_lookup.depth - 1];
        row->polymorphic_payload = (unsigned int)member_pointer_class;
        if ( member_pointer_class->payload )
        {
          if ( (member_pointer_class->flags & 0x02000000u) != 0 )
          {
            member_pointer_mode = 3;
          }
          else if ( (member_pointer_class->flags & 0x04000000u) != 0 )
          {
            member_pointer_mode = 4;
          }
          else
          {
            member_pointer_mode = 2;
          }
          if ( compiler_options.member_pointer_model == MEMBER_POINTER_SINGLE_INHERITANCE && (member_pointer_mode == 3 || member_pointer_mode == 4) )
          {
            if ( member_pointer_mode == 3 )
              report_error_with_text(str_specified_tmptr_single_but_tmp_4, member_pointer_class->name);
            else
              report_error_with_text(str_specified_tmptr_single_but_tmp_6, member_pointer_class->name);
          }
          else if ( compiler_options.member_pointer_model == MEMBER_POINTER_MULTIPLE_INHERITANCE && member_pointer_mode == 4 )
          {
            report_error_with_text(virtual_member_pointer_declaration_required, member_pointer_class->name);
          }
        }
        else
        {
          cxx_incomplete_member_pointer(member_pointer_class);
        }
      }
      else
      {
        row->polymorphic_payload = 0;
      }
    }
    else
    {
      ccm_raw_template_message(str_type_declaration_nested_too_deep);
    }
  }
  if ( (declarator_flags & SDS_DECLARATOR_PREFIX_ONLY) == 0 )
  {
    if ( (declarator_flags & SDS_DECLARATOR_ABSTRACT) == 0 && token_value != TOKEN_KEYWORD_OPERATOR )
    {
      if ( token_value == TOKEN_TILDE )
      {
        if ( next_token() == TOKEN_IDENTIFIER )
        {
          copy_token_name();
          token_value = TOKEN_IDENTIFIER;
          cxx_lookup_pending = 1;
          goto parse_direct_declarator;
        }
        ccm_raw_template_message(str_in_declarator_not_followed_by_i_3);
      }
      else
      {
        ccm_raw_template_message(str_not_followed_by_identifier);
      }
    }
    cxx_copy_lookup_state(&name_lookup_cache, &saved_lookup);
parse_direct_declarator:
    if ( (declarator_flags & SDS_DECLARATOR_PREFIX_ONLY) == 0 )
    {
      if ( compiler_options.dialect && token_value == TOKEN_IDENTIFIER )
        cxx_copy_lookup_state(&name_lookup_cache, &saved_lookup);
      else
        identifier_text = 0;
      if ( token_value != TOKEN_LEFT_PAREN )
      {
        if ( token_value != TOKEN_IDENTIFIER )
        {
          if ( token_value == TOKEN_KEYWORD_OPERATOR )
          {
            if ( (declarator_flags & SDS_DECLARATOR_NAMED) == 0 )
              ccm_raw_template_message(str_operator_not_valid_in_this_decla);
            if ( !cxx_explicit_scope )
              cxx_copy_lookup_state(&name_lookup_cache, &cxx_class_depth);
            token_or_qualifier = cxx_explicit_scope;
            cxx_copy_lookup_state(&saved_lookup, &name_lookup_cache);
            cxx_parse_operator_name(&cxx_operator_symbol, (SdsTypeHeader *)&cxx_operator_type);
            cxx_scope_qualifier = 1;
            if ( !cxx_operator_symbol )
            {
              cxx_explicit_scope = token_or_qualifier;
              cxx_lookup_pending = 0;
              cxx_copy_lookup_state(&name_lookup_cache, &saved_lookup);
            }
          }
          else
          {
            unget_token();
          }
          goto read_declarator_suffix;
        }
        if ( !compiler_options.dialect )
          copy_token_name();
        goto handle_declarator_name;
      }
      switch ( peek_token() )
      {
        case TOKEN_RIGHT_PAREN:
        case TOKEN_SCOPE:
        case TOKEN_KEYWORD_CHAR:
        case TOKEN_KEYWORD_CONST:
        case TOKEN_KEYWORD_DOUBLE:
        case TOKEN_KEYWORD_ENUM:
        case TOKEN_KEYWORD_FLOAT:
        case TOKEN_KEYWORD_INT:
        case TOKEN_KEYWORD_LONG:
        case TOKEN_KEYWORD_REGISTER:
        case TOKEN_KEYWORD_SHORT:
        case TOKEN_KEYWORD_STRUCT:
        case TOKEN_KEYWORD_UNION:
        case TOKEN_KEYWORD_UNSIGNED:
        case TOKEN_KEYWORD_VOID:
        case TOKEN_KEYWORD_VOLATILE:
          goto parse_array_or_function_suffix;
        case TOKEN_IDENTIFIER:
          if ( (declarator_flags & SDS_DECLARATOR_ABSTRACT) != 0 && (!compiler_options.dialect || !cxx_lookahead_member_pointer_declarator()) )
            goto parse_array_or_function_suffix;
          break;
        default:
          break;
      }
      parse_declarator(rows, row_count, row_capacity - prefix_rows, declarator_flags & ~SDS_DECLARATOR_DIRECT_INIT);
      expect_token(TOKEN_RIGHT_PAREN);
read_declarator_suffix:
      token_value = next_token();
parse_array_or_function_suffix:
      read_declarator_suffixes(rows, row_count, row_capacity - prefix_rows,
                               declarator_flags, token_value);
    }
  }
  while ( prefix_rows )
  {
    int index = row_capacity - prefix_rows;
    rows[(*row_count)++] = rows[index];
    --prefix_rows;
  }
  if ( (declarator_flags & SDS_DECLARATOR_NAMED) != 0 && !identifier_text )
    ccm_raw_template_message(str_missing_identifier_in_declarator);
  if ( !cxx_constructor_initializer && !reported )
    unget_token();
}
