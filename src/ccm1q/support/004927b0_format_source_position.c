/* 004927b0 format_source_position (READ: diagnostic_location of a file ("\"%s\""), a function ("(%s)"), a line ("line %ld") and a column (" col %d" under show_column), each when given) */
#include "ccm1q_raw.h"
extern char diagnostic_location __asm__("DAT_004be8a0");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char ccm1q_ref_004b5d4c[] __asm__("DAT_004b5d4c");
extern char ccm1q_ref_004b5d54[] __asm__("DAT_004b5d54");
extern char str_line[] __asm__("s_line_%ld_004b5d5c");
extern char show_column __asm__("DAT_004b58d8");
extern char str_col[] __asm__("s_col_%d_004b5d68");
int __cdecl format_source_position(const char *file_name, const char *function_name, int line, int column) __asm__("FUN_004927b0");

int __cdecl format_source_position(const char *file_name, const char *function_name, int line, int column)
{
  char *file_end; // eax
  char *function_end; // eax
  char *line_end; // eax
  int result; // eax
  char *column_end; // eax

  diagnostic_location = 0;
  if ( file_name )
  {
    file_end = lib_strchr(&diagnostic_location, 0);
    lib_sprintf(file_end, ccm1q_ref_004b5d4c, file_name);
  }
  if ( function_name )
  {
    function_end = lib_strchr(&diagnostic_location, 0);
    lib_sprintf(function_end, ccm1q_ref_004b5d54, function_name);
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
