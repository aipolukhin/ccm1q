#include "compiler_abi.h"
extern char listing_open;
extern unsigned int __cdecl format_listing_line_number(unsigned int, void *);
extern char listing_line_cache;
extern FILE *listing_stream;
extern int __cdecl ccm1q_open_output(char *FileName, char *Mode);
extern char *listing_file_name;
extern char ccm1q_ref_text_a_0[];
void open_listing_output();

void open_listing_output()
{
  if ( listing_file_name )
  {
    listing_open = 1;
    format_listing_line_number(0, &listing_line_cache);
    listing_stream = (FILE *)ccm1q_open_output(listing_file_name, ccm1q_ref_text_a_0);
  }
  else
  {
    listing_open = 0;
  }
}
