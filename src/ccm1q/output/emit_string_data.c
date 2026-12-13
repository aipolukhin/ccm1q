#include "compiler_abi.h"
extern short char_type_width;
extern SdsAction *__cdecl new_data_string_action(unsigned int, unsigned int, unsigned int);
extern void begin_char_constant(void);
extern int __cdecl next_char_constant_char(unsigned char *);
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern size_t __cdecl lib_strlen(const char *Str);
extern int lib_mb_cur_max;
extern char *lib_pctype;
extern int __cdecl lib_isctype(int C, int Type);
unsigned int __cdecl emit_string_data(int data_space, int alignment, int label_number, unsigned int byte_limit);

unsigned int __cdecl emit_string_data(int data_space, int alignment, int label_number, unsigned int byte_limit)
{
  int character_class;
  size_t number_length;
  int character_width;
  unsigned int bytes_consumed;
  unsigned char literal_end[4];
  SdsAction *data_action;
  int in_quotes;
  char *text_cursor;
  int character;
  int text_length;

  character_width = char_type_width;
  bytes_consumed = 0;
  data_action = new_data_string_action(data_space, alignment, label_number);
  text_cursor = (char *)data_action->data_text_address;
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
        insert_action_before_tail((unsigned int *)current_block, (int)data_action, 0);
        data_action = new_data_string_action(data_space, 0, 0);
        text_cursor = (char *)data_action->data_text_address;
        text_length = 0;
      }
      if ( character_width != 1
        || (unsigned int)character >= 0x80
        || (lib_mb_cur_max <= 1 ? (character_class = *((unsigned short *)lib_pctype + character) & 0x157) : (character_class = lib_isctype(character, 343)),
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
  insert_action_before_tail((unsigned int *)current_block, (int)data_action, 0);
  return bytes_consumed;
}
