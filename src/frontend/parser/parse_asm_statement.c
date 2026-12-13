#include "compiler_abi.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl expect_token(int);
extern unsigned int __cdecl new_asm_text_record(char);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_missing_string[];
extern int next_token();
extern int __cdecl unget_token(void);
extern void begin_char_constant(void);
extern int __cdecl next_char_constant_char(unsigned char *);
extern unsigned int __cdecl append_asm_text_char(unsigned int, char);
extern char asm_symbol_escape;
extern char asm_symbol_open;
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text[256];
extern char asm_symbol_close;
extern char identifier_extra_char;
extern int lib_mb_cur_max;
extern char *lib_pctype;
extern int __cdecl lib_isctype(int C, int Type);
extern int __cdecl ccm_find_internal_symbol(char);
extern unsigned int __cdecl split_asm_text_record(unsigned int, int);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_undeclared_symbol[];
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern unsigned int __cdecl terminate_counted_text(unsigned int);
extern SdsAction *__cdecl add_asm_action(int, unsigned int, unsigned int);
extern int current_block;
int __cdecl parse_asm_statement(char kind, int no_action);

int __cdecl parse_asm_statement(char kind, int no_action)
{
  int identifier_continue_class;
  int identifier_start_class;
  int resolved_symbol;
  int copied_character;
  char *saved_identifier;
  int symbol_length;
  char at_symbol_start;
  int previous_character;
  unsigned char literal_end[4];
  int character;
  char no_strings;
  unsigned int first_text_record;
  unsigned int current_text_record;

  expect_token(TOKEN_LEFT_PAREN);
  if ( next_token() == TOKEN_STRING_LITERAL )
  {
    current_text_record = new_asm_text_record(kind);
    first_text_record = current_text_record;
  }
  else
  {
    ccm_raw_template_message(str_missing_string);
  }
  unget_token();
  no_strings = 1;
  while ( next_token() == TOKEN_STRING_LITERAL )
  {
    no_strings = 0;
    character = 0;
    begin_char_constant();
    while ( 1 )
    {
      previous_character = character;
      character = next_char_constant_char(literal_end);
      if ( literal_end[0] )
        break;
      if ( asm_symbol_open != character || asm_symbol_escape && asm_symbol_escape == previous_character )
      {
        if ( asm_symbol_open == character && asm_symbol_escape && asm_symbol_escape == previous_character )
        {
          current_text_record = append_asm_text_char(current_text_record, character);
        }
        else
        {
          if ( asm_symbol_escape && asm_symbol_escape == previous_character )
            current_text_record = append_asm_text_char(current_text_record, previous_character);
          if ( asm_symbol_escape && asm_symbol_escape != character )
            current_text_record = append_asm_text_char(current_text_record, character);
        }
      }
      else
      {
        saved_identifier = backend_save_operand_text(identifier_text);
        at_symbol_start = 1;
        for ( symbol_length = 0; symbol_length < 255; ++symbol_length )
        {
          character = next_char_constant_char(literal_end);
          if ( literal_end[0] || asm_symbol_close == character )
            break;
          if ( at_symbol_start )
          {
            if ( (unsigned int)character >= 0x80
              || (lib_mb_cur_max <= 1 ? (identifier_start_class = *((unsigned short *)lib_pctype + character) & 0x103) : (identifier_start_class = lib_isctype(character, 259)), !identifier_start_class) )
            {
              if ( character != 95 && (unsigned char)identifier_extra_char != character )
                break;
            }
            at_symbol_start = 0;
          }
          else if ( (unsigned int)character >= 0x80
                 || (lib_mb_cur_max <= 1 ? (identifier_continue_class = *((unsigned short *)lib_pctype + character) & 0x107) : (identifier_continue_class = lib_isctype(character, 263)), !identifier_continue_class) )
          {
            if ( character != 95 && (unsigned char)identifier_extra_char != character )
              break;
          }
          identifier_text[symbol_length] = character;
        }
        if ( symbol_length == 255 || literal_end[0] || asm_symbol_close != character )
        {
          current_text_record = append_asm_text_char(current_text_record, asm_symbol_open);
          for ( copied_character = 0; symbol_length > copied_character; ++copied_character )
            current_text_record = append_asm_text_char(current_text_record, identifier_text[copied_character]);
          if ( symbol_length != 255 && !literal_end[0] )
            current_text_record = append_asm_text_char(current_text_record, character);
        }
        else
        {
          identifier_text[symbol_length] = 0;
          resolved_symbol = ccm_find_internal_symbol(0);
          if ( resolved_symbol )
            current_text_record = split_asm_text_record(current_text_record, resolved_symbol);
          else
            report_error_with_text(str_undeclared_symbol, (int)identifier_text);
        }
        ccm_restore_diagnostic_text(identifier_text, saved_identifier);
        if ( literal_end[0] )
          break;
      }
    }
    if ( asm_symbol_escape && asm_symbol_escape == previous_character )
      current_text_record = append_asm_text_char(current_text_record, previous_character);
    if ( next_token() != TOKEN_COMMA )
    {
      unget_token();
      break;
    }
    current_text_record = append_asm_text_char(current_text_record, 10);
  }
  if ( !no_strings )
  {
    current_text_record = terminate_counted_text(current_text_record);
    if ( !no_action )
      add_asm_action(current_block, first_text_record, current_text_record);
  }
  return expect_token(TOKEN_RIGHT_PAREN);
}
