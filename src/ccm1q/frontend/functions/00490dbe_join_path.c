/* 00490dbe. Join a complete directory string to a DOS path. */
#include "ccm1q_raw.h"

extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
extern char *__cdecl join_drive_path(char *prefix, size_t prefix_length, char *path) __asm__("FUN_00490ba7");
char *__cdecl join_path(char *directory, char *path) __asm__("FUN_00490dbe");

char *__cdecl join_path(char *directory, char *path)
{
    return join_drive_path(directory, lib_strlen(directory), path);
}
