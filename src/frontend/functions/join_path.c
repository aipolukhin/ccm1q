/* Join a complete directory string to a DOS path. */
#include "compiler_abi.h"
#include "driver_source.h"

size_t lib_strlen(const char *text);
char *join_drive_path(char *prefix, size_t prefix_length, char *path);
char *join_path(char *directory, char *path)
{
    return join_drive_path(directory, lib_strlen(directory), path);
}
