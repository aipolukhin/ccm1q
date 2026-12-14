#include <stddef.h>
#include "symbol_lookup.h"
#include "symbol_kinds.h"

#include "driver_source.h"
#include "options_file.h"

enum { DIRECTORY_SYMBOL_LIMIT = 200 };

char *lib_strncpy(char *destination, const char *source, size_t count);
int basename_offset(char *path);

void note_source_directory(char *source)
{
    if (!compiler_options.emit_debug_info) {
        return;
    }
    const char *path = source;
    if (!is_absolute_path(source)) {
        if (!srcpath_directory[0]) {
            return;
        }
        path = join_path(srcpath_directory, source);
    }

    char directory[PRESUMED_SOURCE_LIMIT];
    lib_strncpy(directory, path, sizeof(directory));
    directory[sizeof(directory) - 1] = 0;
    int directory_length = basename_offset(directory);
    if (!directory_length || directory_length >= DIRECTORY_SYMBOL_LIMIT) {
        return;
    }
    directory[directory_length] = 0;
    ccm_create_internal_symbol(directory, SDS_SYMBOL_SOURCE_DIRECTORY, 0);
}
