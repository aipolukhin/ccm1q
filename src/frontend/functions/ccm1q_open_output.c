/* Open a compiler stream and include its file name in any fatal diagnostic. */
#include "compiler_abi.h"
#include "driver_streams.h"

FILE *lib_fopen(const char *path, const char *mode);
char report_io_fatal(char *message_text);
CompilerStream *ccm1q_open_output(char *path, char *mode)
{
    FILE *stream = lib_fopen(path, mode);
    if (!stream)
        report_io_fatal(path);
    return stream;
}
