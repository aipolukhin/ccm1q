/* Copy the name from a rule fragment into a terminated buffer. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_tregname[];
char *lib_strncpy(char *destination, const char *source, size_t count);
char *copy_register_name(const char *name, size_t length, char *name_buffer,
                                 int buffer_size);

char *copy_register_name(const char *name, size_t length, char *name_buffer, int buffer_size)
{
    if ((int)(length + 1) > buffer_size)
        report_internal_error(str_tregname);
    lib_strncpy(name_buffer, name, length);
    name_buffer[length] = '\0';
    return name_buffer;
}
