#include "compiler_abi.h"

extern int source_position_stack[];
extern int source_position_depth;
extern int current_character_line;
extern int current_source_line;
int lib_filbuf(FILE *File);
extern FILE *physical_source_stream;
extern int source_at_line_start;
int lib_ungetc(int Character, FILE *Stream);
int ccm_pragma_warning(char *Source);
extern char missing_final_newline_warning[];
int src_push(int);
int source_getc(void)
{
  int character;
  int following;

  if ( source_position_depth )
  {
    return source_position_stack[--source_position_depth];
  }
  else
  {
    while ( 1 )
    {
      current_character_line = current_source_line;
      if ( --physical_source_stream->_cnt < 0 )
        character = lib_filbuf(physical_source_stream);
      else
        character = *(unsigned char *)physical_source_stream->_ptr++;
      if ( character == -1 )
        break;
      if ( character == 10 )
      {
        ++current_source_line;
        source_at_line_start = 1;
        return character;
      }
      if ( character != 92 )
      {
        source_at_line_start = 0;
        return character;
      }
      if ( --physical_source_stream->_cnt < 0 )
        following = lib_filbuf(physical_source_stream);
      else
        following = *(unsigned char *)physical_source_stream->_ptr++;
      if ( following != 10 )
      {
        lib_ungetc(following, physical_source_stream);
        source_at_line_start = 0;
        return character;
      }
      ++current_source_line;
    }
    if ( !source_at_line_start )
    {
      ccm_pragma_warning(missing_final_newline_warning);
      src_push(-1);
      character = 10;
      ++current_source_line;
      ++current_character_line;
    }
    return character;
  }
}
