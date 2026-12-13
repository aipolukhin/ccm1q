#include "compiler_abi.h"
extern int ccm1q_ref_source_position_stack_storage[];
extern int ccm1q_ref_source_position_depth_storage;
extern int ccm1q_ref_current_character_line_storage;
extern int ccm1q_ref_current_source_line_storage;
extern int __cdecl lib_filbuf(FILE *File);
extern FILE *physical_source_stream;
extern int source_at_line_start;
extern int __cdecl lib_ungetc(int Character, FILE *Stream);
extern int __cdecl ccm_pragma_warning(char *Source);
extern char ccm1q_ref_text_missing_newline[];
extern int __cdecl src_push(int);
int source_getc();

int source_getc()
{
  int character;
  int following;

  if ( ccm1q_ref_source_position_depth_storage )
  {
    return ccm1q_ref_source_position_stack_storage[--ccm1q_ref_source_position_depth_storage];
  }
  else
  {
    while ( 1 )
    {
      ccm1q_ref_current_character_line_storage = ccm1q_ref_current_source_line_storage;
      if ( --physical_source_stream->_cnt < 0 )
        character = lib_filbuf(physical_source_stream);
      else
        character = *(unsigned char *)physical_source_stream->_ptr++;
      if ( character == -1 )
        break;
      if ( character == 10 )
      {
        ++ccm1q_ref_current_source_line_storage;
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
      ++ccm1q_ref_current_source_line_storage;
    }
    if ( !source_at_line_start )
    {
      ccm_pragma_warning(ccm1q_ref_text_missing_newline);
      src_push(-1);
      character = 10;
      ++ccm1q_ref_current_source_line_storage;
      ++ccm1q_ref_current_character_line_storage;
    }
    return character;
  }
}
