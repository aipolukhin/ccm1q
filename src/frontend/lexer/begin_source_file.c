#include "compiler_abi.h"
#include "scanner_keywords.h"
#include "driver_source.h"
extern char position_saved;
extern char presumed_name_known;
extern int presumed_name_depth;
extern int listing_line_offset;
extern int listing_last_line;
extern int scanned_token;
extern char first_token_buffer;
extern int spare_token;
extern char second_token_buffer;
extern char srcpath_directory;
extern int __cdecl set_source_stream(FILE *stream, int first_line);
extern short get_token();
extern int unget_token_words(void);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char saved_presumed_name[1026];
extern char saved_source_file_name[1040];
extern char saved_name_known;
extern int diagnostic_position_alternate;
extern char *__cdecl read_working_directory(char *output, int capacity);

char *__cdecl begin_source_file(CompilerStream *source_stream, char *presumed_source, int keyword_mode)
{
  char *result;

  position_saved = 0;
  presumed_name_known = 0;
  presumed_name_depth = 0;
  listing_line_offset = 0;
  listing_last_line = 0;
  scanned_token = (int)&first_token_buffer;
  spare_token = (int)&second_token_buffer;
  srcpath_directory = 0;
  presumed_file_name[0] = 0;
  source_file_name[0] = 0;
  set_source_stream(source_stream, 1);
  set_presumed_source(presumed_source);
  build_keyword_buckets(keyword_mode);
  get_token();
  unget_token_words();
  lib_strcpy(saved_presumed_name, presumed_file_name);
  lib_strcpy(saved_source_file_name, source_file_name);
  saved_name_known = presumed_name_known;
  diagnostic_position_alternate = diagnostic_position;
  result = (char *)srcpath_directory;
  if ( !srcpath_directory )
    return read_working_directory(&srcpath_directory, PRESUMED_SOURCE_LIMIT);
  return result;
}
