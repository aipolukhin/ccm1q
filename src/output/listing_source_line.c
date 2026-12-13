#include "compiler_abi.h"
extern char source_listing_open;
extern int listing_line_offset;
extern SdsAction *__cdecl add_listing_line(unsigned int);
extern int listing_last_line;
extern FILE *asm_output;
SdsAction *__cdecl listing_source_line(unsigned int source_line);

SdsAction *__cdecl listing_source_line(unsigned int source_line)
{
  SdsAction *result;

  result = (SdsAction *)source_listing_open;
  if ( source_listing_open && asm_output )
  {
    if ( source_line != -1 )
      source_line += listing_line_offset;
    result = (SdsAction *)source_line;
    if ( listing_last_line < source_line )
      return add_listing_line(source_line);
  }
  return result;
}
