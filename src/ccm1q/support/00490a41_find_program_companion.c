/* 00490a41. For a bare program name, try the executable beside this
 * program. Preserve the supplied name when the companion is unavailable. */
#include "ccm1q_raw.h"
extern char *program_path __asm__("DAT_004b586c");
extern size_t program_base_offset __asm__("DAT_004bb930");
extern int basename_offset(char *) __asm__("FUN_00490767");
extern char *lib_strchr(const char *, int) __asm__("_strchr");
extern size_t lib_strlen(const char *) __asm__("_strlen");
extern char *lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char *lib_strcat(char *, const char *) __asm__("FUN_00496ef0");
extern const char executable_suffix[] __asm__("DAT_004b5878");
extern char *join_drive_path(char *, size_t, char *) __asm__("FUN_00490ba7");
extern int lib_access(const char *, int) __asm__("FUN_0049ec70");
char *find_program_companion(char *name) __asm__("FUN_00490a41");

char *find_program_companion(char *name)
{
    if (!program_path || basename_offset(name))
        return name;

    char with_suffix[16];
    char *candidate = name;
    if (!lib_strchr(name, '.') && lib_strlen(name) <= 8) {
        lib_strcpy(with_suffix, name);
        lib_strcat(with_suffix, executable_suffix);
        candidate = with_suffix;
    }
    candidate = join_drive_path(program_path, program_base_offset, candidate);
    return candidate && !lib_access(candidate, 4) ? candidate : name;
}
