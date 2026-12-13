#include "compiler_abi.h"

int stream_close_checked(FILE *Stream);
int close_stream_slot(FILE **slot)
{
    FILE *stream = *slot;
    if (!stream) {
        return 0;
    }
    *slot = NULL;
    return stream_close_checked(stream);
}
