/* 00491494. Initialise the process digits and compiler-owned TMP directory. */
#include "ccm1q_raw.h"

extern DWORD __stdcall lib_GetCurrentProcessId(void) __asm__("KERNEL32.DLL::GetCurrentProcessId__at_0049ecd0");
extern int lib_sprintf(char *destination, const char *format, ...) __asm__("_sprintf");
extern char temporary_process_digits[8] __asm__("DAT_004bc158");
extern char temporary_process_format[] __asm__("s_%05.05u_004b5974");
extern char *__cdecl environment_value(char *name) __asm__("FUN_004955f0");
extern char tmp_environment_name[] __asm__("DAT_004b597c");
extern char *temporary_directory __asm__("DAT_004bc160");
extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
extern void *__cdecl checked_malloc(size_t size) __asm__("FUN_004905df");
extern int lib_fprintf(FILE *stream, const char *format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE error_output_file __asm__("DAT_004b60c0");
extern char str_no_malloc_space_tmpset[] __asm__("s_no_malloc_space_(tmpset)_004b5980");
extern void __cdecl __noreturn lib_exit(int status) __asm__("FUN_004977b0");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern char default_temporary_directory[] __asm__("DAT_004b599c");
extern char temporary_prefix_ready __asm__("DAT_004b5964");
char *set_temporary_prefix(void) __asm__("FUN_00491494");

char *set_temporary_prefix(void)
{
    unsigned int process_digits = lib_GetCurrentProcessId() & 0x7fffu;
    lib_sprintf(temporary_process_digits, temporary_process_format, process_digits);
    char *environment_directory = environment_value(tmp_environment_name);
    temporary_directory = environment_directory;
    if (environment_directory)
    {
        while (*temporary_directory == ' ' || *temporary_directory == '\t')
            ++temporary_directory;
        const char *trimmed_directory = temporary_directory;
        size_t directory_length = lib_strlen(trimmed_directory);
        temporary_directory = checked_malloc(directory_length + 1);
        if (!temporary_directory)
        {
            lib_fprintf(&error_output_file, str_no_malloc_space_tmpset);
            lib_exit(1);
        }
        environment_directory = lib_strcpy(temporary_directory, trimmed_directory);
    }
    else
    {
        temporary_directory = default_temporary_directory;
    }
    temporary_prefix_ready = 1;
    return environment_directory;
}
