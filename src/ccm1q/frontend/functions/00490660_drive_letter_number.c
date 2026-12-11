/* 00490660. Convert a DOS drive prefix to a one-based drive number. */
#include "ccm1q_raw.h"

extern int __cdecl ascii_lower(int character) __asm__("FUN_004925d0");
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern char drive_letters[] __asm__("s_abcdefghijklmnopqrstuvwxyz_004b5850");
int __cdecl drive_letter_number(char *path, int require_bare_drive) __asm__("FUN_00490660");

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
