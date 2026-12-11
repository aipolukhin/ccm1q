/* 00491400. Open a compiler stream and include its file name in any fatal diagnostic. */
#include "ccm1q_raw.h"

extern FILE *__cdecl lib_fopen(const char *path, const char *mode) __asm__("FUN_00497720");
extern char __cdecl report_io_fatal(char *message_text) __asm__("FUN_00492880");
FILE *__cdecl ccm1q_open_output(char *path, char *mode) __asm__("FUN_00491400");

FILE *__cdecl ccm1q_open_output(char *path, char *mode)
{
    FILE *stream = lib_fopen(path, mode);
    if (!stream)
        report_io_fatal(path);
    return stream;
}
