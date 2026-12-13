#include <stddef.h>

#include "driver_source.h"

extern char saved_name_known;
extern char saved_presumed_name[1026];
extern char saved_source_file_name[1040];
extern int diagnostic_position_alternate;
extern char presumed_name_known;
extern char position_saved;
extern int __cdecl format_source_position(const char *file, const char *function, int line, int column);

int __cdecl format_current_position(unsigned int flags)
{
    const char *file_name = position_saved ? saved_source_file_name : source_file_name;
    const char *presumed_name = position_saved ? saved_presumed_name : presumed_file_name;
    int line = position_saved ? diagnostic_position_alternate : diagnostic_position;
    int name_known = position_saved ? saved_name_known : presumed_name_known;
    if (name_known) {
        return format_source_position(file_name, presumed_name, line, -1);
    }
    return format_source_position(presumed_name, NULL, line, -1);
}
