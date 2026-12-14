#include "compiler_abi.h"
#include "driver_streams.h"
#include "listing_text.h"

extern char listing_open;
extern FILE *listing_stream;
extern char *listing_file_name;
extern char listing_append_mode[];
void open_listing_output(void)
{
  if ( listing_file_name )
  {
    listing_open = 1;
    format_listing_line_number(0, &listing_line_cache);
    listing_stream = ccm1q_open_output(listing_file_name, listing_append_mode);
  }
  else
  {
    listing_open = 0;
  }
}
