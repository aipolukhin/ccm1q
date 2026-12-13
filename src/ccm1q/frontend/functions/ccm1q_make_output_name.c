/* Build a temporary path from the three-character prefix and process digits. */
#include "compiler_abi.h"

extern char *set_temporary_prefix(void);
extern char temporary_prefix_ready;
extern int lib_sprintf(char *destination, const char *format, ...);
extern char temporary_basename[16];
extern char temporary_name_format[];
extern char temporary_process_digits[8];
extern char *__cdecl join_path(char *directory, char *path);
extern char *temporary_directory;
char *__cdecl ccm1q_make_output_name(const char *prefix);

char *__cdecl ccm1q_make_output_name(const char *prefix)
{
    if (!temporary_prefix_ready)
        set_temporary_prefix();
    lib_sprintf(temporary_basename, temporary_name_format, 3, prefix, temporary_process_digits);
    return join_path(temporary_directory, temporary_basename);
}
