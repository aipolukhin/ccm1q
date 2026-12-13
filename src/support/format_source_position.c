#include "compiler_abi.h"
extern char diagnostic_location;
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char ccm1q_ref_text_s_12[];
extern char ccm1q_ref_text_s_13[];
extern char str_line[];
extern char show_column;
extern char str_col[];
int __cdecl format_source_position(const char *file_name, const char *function_name, int line, int column);

int __cdecl format_source_position(const char *file_name, const char *function_name, int line, int column)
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
    lib_sprintf(file_end, ccm1q_ref_text_s_12, file_name);
  }
  if ( function_name )
  {
    function_end = lib_strchr(&diagnostic_location, 0);
    lib_sprintf(function_end, ccm1q_ref_text_s_13, function_name);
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
