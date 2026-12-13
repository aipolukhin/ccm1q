#include <string.h>

#include "driver_diagnostics.h"
#include "driver_options.h"

const char *option_strings_end;

/* Consume a NUL-terminated option string. O(string length) time, O(1) space. */
char *next_option_string(void)
{
    char *start = option_cursor;
    char *terminator = start && option_strings_end && start < option_strings_end
        ? memchr(start, '\0', (size_t)(option_strings_end - start)) : NULL;

    if (!terminator) {
        report_fatal_error(invalid_options_file);
        return NULL;
    }

    option_cursor = terminator + 1;
    return *start ? start : NULL;
}
