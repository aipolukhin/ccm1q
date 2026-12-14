#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_context_buffer;
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_function_name_context[];
extern SdsSymbol *diagnostic_function_symbol;
extern char str_no_function_name[4];
char *lib_strchr(const char *Str, int Val);
extern char str_argument[];
char *diagnostic_context_text(int argument_index)
{
  char *text_end;

  diagnostic_context_buffer = 0;
  if ( argument_index )
  {
    if ( diagnostic_function_symbol )
      lib_sprintf(&diagnostic_context_buffer, str_function_name_context, diagnostic_function_symbol->name);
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
