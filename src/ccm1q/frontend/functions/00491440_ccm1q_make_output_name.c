/* 00491440. Build a temporary path from the three-character prefix and process digits. */
#include "ccm1q_raw.h"

extern char *set_temporary_prefix(void) __asm__("FUN_00491494");
extern char temporary_prefix_ready __asm__("DAT_004b5964");
extern int lib_sprintf(char *destination, const char *format, ...) __asm__("_sprintf");
extern char temporary_basename[16] __asm__("DAT_004bc148");
extern char temporary_name_format[] __asm__("s_%.*s%s.tmp_004b5968");
extern char temporary_process_digits[8] __asm__("DAT_004bc158");
extern char *__cdecl join_path(char *directory, char *path) __asm__("FUN_00490dbe");
extern char *temporary_directory __asm__("DAT_004bc160");
char *__cdecl ccm1q_make_output_name(const char *prefix) __asm__("FUN_00491440");

char *__cdecl ccm1q_make_output_name(const char *prefix)
{
    if (!temporary_prefix_ready)
        set_temporary_prefix();
    lib_sprintf(temporary_basename, temporary_name_format, 3, prefix, temporary_process_digits);
    return join_path(temporary_directory, temporary_basename);
}
