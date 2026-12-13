/* Join a complete directory string to a DOS path. */
#include "compiler_abi.h"

extern size_t __cdecl lib_strlen(const char *text);
extern char *__cdecl join_drive_path(char *prefix, size_t prefix_length, char *path);
char *__cdecl join_path(char *directory, char *path);

char *__cdecl join_path(char *directory, char *path)
{
    return join_drive_path(directory, lib_strlen(directory), path);
}
