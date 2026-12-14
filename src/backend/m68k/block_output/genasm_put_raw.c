#include "compiler_abi.h"
#include "inline_assembly.h"
#include "stream_io.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char asm_raw_marker_line_end[];
void genasm_put_raw(const char *raw_text, unsigned char *any_written, unsigned char *line_begun, char raw_mode)
{
  char raw_char;

  while ( 1 )
  {
    raw_char = *raw_text++;
    if ( !raw_char )
      break;
    *any_written = 1;
    if ( raw_mode && !*line_begun )
    {
      stream_write_byte(asm_output, '!');
    }
    stream_write_byte(asm_output, raw_char);
    *line_begun = 1;
    if ( raw_char == '\n' )
    {
      *line_begun = 0;
      if ( raw_mode )
      {
        lib_fputs(asm_raw_marker_line_end, asm_output);
        *any_written = 0;
      }
    }
  }
}
