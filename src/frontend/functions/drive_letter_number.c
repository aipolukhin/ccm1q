/* Convert a DOS drive prefix to a one-based drive number. */
#include "compiler_abi.h"

extern int __cdecl ascii_lower(int character);
extern char *__cdecl lib_strchr(const char *text, int character);
extern char drive_letters[];
int __cdecl drive_letter_number(char *path, int require_bare_drive);

int __cdecl drive_letter_number(char *path, int require_bare_drive)
{
    if (!path[0])
        return 0;
    int letter = ascii_lower((signed char)path[0]);
    const char *drive = lib_strchr(drive_letters, letter);
    if (!drive || path[1] != ':')
        return 0;
    if (require_bare_drive && path[2])
        return 0;
    return (int)(drive - drive_letters) + 1;
}
