#include "compiler_abi.h"
extern int __cdecl stream_close_checked(FILE *Stream);
int __cdecl close_stream_slot(FILE **slot);

int __cdecl close_stream_slot(FILE **slot)
{
    FILE *stream = *slot;
    if (!stream) {
        return 0;
    }
    *slot = NULL;
    return stream_close_checked(stream);
}
