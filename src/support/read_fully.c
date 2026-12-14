/* Read whole elements until the request is satisfied or EOF is set. */
#include "compiler_abi.h"
#include "stream_io.h"

size_t lib_fread(void *buffer, size_t element_size, size_t element_count,
                               FILE *stream);
int read_fully(char *buffer, size_t element_size, size_t element_count, FILE *stream)
{
    while (element_count)
    {
        size_t elements_read = lib_fread(buffer, element_size, element_count, stream);
        check_stream_error(stream);
        element_count -= elements_read;
        buffer += element_size * elements_read;
        if (element_count && stream_at_end(stream))
            return 0;
    }
    return 1;
}
