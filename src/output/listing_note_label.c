#include "compiler_abi.h"
#include "options_file.h"
extern char position_saved;
extern char saved_name_known;
extern char presumed_name_known;
extern int token_position;
extern char listing_line_cache[];
extern unsigned short *__cdecl format_listing_line_number(unsigned short, char *);
extern FILE *listing_stream;
extern int __cdecl lib_fputs(const char *, FILE *);
extern int __cdecl lib_fputc(int, FILE *);
extern char saved_source_file_name[];
extern char saved_presumed_name[];
extern char source_file_name[];
extern char presumed_file_name[];
extern int __cdecl check_output_stream(int);
int __cdecl listing_note_label(char *identifier, int is_definition);

int __cdecl listing_note_label(char *identifier, int is_definition)
{
  int listing_status = compiler_options.list_symbol_definitions_only;
  const char *line_number_text;
  const char *display_file_name;

  if ( listing_status && !is_definition )
    return listing_status;
  if ( !compiler_options.force_listing_source_updates )
  {
    listing_status = position_saved ? saved_name_known : presumed_name_known;
    if ( listing_status )
      return listing_status;
  }

  line_number_text = (const char *)format_listing_line_number(token_position, listing_line_cache);
  while ( *line_number_text == ' ' )
    ++line_number_text;
  lib_fputs(identifier, listing_stream);
  lib_fputc('\t', listing_stream);

  /* The binary uses the source-position snapshot while it is active. */
  if ( position_saved )
    display_file_name = saved_name_known ? saved_source_file_name : saved_presumed_name;
  else
    display_file_name = presumed_name_known ? source_file_name : presumed_file_name;

  lib_fputs(display_file_name, listing_stream);
  lib_fputc('\t', listing_stream);
  lib_fputs(line_number_text, listing_stream);
  lib_fputc('\t', listing_stream);
  lib_fputc(is_definition ? '#' : ' ', listing_stream);
  lib_fputc('\n', listing_stream);
  return check_output_stream((int)listing_stream);
}
