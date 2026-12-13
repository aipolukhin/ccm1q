#include "compiler_abi.h"
extern FILE *source_listing_stream;
extern int __cdecl close_stream_slot(FILE **);
extern int listing_last_line;
extern FILE *__cdecl lib_fopen(const char *FileName, const char *Mode);
extern char str_read_binary_mode[3];
extern int __cdecl stream_seek_checked(FILE *Stream, int Offset, int Origin);
extern int listing_saved_position;
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_unable_to_read[];
extern char source_listing_open;
int __cdecl open_source_listing(char *FileName);

int __cdecl open_source_listing(char *FileName)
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
    result = report_format_0x12(str_unable_to_read, (int)FileName);
    source_listing_open = 0;
  }
  listing_saved_position = 0;
  return result;
}
