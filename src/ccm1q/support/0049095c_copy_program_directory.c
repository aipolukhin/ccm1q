/* 0049095c. Copy the directory prefix of the program path. Resolve a
 * relative prefix against the current DOS directory. */
#include "ccm1q_raw.h"
extern char *program_path __asm__("DAT_004b586c");
extern size_t program_base_offset __asm__("DAT_004bb930");
extern char *lib_strncpy(char *, const char *, size_t) __asm__("_strncpy");
extern char *lib_getcwd(char *, int) __asm__("FUN_004989c0");
extern BOOL is_absolute_path(char *) __asm__("FUN_00490b1b");
extern char *join_path(char *, char *) __asm__("FUN_00490dbe");
extern size_t lib_strlen(const char *) __asm__("_strlen");
extern char *lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
char *copy_program_directory(char *destination, size_t capacity) __asm__("FUN_0049095c");

char *copy_program_directory(char *destination, size_t capacity)
{
    if (!program_path || !program_base_offset || (int)capacity <= (int)program_base_offset)
        return 0;
    lib_strncpy(destination, program_path, program_base_offset);
    destination[program_base_offset] = 0;
    if (!is_absolute_path(destination)) {
        char current_directory[1028];
        if (!lib_getcwd(current_directory, 1026))
            return 0;
        char *absolute = join_path(current_directory, destination);
        if (lib_strlen(absolute) >= capacity)
            return 0;
        lib_strcpy(destination, absolute);
    }
    return destination;
}
