#include "compiler_abi.h"

extern char diagnostic_location;
char *lib_strchr(const char *Str, int Val);
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_filename_format[];
extern char diagnostic_function_format[];
extern char str_line[];
extern char show_column;
extern char str_col[];
int format_source_position(const char *file_name, const char *function_name, int line, int column)
{
  char *file_end;
  char *function_end;
  char *line_end;
  int result;
  char *column_end;

  diagnostic_location = 0;
  if ( file_name )
  {
    file_end = lib_strchr(&diagnostic_location, 0);
    lib_sprintf(file_end, diagnostic_filename_format, file_name);
  }
  if ( function_name )
  {
    function_end = lib_strchr(&diagnostic_location, 0);
    lib_sprintf(function_end, diagnostic_function_format, function_name);
  }
  if ( line != -1 )
  {
    line_end = lib_strchr(&diagnostic_location, 0);
    lib_sprintf(line_end, str_line, line);
  }
  result = show_column;
  if ( show_column )
  {
    if ( column != -1 )
    {
      column_end = lib_strchr(&diagnostic_location, 0);
      return lib_sprintf(column_end, str_col, column);
    }
  }
  return result;
}
