/* Initialise the process digits and compiler-owned TMP directory. */
#include "compiler_abi.h"

extern DWORD __stdcall lib_GetCurrentProcessId(void);
extern int lib_sprintf(char *destination, const char *format, ...);
extern char temporary_process_digits[8];
extern char temporary_process_format[];
extern char *__cdecl environment_value(char *name);
extern char tmp_environment_name[];
extern char *temporary_directory;
extern size_t __cdecl lib_strlen(const char *text);
extern void *__cdecl checked_malloc(size_t size);
extern int lib_fprintf(FILE *stream, const char *format, ...);
extern FILE error_output_file;
extern char str_no_malloc_space_tmpset[];
extern void __cdecl __noreturn lib_exit(int status);
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern char default_temporary_directory[];
extern char temporary_prefix_ready;
char *set_temporary_prefix(void);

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
