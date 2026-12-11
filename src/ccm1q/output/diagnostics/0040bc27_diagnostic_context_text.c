/* 0040bc27 diagnostic_context_text (READ: diagnostics: "'%.32s': " with the function's name and "argument %d: " into a static buffer) */
#include "ccm1q_raw.h"
extern char diagnostic_context_buffer __asm__("DAT_004b70c0");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_function_name_context[] __asm__("s_'%.32s':_004a1ae0");
extern int diagnostic_function_symbol __asm__("DAT_004be874");
extern char str_no_function_name[4] __asm__("DAT_004a1adc");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char str_argument[] __asm__("s_argument_%d:_004a1aec");
char *__cdecl diagnostic_context_text(int argument_index) __asm__("FUN_0040bc27");

char *__cdecl diagnostic_context_text(int argument_index)
{
  char *text_end; // eax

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
