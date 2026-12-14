#include "ccm1q_types.h"
#include "record_copy.h"

void copy_expression_record(void *destination, const void *source)
{
    unsigned char *out = destination;
    const unsigned char *in = source;
    unsigned int word;

    /* Each word must be read after the preceding word has been written. */
    for (unsigned int offset = 0; offset < sizeof(ccm1q_expression_view); offset += sizeof(word)) {
        __builtin_memcpy(&word, in + offset, sizeof(word));
        __builtin_memcpy(out + offset, &word, sizeof(word));
    }
}
