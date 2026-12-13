/* Measure the stream at its end and restore its previous position. */
#include "compiler_abi.h"

extern int __cdecl lib_ftell(FILE *stream);
extern int __cdecl lib_fseek(FILE *stream, int offset, int origin);
int __cdecl stream_size(FILE *stream);

int __cdecl stream_size(FILE *stream)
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
