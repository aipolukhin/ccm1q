#ifndef CCM1Q_HEXRAYS_C_HELPERS_H
#define CCM1Q_HEXRAYS_C_HELPERS_H
/* PE32 ABI size_t is unsigned 32 bits. No external SDK headers. */
typedef char ccm1q_hx_pointer_size[(sizeof(void *) == 4) ? 1 : -1];
typedef char ccm1q_hx_count_size[(sizeof(unsigned int) == 4) ? 1 : -1];
/* Official IDA 9.3 include/defs.h lines 216-231: forward byte copy.
 * No restrict: overlaps retain the specified forward traversal behavior. */
static void *qmemcpy(void *destination, const void *source, unsigned int count)
{
    char *out = (char *)destination;
    const char *in = (const char *)source;
    while (count > 0) {
        *out++ = *in++;
        --count;
    }
    return destination;
}
/* Hex-Rays SET_PAIR(high32, low32, value64), confirmed at original PE
 * 402e4f/4037fd/404d03: call once -> store EAX low -> store EDX high.
 * This corpus uses it as a statement, with separate 32-bit global lvalues. */
#define __SET_PAIR__(high, low, value) do { \
    unsigned __int64 ccm1q_pair_value_once = (unsigned __int64)(value); \
    (low) = (unsigned int)ccm1q_pair_value_once; \
    (high) = (unsigned int)(ccm1q_pair_value_once >> 32); \
} while (0)
/* Hex-Rays can emit memset for local initialization without a cot_obj
 * function reference. Implement its byte-fill/return-destination contract;
 * no external CRT or guessed original function address is required. */
static void *ccm1q_hx_memset(void *destination, int value, unsigned int count)
{
    unsigned char *out = (unsigned char *)destination;
    while (count > 0) {
        *out++ = (unsigned char)value;
        --count;
    }
    return destination;
}
#define memset ccm1q_hx_memset
#endif
