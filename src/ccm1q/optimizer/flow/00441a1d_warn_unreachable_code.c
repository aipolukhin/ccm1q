/* 00441a1d warn_unreachable_code (BINARY_TAG: the unreachable code warning, "from lines %lu to %lu" (DAT_004b85d8..DAT_004b85dc)) */
#include "ccm1q_raw.h"
extern int __cdecl push_diagnostic_position(int) __asm__("FUN_0041ba4c");
extern int unreachable_last_line __asm__("DAT_004b85dc");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char unreachable_code_warning __asm__("DAT_004a68a0");
extern _UNKNOWN ccm1q_ref_004a68bc __asm__("DAT_004a68bc");
extern BOOL warning_enabled(int, char *, ...) __asm__("FUN_0045584f");
extern char opt_68 __asm__("DAT_004be6a8");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_from_lines_to[] __asm__("s_from_lines_%lu_to_%lu_004a68c0");
extern int unreachable_first_line __asm__("DAT_004b85d8");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
void warn_unreachable_code() __asm__("FUN_00441a1d");

void warn_unreachable_code()
{
  char Buffer[36]; // [esp+Ch] [ebp-24h] BYREF

  if ( unreachable_last_line )
  {
    push_diagnostic_position(unreachable_last_line);
    if ( unreachable_last_line == unreachable_first_line )
    {
      if ( warning_enabled(opt_68, &unreachable_code_warning) )
        report_warning_with_text(&unreachable_code_warning, (int)&ccm1q_ref_004a68bc);
    }
    else
    {
      lib_sprintf(Buffer, str_from_lines_to, unreachable_first_line, unreachable_last_line);
      if ( warning_enabled(opt_68, &unreachable_code_warning) )
        report_warning_with_text(&unreachable_code_warning, (int)Buffer);
    }
    pop_diagnostic_position();
  }
}
