#include "compiler_abi.h"
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char asm_raw_marker_line_end[];
int __cdecl genasm_put_raw(char *raw_text, unsigned char *any_written, unsigned char *line_begun, char raw_mode);

int __cdecl genasm_put_raw(char *raw_text, unsigned char *any_written, unsigned char *line_begun, char raw_mode)
{
  int result;
  char raw_char;

  while ( 1 )
  {
    raw_char = *raw_text++;
    result = raw_char;
    if ( !raw_char )
      break;
    *any_written = 1;
    if ( raw_mode && !*line_begun )
    {
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(33, asm_output);
      else
        *asm_output->_ptr++ = 33;
    }
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(raw_char, asm_output);
    else
      *asm_output->_ptr++ = raw_char;
    *line_begun = 1;
    if ( raw_char == 10 )
    {
      *line_begun = 0;
      if ( raw_mode )
      {
        lib_fputs(asm_raw_marker_line_end, asm_output);
        *any_written = 0;
      }
    }
  }
  return result;
}
