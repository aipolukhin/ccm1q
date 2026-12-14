#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern FILE *source_listing_stream;
int close_stream_slot(FILE **);
extern int listing_last_line;
FILE *lib_fopen(const char *FileName, const char *Mode);
extern char str_read_binary_mode[3];
int stream_seek_checked(FILE *Stream, int Offset, int Origin);
extern int listing_saved_position;
extern char str_unable_to_read[];
extern char source_listing_open;
int open_source_listing(char *FileName)
{
  int result;

  /* A direct change of source does not have a suspend or resume to close its stream. */
  if ( source_listing_stream )
  {
    close_stream_slot(&source_listing_stream);
    listing_last_line = 0;
  }
  source_listing_stream = lib_fopen(FileName, str_read_binary_mode);
  if ( source_listing_stream )
  {
    result = stream_seek_checked(source_listing_stream, listing_saved_position, 0);
  }
  else
  {
    result = report_single_text_warning(str_unable_to_read, FileName);
    source_listing_open = 0;
  }
  listing_saved_position = 0;
  return result;
}
