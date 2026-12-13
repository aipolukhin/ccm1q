#include "compiler_abi.h"
extern char diagnostic_context_buffer;
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_function_name_context[];
extern int diagnostic_function_symbol;
extern char str_no_function_name[4];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char str_argument[];
char *__cdecl diagnostic_context_text(int argument_index);

char *__cdecl diagnostic_context_text(int argument_index)
{
  char *text_end;

  diagnostic_context_buffer = 0;
  if ( argument_index )
  {
    if ( diagnostic_function_symbol )
      lib_sprintf(&diagnostic_context_buffer, str_function_name_context, (const char *)(diagnostic_function_symbol + 48));
    else
      lib_sprintf(&diagnostic_context_buffer, str_function_name_context, str_no_function_name);
    if ( argument_index != -1 )
    {
      text_end = lib_strchr(&diagnostic_context_buffer, 0);
      lib_sprintf(text_end, str_argument, argument_index);
    }
  }
  return &diagnostic_context_buffer;
}
