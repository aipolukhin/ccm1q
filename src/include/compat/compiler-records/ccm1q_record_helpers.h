#ifndef CCM1Q_RECORD_HELPERS_H
#define CCM1Q_RECORD_HELPERS_H
/* The i386 host uses a 32-bit unsigned size type. */
typedef char ccm_host_pointer_size_check[(sizeof(void *) == 4) ? 1 : -1];
typedef char ccm_host_count_size_check[(sizeof(unsigned int) == 4) ? 1 : -1];
/* Copy bytes in ascending order, including when the ranges overlap. */

static void *ccm_copy_bytes_forward(void *destination, const void *source, unsigned int count)
{
    char *out = (char *)destination;
    const char *in = (const char *)source;
    while (count > 0) {
        *out++ = *in++;
        --count;
    }
    return destination;
}
/* Split a single 64-bit evaluation into two 32-bit words. */


#define CCM1Q_SPLIT_U64(high, low, value) do { \
    unsigned long long ccm1q_pair_value_once = (unsigned long long)(value); \
    (low) = (unsigned int)ccm1q_pair_value_once; \
    (high) = (unsigned int)(ccm1q_pair_value_once >> 32); \
} while (0)
/* Fill bytes and return the destination pointer. */


static void *ccm_fill_bytes(void *destination, int value, unsigned int count)
{
    unsigned char *out = (unsigned char *)destination;
    while (count > 0) {
        *out++ = (unsigned char)value;
        --count;
    }
    return destination;
}
#define memset ccm_fill_bytes
#endif
