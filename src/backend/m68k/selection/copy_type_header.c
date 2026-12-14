#include "record_copy.h"

unsigned int copy_type_header(void *destination, const void *source)
{
    unsigned int header[2];

    /* Read the complete header before writing it, including on overlap. */
    __builtin_memcpy(header, source, sizeof(header));
    __builtin_memcpy(destination, header, sizeof(header));
    return header[1];
}
