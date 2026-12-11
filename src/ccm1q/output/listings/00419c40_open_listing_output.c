/* 00419c40 open_listing_output (READ: the listing file DAT_004a26cc opened (ccm1q_open_output into DAT_004a29e0) after 00492900; DAT_004a26b0 its being) */
#include "ccm1q_raw.h"
extern char listing_open __asm__("DAT_004a26b0");
extern _DWORD __cdecl format_listing_line_number(_DWORD, void *) __asm__("FUN_00492900");
extern _UNKNOWN listing_line_cache __asm__("DAT_004b71d0");
extern FILE *listing_stream __asm__("DAT_004a29e0");
extern int __cdecl ccm1q_open_output(char *FileName, char *Mode) __asm__("FUN_00491400");
extern char *listing_file_name __asm__("DAT_004a26cc");
extern char ccm1q_ref_004b5634[] __asm__("DAT_004b5634");
void open_listing_output() __asm__("FUN_00419c40");

void open_listing_output()
{
  if ( listing_file_name )
  {
    listing_open = 1;
    format_listing_line_number(0, &listing_line_cache);
    listing_stream = (FILE *)ccm1q_open_output(listing_file_name, ccm1q_ref_004b5634);
  }
  else
  {
    listing_open = 0;
  }
}
