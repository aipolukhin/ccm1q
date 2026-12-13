/* Copy the directory prefix of the program path. Resolve a
 * relative prefix against the current DOS directory. */
#include "compiler_abi.h"
extern char *program_path;
extern size_t program_base_offset;
extern char *lib_strncpy(char *, const char *, size_t);
extern char *lib_getcwd(char *, int);
extern int is_absolute_path(char *);
extern char *join_path(char *, char *);
extern size_t lib_strlen(const char *);
extern char *lib_strcpy(char *, const char *);
char *copy_program_directory(char *destination, size_t capacity);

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
