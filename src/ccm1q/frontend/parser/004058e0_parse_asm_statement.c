/* 004058e0 parse_asm_statement (READ: reads string tokens (58) into the asm text, "missing string"; calls add_asm_action) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
extern _DWORD __cdecl new_asm_text_record(char) __asm__("FUN_00405dac");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_missing_string[] __asm__("s_missing_string_004a16a8");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl unget_token(void) __asm__("FUN_0041a869");
extern void begin_char_constant(void) __asm__("FUN_0041aaad");
extern int __cdecl next_char_constant_char(_BYTE *) __asm__("FUN_0041ab29");
extern _DWORD __cdecl append_asm_text_char(unsigned int, char) __asm__("FUN_00405df4");
extern char asm_symbol_escape __asm__("DAT_004a7b70");
extern char asm_symbol_open __asm__("DAT_004a7b6c");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char asm_symbol_close __asm__("DAT_004a7b74");
extern char identifier_extra_char __asm__("DAT_004b54ac");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern _UNKNOWN *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int C, int Type) __asm__("__isctype");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern _DWORD __cdecl split_asm_text_record(unsigned int, int) __asm__("FUN_00405e89");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_undeclared_symbol[] __asm__("s_undeclared_symbol_'%s'_004a65d8");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern _DWORD __cdecl terminate_counted_text(unsigned int) __asm__("FUN_00405f2a");
extern SdsCompilerActionCandidate *__cdecl add_asm_action(int, unsigned int, unsigned int) __asm__("FUN_004083a1");
extern int current_block __asm__("DAT_004bd66c");
int __cdecl parse_asm_statement(char kind, int no_action) __asm__("FUN_004058e0");

int __cdecl parse_asm_statement(char kind, int no_action)
{
  int identifier_continue_class; // [esp+Ch] [ebp-38h]
  int identifier_start_class; // [esp+10h] [ebp-34h]
  int resolved_symbol; // [esp+18h] [ebp-2Ch]
  int copied_character; // [esp+1Ch] [ebp-28h]
  char *saved_identifier; // [esp+20h] [ebp-24h]
  int symbol_length; // [esp+24h] [ebp-20h]
  char at_symbol_start; // [esp+28h] [ebp-1Ch]
  int previous_character; // [esp+2Ch] [ebp-18h]
  _BYTE literal_end[4]; // [esp+30h] [ebp-14h] BYREF
  int character; // [esp+34h] [ebp-10h]
  char no_strings; // [esp+38h] [ebp-Ch]
  unsigned int first_text_record; // [esp+3Ch] [ebp-8h]
  unsigned int current_text_record; // [esp+40h] [ebp-4h]

  expect_token(13);
  if ( next_token() == 58 )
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
  while ( next_token() == 58 )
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
              || (lib_mb_cur_max <= 1 ? (identifier_start_class = *((_WORD *)lib_pctype + character) & 0x103) : (identifier_start_class = lib_isctype(character, 259)), !identifier_start_class) )
            {
              if ( character != 95 && (unsigned __int8)identifier_extra_char != character )
                break;
            }
            at_symbol_start = 0;
          }
          else if ( (unsigned int)character >= 0x80
                 || (lib_mb_cur_max <= 1 ? (identifier_continue_class = *((_WORD *)lib_pctype + character) & 0x107) : (identifier_continue_class = lib_isctype(character, 263)), !identifier_continue_class) )
          {
            if ( character != 95 && (unsigned __int8)identifier_extra_char != character )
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
    if ( next_token() != 44 )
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
  return expect_token(14);
}
