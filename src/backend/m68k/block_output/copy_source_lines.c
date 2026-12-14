#include "compiler_abi.h"
#include "stream_io.h"
#include "driver_streams.h"

extern FILE *source_listing_stream;
extern int listing_last_line;
void copy_source_lines(unsigned int wanted_line)
{
  int at_line_start;
  int source_char;

  at_line_start = 1;
  if ( source_listing_stream && asm_output )
  {
    while ( wanted_line > listing_last_line )
    {
      source_char = lib_fgetc(source_listing_stream);
      if ( source_char == -1 || source_char == 26 )
      {
        listing_last_line = -1;
        if ( !at_line_start )
        {
          stream_write_byte(asm_output, '\n');
        }
        break;
      }
      if ( source_char != 13 )
      {
        if ( at_line_start )
        {
          stream_write_byte(asm_output, ';');
        }
        stream_write_byte(asm_output, source_char);
        at_line_start = source_char == 10;
        if ( source_char == 10 )
          ++listing_last_line;
      }
    }
    check_stream_error(source_listing_stream);
    check_stream_error(asm_output);
  }
}
