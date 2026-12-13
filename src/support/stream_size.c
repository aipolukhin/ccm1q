/* Measure the stream at its end and restore its previous position. */
#include "compiler_abi.h"

extern int lib_ftell(FILE *stream);
extern int lib_fseek(FILE *stream, int offset, int origin);
int stream_size(FILE *stream)
{
    enum { CRT_SEEK_SET = 0, CRT_SEEK_END = 2 };
    int original_offset = lib_ftell(stream);
    if (lib_fseek(stream, 0, CRT_SEEK_END))
        return -1;

    int size = lib_ftell(stream);
    if (lib_fseek(stream, original_offset, CRT_SEEK_SET))
        return -1;
    return size;
}
