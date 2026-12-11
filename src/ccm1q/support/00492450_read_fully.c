/* 00492450. Read whole elements until the request is satisfied or EOF is set. */
#include "ccm1q_raw.h"

extern size_t __cdecl lib_fread(void *buffer, size_t element_size, size_t element_count,
                               FILE *stream) __asm__("_fread");
extern int __cdecl check_output_stream(int stream_address) __asm__("FUN_0048f3d0");
int __cdecl read_fully(char *buffer, size_t element_size, size_t element_count, FILE *stream) __asm__("FUN_00492450");

int __cdecl read_fully(char *buffer, size_t element_size, size_t element_count, FILE *stream)
{
    enum { CRT_STREAM_EOF = 0x10 };
    while (element_count)
    {
        size_t elements_read = lib_fread(buffer, element_size, element_count, stream);
        check_output_stream((int)stream);
        element_count -= elements_read;
        buffer += element_size * elements_read;
        if (element_count && (stream->_flag & CRT_STREAM_EOF))
            return 0;
    }
    return 1;
}
