/* 00490ee0. Save the program name and fatal-exit callback and read the COL setting. */
#include "ccm1q_raw.h"

extern const char *report_program_name __asm__("PTR_DAT_004b58d4");
extern void (__cdecl *fatal_exit_hook)(void) __asm__("DAT_004b58e8");
extern char *__cdecl environment_value(char *variable_name) __asm__("FUN_004955f0");
extern char column_environment_name[4] __asm__("DAT_004b58fc");
extern char show_column __asm__("DAT_004b58d8");
int __cdecl set_report_context(const char *program_name, void (__cdecl *on_fatal_exit)(void)) __asm__("FUN_00490ee0");

int __cdecl set_report_context(const char *program_name, void (__cdecl *on_fatal_exit)(void))
{
    report_program_name = program_name;
    fatal_exit_hook = on_fatal_exit;
    char *column_setting = environment_value(column_environment_name);
    if (column_setting)
        show_column = 1;
    return (int)column_setting;
}
