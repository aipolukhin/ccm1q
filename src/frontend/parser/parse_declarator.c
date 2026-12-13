#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern int next_token();
extern int cxx_explicit_scope;
extern int identifier_pending;
extern char identifier_text;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_in_declarator_not_followed_by_i[];
extern char *copy_token_name();
extern int cxx_lookup_pending;
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_abstract_declarator_contains[];
extern char str_not_followed_by_identifier[];
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern int cxx_class_depth[];
extern int __cdecl cxx_lookup_scope_name(void *, int *, int);
extern char str_identifier_not_followed_by[];
extern char str_specified_tmptr_single_but_tmp_4[];
extern char str_specified_tmptr_single_but_tmp_6[];
extern char str_specified_tmptr_multiple_but_t[];
extern void __cdecl cxx_incomplete_member_pointer(SdsSymbol *owner);
extern char str_type_declaration_nested_too_deep[];
extern char str_in_declarator_not_followed_by_i_3[];
extern int name_lookup_cache[];
extern char str_operator_not_valid_in_this_decla[];
extern void __cdecl cxx_parse_operator_name(int *, SdsTypeHeader *);
extern int cxx_operator_symbol;
extern char cxx_operator_type;
extern int cxx_scope_qualifier;
extern int unget_token();
extern int peek_token();
extern int cxx_lookahead_member_pointer_declarator(void);
extern int __cdecl expect_token(int);
extern int variable_dimension;
extern int __cdecl save_function_name(unsigned int *);
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern SdsExpression *__cdecl parse_expression(int);
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern char str_dimension_too_large[];
extern char str_dimension_must_be_positive_use_l[];
extern char str_dimension_must_be_integral_const[];
extern char str_dimension_must_be_integral[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl vfree(char *, unsigned int);
extern void *node_pool;
extern int __cdecl restore_function_name(int);
extern SdsSymbol *__cdecl cxx_member_function_scope(const SdsDerivationEntry *, int);
extern int __cdecl begin_parameter_scope(SdsSymbol *);
extern int cxx_constructor_initializer;
extern int cxx_paren_is_initializer(void);
extern short push_numbered_scope();
extern SdsSymbol *cxx_current_class;
extern SdsFunctionDescriptor *__cdecl parse_parameter_list(char *diagnostic_context, SdsSymbol *);
extern void advance_counter();
extern char str_old_style_function_definition_il[];
extern char __cdecl report_message_0x12(char *Source);
extern char str_old_style_function_definition_is[];
extern char str_missing_identifier_in_declarator[];
void __cdecl parse_declarator(int derivation_rows, unsigned int *row_count, int row_capacity, int declarator_flags);

void __cdecl parse_declarator(int derivation_rows, unsigned int *row_count, int row_capacity, int declarator_flags)
{
  SdsExpression *dimension_expression;
  SdsExpression *dimension_mark;
  char member_pointer_mode;
  SdsSymbol *saved_class;
  int prefix_rows;
  int dimension;
  unsigned int saved_lookup[17];
  int token_value;
  SdsExpression *dimension_node;
  SdsSymbol *member_pointer_class;
  SdsSymbol *member_function_scope;
  SdsTypeHeader *dimension_type;
  SdsFunctionNameState saved_name_state;
  int token_or_qualifier;
  int prefix_row_kind;
  SdsFunctionDescriptor *parameters_descriptor;
  char reported;

  prefix_rows = 0;
  reported = 0;
  if ( !identifier_pending )
  {
    token_value = next_token();
    cxx_explicit_scope = 0;
    goto parse_pointer_prefix;
  }
  if ( (declarator_flags & 8) != 0 )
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
    if ( (declarator_flags & 2) != 0 )
    {
      report_error_with_text(str_abstract_declarator_contains, (int)&identifier_text);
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
        prefix_row_kind = 4;
      else
        prefix_row_kind = 8;
      goto read_pointer_qualifiers;
    }
    cxx_copy_lookup_state((void *)(saved_lookup), (const void *)(cxx_class_depth));
    copy_token_name();
    cxx_explicit_scope = cxx_lookup_scope_name(saved_lookup, &token_or_qualifier, 0);
    if ( !cxx_explicit_scope || token_or_qualifier != TOKEN_SCOPE )
    {
      if ( (declarator_flags & 8) != 0 )
      {
        reported = 1;
        report_error_with_text(str_identifier_not_followed_by, (int)&identifier_text);
      }
      goto parse_direct_declarator;
    }
    token_value = next_token();
    if ( token_value != TOKEN_STAR )
      break;
    cxx_explicit_scope = 0;
    prefix_row_kind = 16;
read_pointer_qualifiers:
    while ( 1 )
    {
      token_value = next_token();
      if ( token_value != TOKEN_KEYWORD_CONST && token_value != TOKEN_KEYWORD_VOLATILE )
        break;
      if ( token_value == TOKEN_KEYWORD_CONST )
        prefix_row_kind |= 1u;
      else
        prefix_row_kind |= 2u;
    }
    if ( prefix_rows + *row_count < row_capacity )
    {
      ++prefix_rows;
      *(unsigned int *)(derivation_rows + 8 * (row_capacity - prefix_rows)) = prefix_row_kind;
      if ( (prefix_row_kind & 0x10) != 0 )
      {
        member_pointer_class = (SdsSymbol *)saved_lookup[CCM1Q_LOW_I16(saved_lookup[0])];
        *(unsigned int *)(derivation_rows + 8 * (row_capacity - prefix_rows) + 4) = (unsigned int)member_pointer_class;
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
              report_error_with_text(str_specified_tmptr_single_but_tmp_4, (int)member_pointer_class->name);
            else
              report_error_with_text(str_specified_tmptr_single_but_tmp_6, (int)member_pointer_class->name);
          }
          else if ( compiler_options.member_pointer_model == MEMBER_POINTER_MULTIPLE_INHERITANCE && member_pointer_mode == 4 )
          {
            report_error_with_text(str_specified_tmptr_multiple_but_t, (int)member_pointer_class->name);
          }
        }
        else
        {
          cxx_incomplete_member_pointer(member_pointer_class);
        }
      }
      else
      {
        *(unsigned int *)(derivation_rows + 8 * (row_capacity - prefix_rows) + 4) = 0;
      }
    }
    else
    {
      ccm_raw_template_message(str_type_declaration_nested_too_deep);
    }
  }
  if ( (declarator_flags & 8) == 0 )
  {
    if ( (declarator_flags & 2) == 0 && token_value != TOKEN_KEYWORD_OPERATOR )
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
    cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(saved_lookup));
parse_direct_declarator:
    if ( (declarator_flags & 8) == 0 )
    {
      if ( compiler_options.dialect && token_value == TOKEN_IDENTIFIER )
        cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(saved_lookup));
      else
        identifier_text = 0;
      if ( token_value != TOKEN_LEFT_PAREN )
      {
        if ( token_value != TOKEN_IDENTIFIER )
        {
          if ( token_value == TOKEN_KEYWORD_OPERATOR )
          {
            if ( (declarator_flags & 1) == 0 )
              ccm_raw_template_message(str_operator_not_valid_in_this_decla);
            if ( !cxx_explicit_scope )
              cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_class_depth));
            token_or_qualifier = cxx_explicit_scope;
            cxx_copy_lookup_state((void *)(saved_lookup), (const void *)(name_lookup_cache));
            cxx_parse_operator_name(&cxx_operator_symbol, (SdsTypeHeader *)&cxx_operator_type);
            cxx_scope_qualifier = 1;
            if ( !cxx_operator_symbol )
            {
              cxx_explicit_scope = token_or_qualifier;
              cxx_lookup_pending = 0;
              cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(saved_lookup));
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
          if ( (declarator_flags & 2) != 0 && (!compiler_options.dialect || !cxx_lookahead_member_pointer_declarator()) )
            goto parse_array_or_function_suffix;
          break;
        default:
          break;
      }
      parse_declarator(derivation_rows, row_count, row_capacity - prefix_rows, declarator_flags & 0xFFFFFFFB);
      expect_token(TOKEN_RIGHT_PAREN);
      while ( 1 )
      {
read_declarator_suffix:
        token_value = next_token();
        if ( token_value != TOKEN_LEFT_PAREN && token_value != TOKEN_LEFT_BRACKET )
          break;
parse_array_or_function_suffix:
        if ( token_value == TOKEN_LEFT_BRACKET )
        {
          dimension = 0;
          if ( !*row_count )
            variable_dimension = 0;
          token_value = next_token();
          if ( token_value != TOKEN_RIGHT_BRACKET )
          {
            unget_token();
            save_function_name((unsigned int *)&saved_name_state);
            node_allocate(&dimension_mark);
            dimension_expression = parse_expression(0);
            dimension_node = decay_operand(dimension_expression);
            dimension_type = &dimension_node->type_header;
            if ( dimension_node->opcode == EXPR_CONSTANT && ccm_header_is_integer(dimension_type) )
            {
              if ( (int)dimension_node->value_or_left >= 0 )
              {
                dimension = dimension_node->value_or_left & 0xFFFFFFF;
                if ( dimension_node->value_or_left != (unsigned int)dimension )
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
            else if ( (declarator_flags & 0x10) == 0 || *row_count )
            {
              ccm_raw_template_message(str_dimension_must_be_integral_const);
            }
            else if ( ccm_header_is_integer(dimension_type) )
            {
              variable_dimension = (int)dimension_node;
            }
            else
            {
              ccm_raw_template_message(str_dimension_must_be_integral);
            }
            if ( *row_count || !variable_dimension )
              vfree((char *)node_pool, (unsigned int)dimension_mark);
            restore_function_name((int)&saved_name_state);
            expect_token(TOKEN_RIGHT_BRACKET);
          }
          if ( prefix_rows + *row_count < row_capacity )
          {
            *(unsigned int *)(derivation_rows + 8 * *row_count) = 3;
            *(unsigned int *)(derivation_rows + 8 * (*row_count)++ + 4) = dimension;
            continue;
          }
        }
        else
        {
          if ( (declarator_flags & 0x20) != 0 )
            break;
          member_function_scope = 0;
          if ( compiler_options.dialect )
            member_function_scope = cxx_member_function_scope((const SdsDerivationEntry *)derivation_rows, *row_count);
          token_value = next_token();
          if ( token_value == TOKEN_RIGHT_PAREN )
          {
            parameters_descriptor = (SdsFunctionDescriptor *)begin_parameter_scope(member_function_scope);
          }
          else
          {
            unget_token();
            if ( compiler_options.dialect && (declarator_flags & 4) != 0 && cxx_paren_is_initializer() )
            {
              cxx_constructor_initializer = 1;
              break;
            }
            push_numbered_scope();
            save_function_name((unsigned int *)&saved_name_state);
            if ( compiler_options.dialect && cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
            {
              saved_class = cxx_current_class;
              cxx_copy_lookup_state((void *)(saved_lookup), (const void *)(cxx_class_depth));
              cxx_current_class = (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])];
              cxx_copy_lookup_state((void *)(cxx_class_depth), (const void *)(name_lookup_cache));
            }
            parameters_descriptor = parse_parameter_list(saved_name_state.identifier, member_function_scope);
            restore_function_name((int)&saved_name_state);
            if ( compiler_options.dialect && cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
            {
              cxx_current_class = saved_class;
              cxx_copy_lookup_state((void *)(cxx_class_depth), (const void *)(saved_lookup));
            }
            advance_counter();
            if ( (parameters_descriptor->flags_and_parameter_count & 1) == 0 && compiler_options.dialect )
            {
              if ( member_function_scope )
                ccm_raw_template_message(str_old_style_function_definition_il);
              else
                report_message_0x12(str_old_style_function_definition_is);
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
          if ( prefix_rows + *row_count < row_capacity )
          {
            *(unsigned int *)(derivation_rows + 8 * *row_count) = 2;
            *(unsigned int *)(derivation_rows + 8 * (*row_count)++ + 4) = parameters_descriptor;
            continue;
          }
        }
        ccm_raw_template_message(str_type_declaration_nested_too_deep);
      }
    }
  }
  while ( prefix_rows )
  {
    *(unsigned int *)(derivation_rows + 8 * *row_count) = *(unsigned int *)(derivation_rows + 8 * (row_capacity - prefix_rows));
    prefix_row_kind = *(unsigned int *)(derivation_rows + 8 * *row_count);
    *(unsigned int *)(derivation_rows + 8 * (*row_count)++ + 4) = *(unsigned int *)(derivation_rows + 8 * (row_capacity - prefix_rows--) + 4);
  }
  if ( (declarator_flags & 1) != 0 && !identifier_text )
    ccm_raw_template_message(str_missing_identifier_in_declarator);
  if ( !cxx_constructor_initializer && !reported )
    unget_token();
}
