/* 0046c252. Scan the next token into its source record. Ordinary and wide literals share the
 * text writers. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern _UNKNOWN pushed_back_token __asm__("DAT_004b8be8");
extern int token_pushed_back __asm__("DAT_004acae4");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern int source_getc() __asm__("FUN_004197dc");
extern int source_char_line() __asm__("FUN_004197ac");
extern SdsScannedTokenText *__cdecl start_token(SdsScannedTokenText *token, int line) __asm__("FUN_0046b3ab");
extern int previous_token_line __asm__("DAT_004acae8");
extern int current_token_line __asm__("DAT_004acaec");
extern char *__cdecl finish_token_text(__int16 a1) __asm__("FUN_0046b4e3");
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern _UNKNOWN *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int C, int Type) __asm__("__isctype");
extern int __cdecl copy_white_and_comments(int first_character) __asm__("FUN_0046b864");
extern __int16 __cdecl skip_white_and_comments(int a1, int C, int a3) __asm__("FUN_0046bc87");
extern BOOL line_comments_allowed() __asm__("FUN_00418bd2");
extern int __cdecl src_push(int a1) __asm__("FUN_00419975");
extern int newline_seen __asm__("DAT_004acae0");
extern int __cdecl scan_quoted_literal(int a1, int a2, int a3) __asm__("FUN_0046b696");
extern char __cdecl copy_quoted_literal(const ccm1q_scanner_token_view *token, int delimiter, int wide_literal) __asm__("FUN_0046b58a");
extern int current_token __asm__("DAT_004bd134");
extern int token_text_end __asm__("DAT_004bd12c");
extern char __cdecl spill_token_text(char a1) __asm__("FUN_0046b427");
extern int token_text_room __asm__("DAT_004bd130");
extern char identifier_extra_char __asm__("DAT_004b54ac");
extern __int16 __cdecl scan_number_token(int a1, char C) __asm__("FUN_0046c0db");
extern int __cdecl copy_number_text(const ccm1q_scanner_token_view *token, int first_character) __asm__("FUN_0046bfbe");
extern char scanning_header_name __asm__("DAT_004a3a5c");
extern int dialect_option() __asm__("FUN_00418bbb");
extern void __cdecl out_token(_DWORD *token) __asm__("FUN_00419cf8");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_illegal_newline_in_header_file_n[] __asm__("s_illegal_newline_in_header_file_n_004a00a8");
__int16 __cdecl ccm_scan_token(_DWORD *token, int mode) __asm__("FUN_0046c252");

__int16 __cdecl ccm_scan_token(_DWORD *token, int mode)
{
  int line; // eax
  int digit_class; // [esp+18h] [ebp-20h]
  int letter_class; // [esp+20h] [ebp-18h]
  char closer; // [esp+28h] [ebp-10h]
  unsigned int ch; // [esp+2Ch] [ebp-Ch]
  int colon_next; // [esp+2Ch] [ebp-Ch]
  int hash_next; // [esp+2Ch] [ebp-Ch]
  int dot_next; // [esp+2Ch] [ebp-Ch]
  int dot_third; // [esp+2Ch] [ebp-Ch]
  int after_slash; // [esp+30h] [ebp-8h]
  int after_l; // [esp+30h] [ebp-8h]
  unsigned int after_dot; // [esp+30h] [ebp-8h]
  int after_op; // [esp+30h] [ebp-8h]
  int after_arrow; // [esp+30h] [ebp-8h]
  __int16 saved_code; // [esp+34h] [ebp-4h]
  __int16 white_code; // [esp+34h] [ebp-4h]
  __int16 token_code; // [esp+34h] [ebp-4h]

  if ( token_pushed_back )
  {
    qmemcpy(token, &pushed_back_token, 0x38u);
    saved_code = *(_WORD *)token;
    token_pushed_back = 0;
    if ( (mode != 1 || saved_code != 56 && saved_code != 55) && (mode != 2 || saved_code != 56) )
    {
      diagnostic_position = token[1];
      return saved_code;
    }
  }
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
LABEL_9:
        ch = source_getc();
        line = source_char_line();
        start_token((SdsScannedTokenText *)token, line);
        previous_token_line = current_token_line;
        current_token_line = token[1];
        diagnostic_position = token[1];
        if ( ch == -1 )
        {
          finish_token_text(63);
          return 63;
        }
        if ( ch >= 0x80 )
          goto LABEL_26;
        if ( !(lib_mb_cur_max <= 1 ? *((_WORD *)lib_pctype + ch) & 8 : lib_isctype(ch, 8)) )
          goto LABEL_26;
        while ( 1 )
        {
          while ( 1 )
          {
            if ( !mode )
            {
              copy_white_and_comments(ch);
              goto LABEL_9;
            }
            white_code = skip_white_and_comments((int)token, ch, mode != 1);
            switch ( mode )
            {
              case 1:
                goto LABEL_9;
              case 2:
                if ( white_code == 55 )
                  return 55;
                goto LABEL_9;
              case 3:
                return white_code;
            }
LABEL_26:
            if ( ch != 47 )
              goto LABEL_33;
            after_slash = source_getc();
            if ( after_slash != 42 )
              break;
            ch = 99;
          }
          if ( !line_comments_allowed() || after_slash != 47 )
            break;
          ch = 67;
        }
        src_push(after_slash);
LABEL_33:
        newline_seen = 0;
        if ( ch != 76 )
          goto LABEL_40;
        after_l = source_getc();
        if ( after_l != 34 && after_l != 39 )
          break;
        if ( mode )
        {
          scan_quoted_literal((int)token, after_l, 1);
          finish_token_text((char)(59 - (after_l == 34)));
          return *(_WORD *)token;
        }
        copy_quoted_literal((const ccm1q_scanner_token_view *)token, after_l, 1);
      }
      src_push(after_l);
LABEL_40:
      if ( ch < 0x80 && (lib_mb_cur_max <= 1 ? (letter_class = *((_WORD *)lib_pctype + ch) & 0x103) : (letter_class = lib_isctype(ch, 259)), letter_class)
        || ch == 95
        || (unsigned __int8)identifier_extra_char == ch )
      {
        do
        {
          do
          {
            ++*(_WORD *)(current_token + 2);
            if ( --token_text_room )
              *(_BYTE *)token_text_end++ = ch;
            else
              spill_token_text(ch);
            ch = source_getc();
            if ( ch >= 0x80 )
              break;
          }
          while ( lib_mb_cur_max <= 1 ? *((_WORD *)lib_pctype + ch) & 0x107 : lib_isctype(ch, 263) );
        }
        while ( ch == 95 || (unsigned __int8)identifier_extra_char == ch );
        src_push(ch);
        finish_token_text(57);
        return 57;
      }
      if ( ch != 46
        || (after_dot = source_getc(), src_push(after_dot), after_dot >= 0x80)
        || (lib_mb_cur_max <= 1 ? (digit_class = *((_WORD *)lib_pctype + after_dot) & 4) : (digit_class = lib_isctype(after_dot, 4)), !digit_class) )
      {
        if ( ch >= 0x80 )
          break;
        if ( !(lib_mb_cur_max <= 1 ? *((_WORD *)lib_pctype + ch) & 4 : lib_isctype(ch, 4)) )
          break;
      }
      if ( mode )
        return scan_number_token((int)token, ch);
      copy_number_text((const ccm1q_scanner_token_view *)token, ch);
    }
    if ( scanning_header_name && (ch == 34 || ch == 60) )
      break;
    if ( ch == 34 || ch == 39 )
    {
      if ( mode )
      {
        scan_quoted_literal((int)token, ch, 0);
        finish_token_text((char)(59 - (ch == 34)));
        return *(_WORD *)token;
      }
      copy_quoted_literal((const ccm1q_scanner_token_view *)token, ch, 0);
    }
    else
    {
      ++*(_WORD *)(current_token + 2);
      if ( --token_text_room )
        *(_BYTE *)token_text_end++ = ch;
      else
        spill_token_text(ch);
      switch ( ch )
      {
        case '!':
          token_code = 12;
          goto LABEL_175;
        case '#':
          hash_next = source_getc();
          if ( hash_next == 35 )
          {
            ++*(_WORD *)(current_token + 2);
            if ( --token_text_room )
              *(_BYTE *)token_text_end++ = 35;
            else
              spill_token_text(35);
            token_code = 48;
            finish_token_text(48);
          }
          else
          {
            src_push(hash_next);
            token_code = 47;
            finish_token_text(47);
          }
          goto LABEL_185;
        case '%':
          token_code = 9;
          goto LABEL_175;
        case '&':
          token_code = 5;
          goto LABEL_163;
        case '(':
          token_code = 13;
          finish_token_text(13);
          goto LABEL_185;
        case ')':
          token_code = 14;
          finish_token_text(14);
          goto LABEL_185;
        case '*':
          token_code = 7;
          goto LABEL_175;
        case '+':
          token_code = 3;
          goto LABEL_163;
        case ',':
          token_code = 44;
          finish_token_text(44);
          goto LABEL_185;
        case '-':
          token_code = 4;
          after_op = source_getc();
          if ( after_op != 62 )
            goto LABEL_164;
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = 62;
          else
            spill_token_text(62);
          if ( dialect_option() )
          {
            after_arrow = source_getc();
            if ( after_arrow == 42 )
            {
              ++*(_WORD *)(current_token + 2);
              if ( --token_text_room )
                *(_BYTE *)token_text_end++ = 42;
              else
                spill_token_text(42);
              token_code = 52;
              finish_token_text(52);
            }
            else
            {
              src_push(after_arrow);
              token_code = 31;
              finish_token_text(31);
            }
          }
          else
          {
            token_code = 31;
            finish_token_text(31);
          }
          goto LABEL_185;
        case '.':
          token_code = 29;
          dot_next = source_getc();
          if ( dot_next == 42 && dialect_option() )
          {
            ++*(_WORD *)(current_token + 2);
            if ( --token_text_room )
              *(_BYTE *)token_text_end++ = 42;
            else
              spill_token_text(42);
            token_code = 51;
            finish_token_text(51);
            goto LABEL_185;
          }
          if ( dot_next != 46 )
          {
            src_push(dot_next);
            goto LABEL_184;
          }
          dot_third = source_getc();
          if ( dot_third != 46 )
          {
            src_push(dot_third);
            src_push(46);
LABEL_184:
            finish_token_text(token_code);
            goto LABEL_185;
          }
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = 46;
          else
            spill_token_text(46);
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = 46;
          else
            spill_token_text(46);
          token_code = 30;
          finish_token_text(30);
LABEL_185:
          if ( mode || token_code == 47 )
            return token_code;
          out_token(token);
          break;
        case '/':
          token_code = 8;
          goto LABEL_175;
        case ':':
          if ( dialect_option() )
          {
            colon_next = source_getc();
            if ( colon_next == 58 )
            {
              ++*(_WORD *)(current_token + 2);
              if ( --token_text_room )
                *(_BYTE *)token_text_end++ = 58;
              else
                spill_token_text(58);
              token_code = 53;
              finish_token_text(53);
            }
            else
            {
              src_push(colon_next);
              token_code = 43;
              finish_token_text(43);
            }
          }
          else
          {
            token_code = 43;
            finish_token_text(43);
          }
          goto LABEL_185;
        case ';':
          token_code = 32;
          finish_token_text(32);
          goto LABEL_185;
        case '<':
          token_code = 1;
          goto LABEL_142;
        case '=':
          token_code = 11;
          goto LABEL_175;
        case '>':
          token_code = 2;
LABEL_142:
          after_op = source_getc();
          if ( after_op != ch )
            goto LABEL_176;
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = ch;
          else
            spill_token_text(ch);
          token_code += 32;
LABEL_175:
          after_op = source_getc();
LABEL_176:
          if ( after_op == 61 )
          {
            ++*(_WORD *)(current_token + 2);
            if ( --token_text_room )
              *(_BYTE *)token_text_end++ = 61;
            else
              spill_token_text(61);
            token_code += 16;
          }
          else
          {
            src_push(after_op);
          }
          goto LABEL_184;
        case '?':
          token_code = 42;
          finish_token_text(42);
          goto LABEL_185;
        case '[':
          token_code = 15;
          finish_token_text(15);
          goto LABEL_185;
        case ']':
          token_code = 16;
          finish_token_text(16);
          goto LABEL_185;
        case '^':
          token_code = 10;
          goto LABEL_175;
        case '{':
          token_code = 39;
          finish_token_text(39);
          goto LABEL_185;
        case '|':
          token_code = 6;
LABEL_163:
          after_op = source_getc();
LABEL_164:
          if ( after_op != ch )
            goto LABEL_176;
          ++*(_WORD *)(current_token + 2);
          if ( --token_text_room )
            *(_BYTE *)token_text_end++ = after_op;
          else
            spill_token_text(after_op);
          token_code += 32;
          goto LABEL_184;
        case '}':
          token_code = 40;
          finish_token_text(40);
          goto LABEL_185;
        case '~':
          token_code = 41;
          finish_token_text(41);
          goto LABEL_185;
        default:
          token_code = 62;
          finish_token_text(62);
          goto LABEL_185;
      }
    }
  }
  if ( ch == 34 )
    closer = 34;
  else
    closer = 62;
  ++*(_WORD *)(current_token + 2);
  if ( !--token_text_room )
    goto LABEL_80;
  *(_BYTE *)token_text_end++ = ch;
  while ( 1 )
  {
    ch = source_getc();
    if ( closer == ch )
      break;
    if ( ch == 10 )
    {
      ccm_raw_template_message(str_illegal_newline_in_header_file_n);
      src_push(10);
      break;
    }
    ++*(_WORD *)(current_token + 2);
    if ( --token_text_room )
      *(_BYTE *)token_text_end++ = ch;
    else
LABEL_80:
      spill_token_text(ch);
  }
  ++*(_WORD *)(current_token + 2);
  if ( --token_text_room )
    *(_BYTE *)token_text_end++ = closer;
  else
    spill_token_text(closer);
  finish_token_text(61);
  return 61;
}
