/* Save the program name and fatal-exit callback and read the COL setting. */
#include "compiler_abi.h"

extern const char *report_program_name;
extern void (__cdecl *fatal_exit_hook)(void);
extern char *__cdecl environment_value(char *variable_name);
extern char column_environment_name[4];
extern char show_column;
int __cdecl set_report_context(const char *program_name, void (__cdecl *on_fatal_exit)(void));

int __cdecl set_report_context(const char *program_name, void (__cdecl *on_fatal_exit)(void))
{
    report_program_name = program_name;
    fatal_exit_hook = on_fatal_exit;
    char *column_setting = environment_value(column_environment_name);
    if (column_setting)
        show_column = 1;
    return (int)column_setting;
}
