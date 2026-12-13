#include "compiler_abi.h"
extern char diagnostic_output_hook_depth;
extern int account_pager_output(const char *text, int extra_lines, int require_stderr_terminal);
char diagnostic_text_hook(char *text, int flag_value)
{
  char result;

  if ( text )
  {
    result = diagnostic_output_hook_depth;
    if ( diagnostic_output_hook_depth )
      result = account_pager_output(text, flag_value, 1);
  }
  if ( !text )
  {
    diagnostic_output_hook_depth = flag_value;
    return flag_value;
  }
  return result;
}
