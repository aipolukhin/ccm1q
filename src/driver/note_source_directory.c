#include <stddef.h>
#include <stdint.h>

#include "driver_source.h"
#include "options_file.h"

enum { DIRECTORY_SYMBOL_CLASS = 101, DIRECTORY_SYMBOL_LIMIT = 200 };

extern char *__cdecl lib_strncpy(char *destination, const char *source, size_t count);
extern int __cdecl basename_offset(char *path);
extern char srcpath_directory[1028];
extern char *__cdecl join_path(char *directory, char *path);
extern int __cdecl is_absolute_path(char *path);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol, char *name, char symbol_class, int hash_it);

int __cdecl note_source_directory(char *source)
{
    if (!compiler_options.emit_debug_info) {
        return 0;
    }
    const char *path = source;
    if (!is_absolute_path(source)) {
        if (!srcpath_directory[0]) {
            return 0;
        }
        path = join_path(srcpath_directory, source);
    }

    char directory[PRESUMED_SOURCE_LIMIT];
    lib_strncpy(directory, path, sizeof(directory));
    directory[sizeof(directory) - 1] = 0;
    int directory_length = basename_offset(directory);
    if (!directory_length || directory_length >= DIRECTORY_SYMBOL_LIMIT) {
        return directory_length;
    }
    directory[directory_length] = 0;
    unsigned int symbol;
    return (int)(intptr_t)ccm_create_internal_symbol(&symbol, directory, DIRECTORY_SYMBOL_CLASS, 0);
}
