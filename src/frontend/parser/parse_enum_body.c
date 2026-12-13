#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int allocation_size;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_enum_list[];
extern int peek_token();
extern int __cdecl make_tagged_type(int, int);
extern char *copy_token_name();
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text;
extern SdsExpression *__cdecl parse_nested(int, int);
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern char str_invalid_enum_value[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern char str_enum_values_overflowed[];
extern int __cdecl fits_signed(int, int);
extern int unget_token();
extern int next_token();
extern short int_type_width;
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char);
extern SdsSymbol *cxx_current_class;
extern int __cdecl ccm_find_internal_symbol(char);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_identifier_redefined[];
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int member_access_current;
extern int *__cdecl new_scoped_symbol(int *, char *Source, char);
extern int nominal_record_unflagged();
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char str_missing_enum_member_after_comma[];
int __cdecl parse_enum_body(int tag_record);

int __cdecl parse_enum_body(int tag_record)
{
  SdsExpression *value_expression;
  int result;
  char *saved_text;
  int after_member;
  int lookup;
  SdsTypeHeader *enum_type[2];
  SdsTypeHeader *value_node;
  unsigned int *symbol;
  SdsDerivationEntry *member_value;
  SdsDerivationEntry *next_value;

  next_value = 0;
  allocation_size = compiler_options.enum_width;
  if ( peek_token() == TOKEN_RIGHT_BRACE && !compiler_options.dialect )
    ccm_raw_template_message(str_invalid_enum_list);
  make_tagged_type((int)enum_type, tag_record);
  after_member = 1;
  while ( next_token() == TOKEN_IDENTIFIER )
  {
    copy_token_name();
    if ( next_token() == TOKEN_ASSIGN )
    {
      saved_text = backend_save_operand_text(&identifier_text);
      value_expression = parse_nested(2, 0);
      lookup = (int)decay_operand(value_expression);
      value_node = (SdsTypeHeader *)lookup;
      if ( *(unsigned char *)(lookup + 10) == 8 && ccm_header_is_integer(value_node) )
        next_value = value_node[3].derivation_table;
      else
        ccm_raw_template_message(str_invalid_enum_value);
      ccm_restore_diagnostic_text(&identifier_text, saved_text);
    }
    else
    {
      if ( !fits_signed((int)next_value, 32)
        || (int)((char *)&next_value[-1].polymorphic_payload + 3) >= (int)next_value )
      {
        ccm_raw_template_message(str_enum_values_overflowed);
      }
      unget_token();
    }
    member_value = next_value;
    next_value = (SdsDerivationEntry *)((char *)next_value + 1);
    if ( !fits_signed((int)member_value, 8 * int_type_width) )
    {
      ccm_raw_template_message(str_invalid_enum_value);
      member_value = 0;
    }
    if ( !fits_signed((int)member_value, 8) )
    {
      if ( fits_signed((int)member_value, 16) )
      {
        if ( allocation_size < 2 )
          allocation_size = 2;
      }
      else if ( allocation_size < 4 )
      {
        allocation_size = 4;
      }
    }
    if ( cxx_current_class )
      lookup = (int)cxx_find_nested_tag(cxx_current_class, 0);
    else
      lookup = ccm_find_internal_symbol(4);
    if ( lookup )
      report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    if ( listing_open )
      listing_note_label(&identifier_text, 1);
    if ( nominal_record_unflagged() )
    {
      symbol = (unsigned int *)*ccm_create_internal_symbol(&lookup, &identifier_text, SDS_SYMBOL_MEMBER, 0);
      if ( member_access_current )
        symbol[2] |= member_access_current;
    }
    else
    {
      symbol = (unsigned int *)*new_scoped_symbol(&lookup, &identifier_text, SDS_SYMBOL_MEMBER);
    }
    symbol[1] = member_value;
    symbol[2] |= 0x400u;
    copy_words8(symbol + 6, enum_type);
    if ( next_token() != TOKEN_COMMA )
    {
      after_member = 1;
      break;
    }
    after_member = 0;
  }
  unget_token();
  result = compiler_options.strict_c_syntax;
  if ( compiler_options.strict_c_syntax )
  {
    if ( !after_member )
      return ccm_raw_template_message(str_missing_enum_member_after_comma);
  }
  return result;
}
