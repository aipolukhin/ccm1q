#include "compiler_abi.h"
#include "driver_streams.h"
#include "listing_text.h"

extern char source_listing_open;
extern int listing_line_offset;
extern int listing_last_line;
SdsAction *add_listing_line(unsigned int line);

void listing_source_line(unsigned int source_line)
{
  if (!source_listing_open || !asm_output)
    return;
  if (source_line != (unsigned int)-1)
    source_line += listing_line_offset;
  if ((unsigned int)listing_last_line < source_line)
    add_listing_line(source_line);
}
