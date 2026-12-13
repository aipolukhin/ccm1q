#include "driver_diagnostics.h"
#include "driver_options.h"

char *__cdecl header_line_option(int option, char *line_text)
{
    if (header_line_count >= ASSEMBLY_HEADER_LINE_LIMIT) {
        report_fatal_error(too_many_header_lines);
    }
    assembly_header_lines[header_line_count++] = line_text;
    return line_text;
}
