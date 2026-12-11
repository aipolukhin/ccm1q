/* 0046bc87 skip_white_and_comments (READ: the scanner's white space and comment automaton (block, nested-start warning, line comments when allowed) ending in a newline token (55) or a blank token (56)) */
#include "ccm1q_raw.h"
extern int source_getc() __asm__("FUN_004197dc");
extern BOOL line_comments_allowed() __asm__("FUN_00418bd2");
extern int __cdecl src_push(int a1) __asm__("FUN_00419975");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern _UNKNOWN *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int C, int Type) __asm__("__isctype");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern int source_char_line() __asm__("FUN_004197ac");
extern int __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern const char ccm1q_ref_004a00e8 __asm__("DAT_004a00e8");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_comment_not_terminated[] __asm__("s_comment_not_terminated_004a00d0");
extern int current_token __asm__("DAT_004bd134");
extern int token_text_end __asm__("DAT_004bd12c");
extern char __cdecl spill_token_text(char a1) __asm__("FUN_0046b427");
extern int token_text_room __asm__("DAT_004bd130");
extern int newline_seen __asm__("DAT_004acae0");
extern char *__cdecl finish_token_text(__int16 a1) __asm__("FUN_0046b4e3");
__int16 __cdecl skip_white_and_comments(int unused, int first_char, int stop_at_newline) __asm__("FUN_0046bc87");

__int16 __cdecl skip_white_and_comments(int unused, int first_char, int stop_at_newline)
{
  int state; // [esp+14h] [ebp-Ch]
  int lookahead; // [esp+18h] [ebp-8h]
  int saw_newline; // [esp+1Ch] [ebp-4h]
  unsigned int next_char; // [esp+2Ch] [ebp+Ch]

  saw_newline = 0;
  state = 0;
  if ( first_char == 10 )
  {
    saw_newline = 1;
    if ( stop_at_newline )
      goto LABEL_50;
  }
  if ( first_char == 99 )
    state = 1;
  if ( first_char == 67 )
    state = 4;
  while ( 2 )
  {
    next_char = source_getc();
    switch ( state )
    {
      case 0:
        if ( next_char != 10 || (saw_newline = 1, !stop_at_newline) )
        {
          if ( next_char == 47 )
          {
            lookahead = source_getc();
            if ( lookahead == 42 )
            {
              state = 1;
              continue;
            }
            if ( lookahead == 47 && line_comments_allowed() )
            {
              state = 4;
              continue;
            }
            src_push(lookahead);
          }
          if ( next_char < 0x80 )
          {
            if ( lib_mb_cur_max <= 1 ? *((_WORD *)lib_pctype + next_char) & 8 : lib_isctype(next_char, 8) )
              continue;
          }
          goto LABEL_49;
        }
        goto LABEL_50;
      case 1:
        switch ( next_char )
        {
          case 0xFFFFFFFF:
            goto LABEL_48;
          case 0x2Fu:
            state = 2;
            break;
          case 0x2Au:
            state = 3;
            break;
        }
        continue;
      case 2:
        if ( next_char == -1 )
          goto LABEL_48;
        if ( next_char == 42 )
        {
          diagnostic_position = source_char_line();
          ccm_pragma_warning((char *)&ccm1q_ref_004a00e8);
          state = 3;
        }
        else if ( next_char != 47 )
        {
          state = 1;
        }
        continue;
      case 3:
        if ( next_char != -1 )
        {
          if ( next_char == 47 )
          {
            state = 0;
          }
          else if ( next_char != 42 )
          {
            state = 1;
          }
          continue;
        }
LABEL_48:
        diagnostic_position = source_char_line();
        ccm_raw_template_message(str_comment_not_terminated);
LABEL_49:
        src_push(next_char);
LABEL_50:
        if ( saw_newline )
        {
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = 10;
          else
            spill_token_text(10);
          newline_seen = 1;
          finish_token_text(55);
          return 55;
        }
        else
        {
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = 32;
          else
            spill_token_text(32);
          finish_token_text(56);
          return 56;
        }
      case 4:
        if ( next_char == -1 )
          goto LABEL_49;
        if ( next_char != 10 )
          continue;
        saw_newline = 1;
        if ( stop_at_newline )
          goto LABEL_50;
        state = 0;
        continue;
    }
  }
}
