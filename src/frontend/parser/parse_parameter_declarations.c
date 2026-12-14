#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "scanner_tokens.h"
#include "options_file.h"

int parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned char *);
int ccm_raw_template_message(char *Source);
extern char str_type_definition_not_allowed_in_t[];
int parse_declared_type(unsigned int *, int, int);
int adjust_parameter_type(SdsTypeHeader *type_header);
extern char str_invalid_class_for_parameter[];
int class_register_free(unsigned char *);
int ccm_find_internal_symbol(char);
int listing_note_label(char *Buffer, int);
extern char identifier_text;
extern char listing_open;
int report_error_with_text(char *Format, int);
extern char str_identifier_redefined[];
int copy_words8(unsigned int *, unsigned int *);
extern char str_parameter_omitted[];
int next_token(void);
int unget_token(void);
int peek_token(void);
int expect_token(int);
int parse_parameter_declarations(void)
{
  int result;
  SdsTypeHeader specifier_type;
  char storage_class[4];
  unsigned char inline_flag[4];
  SdsTypeHeader parameter_type;
  int defines_type;
  int symbol;
  int found_symbol;

  while ( 1 )
  {
    defines_type = parse_type_specifiers(&specifier_type, storage_class, inline_flag, 0);
    result = specifier_type.kind_qualifiers;
    if ( !specifier_type.kind_qualifiers )
    {
      result = storage_class[0];
      if ( !storage_class[0] )
      {
        result = inline_flag[0];
        if ( !inline_flag[0] )
          break;
      }
    }
    if ( compiler_options.dialect && defines_type )
      ccm_raw_template_message(str_type_definition_not_allowed_in_t);
    if ( inline_flag[0] && !storage_class[0] )
      storage_class[0] = 89;
    if ( !specifier_type.kind_qualifiers )
    {
      specifier_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
      specifier_type.derivation_count = 0;
    }
    if ( peek_token() != TOKEN_SEMICOLON )
    {
      do
      {
        parse_declared_type(&specifier_type, (int)&parameter_type, 1);
        adjust_parameter_type(&parameter_type);
        if ( storage_class[0] && storage_class[0] != 84 )
          ccm_raw_template_message(str_invalid_class_for_parameter);
        if ( storage_class[0] && class_register_free(&parameter_type) == -1 )
          storage_class[0] = 0;
        found_symbol = ccm_find_internal_symbol(4);
        if ( found_symbol )
        {
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          symbol = found_symbol;
          if ( ((const SdsSymbol *)found_symbol)->type_header.kind_qualifiers )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          copy_words8((unsigned int *)(symbol + 24), &parameter_type);
          if ( storage_class[0] == 84 )
            ((SdsSymbol *)symbol)->flags |= SDS_SYMBOL_PREFER_REGISTER;
          ((SdsSymbol *)symbol)->record_class = SDS_SYMBOL_FRAME_OBJECT;
        }
        else
        {
          report_error_with_text(str_parameter_omitted, (int)&identifier_text);
        }
      }
      while ( next_token() == TOKEN_COMMA );
      unget_token();
    }
    expect_token(TOKEN_SEMICOLON);
  }
  return result;
}
