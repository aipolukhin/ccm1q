/* 00491593. Open the temporary name derived from the supplied three-letter tag. */
#include "ccm1q_raw.h"
extern char *ccm1q_make_output_name(const char *) __asm__("FUN_00491440");
extern FILE *lib_fopen(const char *, const char *) __asm__("FUN_00497720");
FILE *open_temporary_file(const char *tag, const char *mode) __asm__("FUN_00491593");

FILE *open_temporary_file(const char *tag, const char *mode)
{
    return lib_fopen(ccm1q_make_output_name(tag), mode);
}
