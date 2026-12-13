#include "driver_diagnostics.h"
#include "driver_options.h"
#include "driver_regions.h"

char *__cdecl region_name_option(int option, char *text)
{
    char *message = set_region_name(option, text);
    if (message) {
        report_fatal_error(message);
    }
    return message;
}
