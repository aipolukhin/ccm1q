/* 00409c39 emit_string_data (READ: splits a string into kind 11 actions of at most 32 bytes) */
#include "ccm1q_raw.h"
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern SdsCompilerActionCandidate *__cdecl new_data_string_action(unsigned int, unsigned int, unsigned int) __asm__("FUN_00409efc");
extern void begin_char_constant(void) __asm__("FUN_0041aaad");
extern int __cdecl next_char_constant_char(_BYTE *) __asm__("FUN_0041ab29");
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern _UNKNOWN *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int C, int Type) __asm__("__isctype");
unsigned int __cdecl emit_string_data(int data_space, int alignment, int label_number, unsigned int byte_limit) __asm__("FUN_00409c39");

unsigned int __cdecl emit_string_data(int data_space, int alignment, int label_number, unsigned int byte_limit)
{
  int character_class; // [esp+Ch] [ebp-2Ch]
  size_t number_length; // [esp+14h] [ebp-24h]
  int character_width; // [esp+18h] [ebp-20h]
  unsigned int bytes_consumed; // [esp+1Ch] [ebp-1Ch]
  _BYTE literal_end[4]; // [esp+20h] [ebp-18h] BYREF
  SdsCompilerActionCandidate *data_action; // [esp+24h] [ebp-14h]
  int in_quotes; // [esp+28h] [ebp-10h]
  char *text_cursor; // [esp+2Ch] [ebp-Ch]
  int character; // [esp+30h] [ebp-8h]
  int text_length; // [esp+34h] [ebp-4h]

  character_width = char_type_width;
  bytes_consumed = 0;
  data_action = new_data_string_action(data_space, alignment, label_number);
  text_cursor = (char *)data_action->data_text_address_24;
  text_length = 0;
  in_quotes = 0;
  begin_char_constant();
  while ( 1 )
  {
    character = next_char_constant_char(literal_end);
    if ( literal_end[0] )
      break;
    character = fold_to_width(character, 8 * character_width, 0);
    if ( !byte_limit || bytes_consumed < byte_limit )
    {
      if ( text_length > 32 )
      {
        if ( in_quotes )
        {
          *text_cursor++ = 34;
          in_quotes = 0;
        }
        *text_cursor = 0;
        insert_action_before_tail((_DWORD *)current_block, (int)data_action, 0);
        data_action = new_data_string_action(data_space, 0, 0);
        text_cursor = (char *)data_action->data_text_address_24;
        text_length = 0;
      }
      if ( character_width != 1
        || (unsigned int)character >= 0x80
        || (lib_mb_cur_max <= 1 ? (character_class = *((_WORD *)lib_pctype + character) & 0x157) : (character_class = lib_isctype(character, 343)),
            !character_class || character == 92 || character == 36 || character == 34) )
      {
        if ( in_quotes )
        {
          *text_cursor++ = 34;
          ++text_length;
          in_quotes = 0;
        }
        if ( text_length )
        {
          *text_cursor++ = 44;
          ++text_length;
        }
        format_number(text_cursor, character, 0);
        number_length = lib_strlen(text_cursor);
        text_cursor += number_length;
        text_length += number_length;
      }
      else
      {
        if ( !in_quotes )
        {
          if ( text_length )
          {
            *text_cursor++ = 44;
            ++text_length;
          }
          *text_cursor++ = 34;
          ++text_length;
          in_quotes = 1;
        }
        *text_cursor++ = character;
        ++text_length;
      }
    }
    bytes_consumed += character_width;
  }
  if ( in_quotes )
  {
    *text_cursor++ = 34;
    ++text_length;
  }
  if ( !byte_limit || bytes_consumed < byte_limit )
  {
    bytes_consumed += character_width;
    if ( text_length )
      *text_cursor++ = 44;
    *text_cursor++ = 48;
  }
  *text_cursor = 0;
  insert_action_before_tail((_DWORD *)current_block, (int)data_action, 0);
  return bytes_consumed;
}
