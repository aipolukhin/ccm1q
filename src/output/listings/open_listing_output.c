#include "compiler_abi.h"

extern char listing_open;
unsigned int format_listing_line_number(unsigned int, void *);
extern char listing_line_cache;
extern FILE *listing_stream;
int ccm1q_open_output(char *FileName, char *Mode);
extern char *listing_file_name;
extern char listing_append_mode[];
void open_listing_output(void)
{
  if ( listing_file_name )
  {
    listing_open = 1;
    format_listing_line_number(0, &listing_line_cache);
    listing_stream = (FILE *)ccm1q_open_output(listing_file_name, listing_append_mode);
  }
  else
  {
    listing_open = 0;
  }
}
