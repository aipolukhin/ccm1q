#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl push_diagnostic_position(int);
extern int unreachable_last_line;
extern int __cdecl report_warning_with_text(char *Format, int);
extern char unreachable_code_warning;
extern char unreachable_warning_context;
extern int warning_enabled(int, char *, ...);
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_from_lines_to[];
extern int unreachable_first_line;
extern int pop_diagnostic_position();
void warn_unreachable_code();

void warn_unreachable_code()
{
  char Buffer[36];

  if ( unreachable_last_line )
  {
    push_diagnostic_position(unreachable_last_line);
    if ( unreachable_last_line == unreachable_first_line )
    {
      if ( warning_enabled(compiler_options.discarded_code_warning_level, &unreachable_code_warning) )
        report_warning_with_text(&unreachable_code_warning, (int)&unreachable_warning_context);
    }
    else
    {
      lib_sprintf(Buffer, str_from_lines_to, unreachable_first_line, unreachable_last_line);
      if ( warning_enabled(compiler_options.discarded_code_warning_level, &unreachable_code_warning) )
        report_warning_with_text(&unreachable_code_warning, (int)Buffer);
    }
    pop_diagnostic_position();
  }
}
