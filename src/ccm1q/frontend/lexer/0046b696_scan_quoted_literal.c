/* 0046b696 scan_quoted_literal (READ: a quoted literal: 'L' when wide, the quote, the characters to the closing quote (escapes kept with their backslash) appended to the token text; a newline the error (unless DAT_004a26a4), pushed back and taken as the end; an empty character literal the error) */
#include "ccm1q_raw.h"
extern int current_token __asm__("DAT_004bd134");
extern int token_text_end __asm__("DAT_004bd12c");
extern char __cdecl spill_token_text(char a1) __asm__("FUN_0046b427");
extern int token_text_room __asm__("DAT_004bd130");
extern int source_getc() __asm__("FUN_004197dc");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_illegal_newline_in_character_or_s[] __asm__("s_illegal_newline_in_character_or_s_004a0080");
extern char ccm1q_ref_004a26a4 __asm__("DAT_004a26a4");
extern int __cdecl src_push(int a1) __asm__("FUN_00419975");
extern char str_empty_character_literal[] __asm__("s_empty_character_literal_004acb14");
int __cdecl scan_quoted_literal(int unused, int quote, int wide) __asm__("FUN_0046b696");

int __cdecl scan_quoted_literal(int unused, int quote, int wide)
{
  int result; // eax
  int next_char; // [esp+Ch] [ebp-8h]
  int nonempty; // [esp+10h] [ebp-4h]

  nonempty = 0;
  if ( wide )
  {
    ++*(_WORD *)(current_token + 2);
    if ( --token_text_room )
      *(_BYTE *)token_text_end++ = 76;
    else
      spill_token_text(76);
  }
  ++*(_WORD *)(current_token + 2);
  if ( --token_text_room )
    *(_BYTE *)token_text_end++ = quote;
  else
    spill_token_text(quote);
  while ( 1 )
  {
    while ( 1 )
    {
      next_char = source_getc();
      if ( next_char != 92 )
        break;
      next_char = source_getc();
      if ( next_char == 10 )
        break;
      ++*(_WORD *)(current_token + 2);
      if ( --token_text_room )
        *(_BYTE *)token_text_end++ = 92;
      else
        spill_token_text(92);
      ++*(_WORD *)(current_token + 2);
      if ( --token_text_room )
        *(_BYTE *)token_text_end++ = next_char;
      else
        spill_token_text(next_char);
      nonempty = 1;
    }
    ++*(_WORD *)(current_token + 2);
    if ( --token_text_room )
      *(_BYTE *)token_text_end++ = next_char;
    else
      spill_token_text(next_char);
    if ( next_char == 10 )
    {
      if ( !ccm1q_ref_004a26a4 )
        ccm_raw_template_message(str_illegal_newline_in_character_or_s);
      src_push(10);
      next_char = quote;
    }
    result = next_char;
    if ( quote == next_char )
      break;
    nonempty = 1;
  }
  if ( quote == 39 && !nonempty )
    return ccm_raw_template_message(str_empty_character_literal);
  return result;
}
