/* 00419464 copy_source_lines (READ: source lines copied to the listing with ";" up to a line) */
#include "ccm1q_raw.h"
extern int __cdecl lib_filbuf(FILE *File) __asm__("__filbuf");
extern FILE *source_listing_stream __asm__("DAT_004a3a4c");
extern int listing_last_line __asm__("DAT_004a3a48");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
void __cdecl copy_source_lines(unsigned int wanted_line) __asm__("FUN_00419464");

void __cdecl copy_source_lines(unsigned int wanted_line)
{
  BOOL at_line_start; // [esp+Ch] [ebp-8h]
  int source_char; // [esp+10h] [ebp-4h]

  at_line_start = 1;
  if ( source_listing_stream && asm_output )
  {
    while ( wanted_line > listing_last_line )
    {
      if ( --source_listing_stream->_cnt < 0 )
        source_char = lib_filbuf(source_listing_stream);
      else
        source_char = *(unsigned __int8 *)source_listing_stream->_ptr++;
      if ( source_char == -1 || source_char == 26 )
      {
        listing_last_line = -1;
        if ( !at_line_start )
        {
          if ( --asm_output->_cnt < 0 )
            lib_flsbuf(10, asm_output);
          else
            *asm_output->_ptr++ = 10;
        }
        break;
      }
      if ( source_char != 13 )
      {
        if ( at_line_start )
        {
          if ( --asm_output->_cnt < 0 )
            lib_flsbuf(59, asm_output);
          else
            *asm_output->_ptr++ = 59;
        }
        if ( --asm_output->_cnt < 0 )
          lib_flsbuf(source_char, asm_output);
        else
          *asm_output->_ptr++ = source_char;
        at_line_start = source_char == 10;
        if ( source_char == 10 )
          ++listing_last_line;
      }
    }
    check_output_stream((int)source_listing_stream);
    check_output_stream((int)asm_output);
  }
}
