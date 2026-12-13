/* For a bare program name, try the executable beside this
 * program. Preserve the supplied name when the companion is unavailable. */
#include "compiler_abi.h"

extern char *program_path;
extern size_t program_base_offset;
int basename_offset(char *);
char *lib_strchr(const char *, int);
size_t lib_strlen(const char *);
char *lib_strcpy(char *, const char *);
char *lib_strcat(char *, const char *);
extern const char executable_suffix[];
char *join_drive_path(char *, size_t, char *);
int lib_access(const char *, int);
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
