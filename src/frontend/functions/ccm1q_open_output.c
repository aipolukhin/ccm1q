/* Open a compiler stream and include its file name in any fatal diagnostic. */
#include "compiler_abi.h"

extern FILE *lib_fopen(const char *path, const char *mode);
extern char report_io_fatal(char *message_text);
FILE *ccm1q_open_output(char *path, char *mode)
{
    FILE *stream = lib_fopen(path, mode);
    if (!stream)
        report_io_fatal(path);
    return stream;
}
