#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_rputs[];
/* The forward and reverse passes share these two original 0x400-byte halves. */
extern char rputs_workspace[0x800];
extern char rputs_pending[0x400];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern int __cdecl ccm_copy_backward(char *destination, const char *source);
extern char *__cdecl ccm_find_char_backward(char *, char);
extern int __cdecl select_section(int);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern int __cdecl check_output_stream(int);
extern int __cdecl flush_stream(FILE *Stream);
int __cdecl rputs(const char *rputs_text, FILE *stream);

int __cdecl rputs(const char *rputs_text, FILE *stream)
{
  int result;
  const char *read_at;
  char *back_at;
  int at_line_start;
  char *forward_at;
  char *forward_tail;
  char *backward_at;
  char *pending_end;
  char *backward_pending_at;
  int brace_depth;
  int forward_char;
  int backward_char;
  int backward_segment_char;
  int out_char;
  int skipped_char;
  char *out_at;

  char *const backward_pending = rputs_pending + sizeof(rputs_pending) - 1;

  if ( compiler_options.trace_instruction_selection )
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
  result = compiler_options.flush_each_assembly_line;
  if ( compiler_options.flush_each_assembly_line )
    return flush_stream(stream);
  return result;
}
