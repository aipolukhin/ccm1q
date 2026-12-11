/* 0046f698 rputs (BINARY_PREFIX: strings rputs - ...) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_rputs[] __asm__("s_rputs:_%s_004acf3c");
extern char opt_37 __asm__("DAT_004be677");
/* The forward and reverse passes share these two original 0x400-byte halves. */
extern char rputs_workspace[0x800] __asm__("DAT_004b8c50");
extern char rputs_pending[0x400] __asm__("DAT_004b9458");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern int __cdecl ccm_copy_backward(char *destination, const char *source) __asm__("FUN_0046fab8");
extern char *__cdecl ccm_find_char_backward(char *, char) __asm__("FUN_0046faef");
extern int __cdecl select_section(int a1) __asm__("FUN_00454ad8");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern char opt_5d __asm__("DAT_004be69d");
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
int __cdecl rputs(const char *rputs_text, FILE *stream) __asm__("FUN_0046f698");

int __cdecl rputs(const char *rputs_text, FILE *stream)
{
  int result; // eax
  const char *read_at; // [esp+Ch] [ebp-18h]
  char *back_at; // [esp+Ch] [ebp-18h]
  BOOL at_line_start; // [esp+10h] [ebp-14h]
  char *forward_at; // [esp+14h] [ebp-10h]
  char *forward_tail; // [esp+14h] [ebp-10h]
  char *backward_at; // [esp+14h] [ebp-10h]
  char *pending_end; // [esp+18h] [ebp-Ch]
  char *backward_pending_at; // [esp+18h] [ebp-Ch]
  int brace_depth; // [esp+1Ch] [ebp-8h]
  int forward_char; // [esp+20h] [ebp-4h]
  int backward_char; // [esp+20h] [ebp-4h]
  int backward_segment_char; // [esp+20h] [ebp-4h]
  int out_char; // [esp+20h] [ebp-4h]
  int skipped_char; // [esp+20h] [ebp-4h]
  char *out_at; // [esp+2Ch] [ebp+8h]

  char *const backward_pending = rputs_pending + sizeof(rputs_pending) - 1;

  if ( opt_37 )
    lib_printf(str_rputs, rputs_text);
  rputs_pending[0] = 0;
  rputs_workspace[0] = 0;
  forward_at = rputs_workspace + 1;
  at_line_start = 1;
  read_at = rputs_text;
  while ( 1 )
  {
    forward_char = *read_at++;
    if ( !forward_char )
      break;
    *forward_at++ = forward_char;
    if ( forward_char == 39 )
    {
      --forward_at;
      if ( at_line_start )
      {
        lib_strcpy(forward_at, rputs_pending);
        forward_at = lib_strchr(forward_at, 0);
        rputs_pending[0] = 0;
      }
      else
      {
        for ( pending_end = lib_strchr(rputs_pending, 0); ; ++pending_end )
        {
          forward_char = *read_at++;
          if ( !forward_char || forward_char == 39 )
            break;
          *pending_end = forward_char;
        }
        *pending_end = 0;
      }
    }
    at_line_start = forward_char == 10;
  }
  *forward_at = 10;
  forward_tail = forward_at + 1;
  lib_strcpy(forward_tail, rputs_pending);
  back_at = lib_strchr(forward_tail, 0);
  *backward_pending = 0;
  backward_at = rputs_workspace + sizeof(rputs_workspace) - 1;
  *backward_at = 0;
  while ( 1 )
  {
    backward_char = *--back_at;
    if ( !*back_at )
      break;
    *--backward_at = backward_char;
    if ( backward_char == 96 )
    {
      ++backward_at;
      if ( *(back_at - 1) == 10 )
      {
        ccm_copy_backward(backward_at - 1, backward_pending);
        backward_at = ccm_find_char_backward(backward_at, 0) + 1;
        *backward_pending = 0;
      }
      else
      {
        for ( backward_pending_at = ccm_find_char_backward(backward_pending, 0) + 1; ; *backward_pending_at = backward_segment_char )
        {
          backward_segment_char = *--back_at;
          if ( !*back_at || backward_segment_char == 96 )
            break;
          --backward_pending_at;
        }
        *(backward_pending_at - 1) = 0;
      }
    }
  }
  ccm_copy_backward(backward_at - 1, backward_pending);
  out_at = ccm_find_char_backward(backward_at, 0) + 1;
  select_section(0);
  while ( 1 )
  {
    out_char = *out_at;
    if ( !*out_at )
      break;
    if ( out_char == 94 )
    {
      brace_depth = 0;
      while ( 1 )
      {
        skipped_char = *++out_at;
        if ( !*out_at )
          break;
        if ( skipped_char == 123 )
        {
          ++brace_depth;
        }
        else
        {
          if ( skipped_char == 125 && --brace_depth < 0 )
            break;
          if ( skipped_char == 94 && !brace_depth )
            break;
        }
      }
      if ( !*out_at )
        break;
    }
    else if ( out_char != 123 && out_char != 125 )
    {
      if ( out_char == 36 )
      {
        if ( out_at[1] == 40 )
        {
          ++out_at;
          out_char = 123;
        }
        else if ( out_at[1] == 41 )
        {
          ++out_at;
          out_char = 125;
        }
      }
      else if ( out_char == 1 )
      {
        out_char = 96;
      }
      if ( --stream->_cnt < 0 )
        lib_flsbuf(out_char, stream);
      else
        *stream->_ptr++ = out_char;
    }
    ++out_at;
  }
  if ( --stream->_cnt < 0 )
    lib_flsbuf(10, stream);
  else
    *stream->_ptr++ = 10;
  check_output_stream((int)stream);
  result = opt_5d;
  if ( opt_5d )
    return flush_stream(stream);
  return result;
}
