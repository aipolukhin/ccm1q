#include <stddef.h>

#include "driver_diagnostics.h"
#include "driver_source.h"

extern char source_name_too_long[];
extern size_t __cdecl lib_strlen(const char *text);
extern char *__cdecl lib_strcpy(char *destination, const char *source);

char *__cdecl set_presumed_source(char *name)
{
    if (lib_strlen(name) >= PRESUMED_SOURCE_LIMIT) {
        report_fatal_error(source_name_too_long);
    }
    char *result = lib_strcpy(presumed_file_name, name);
    source_file_name[0] = 0;
    diagnostic_position = 0;
    source_position_hook = format_current_position;
    return result;
}
