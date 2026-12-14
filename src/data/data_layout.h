#ifndef CCM1Q_DATA_LAYOUT_H
#define CCM1Q_DATA_LAYOUT_H

#include <stdint.h>

_Static_assert(sizeof(void *) == 4, "compiler data requires a 32-bit host ABI");

/* Offsets are part of the interface to these compiler tables.
 * Place the objects in source order without inserting padding between them. */
#define CCM1Q_DATA_START(entry) \
    __asm__(".Lccm1q_data_" #entry) __attribute__((used, section(CCM1Q_DATA_SECTION), aligned(16)))
#define CCM1Q_DATA_AT(entry) \
    __asm__(".Lccm1q_data_" #entry) __attribute__((used, section(CCM1Q_DATA_SECTION), aligned(1)))

/* Keep the zero-initialized span between named objects in their shared ABI layout. */
#define CCM1Q_ZERO_SPAN_NAME_(line) layout_bytes_##line
#define CCM1Q_ZERO_SPAN_NAME(line) CCM1Q_ZERO_SPAN_NAME_(line)
#define CCM1Q_ZERO_SPAN_(qualifiers, count) \
    static qualifiers uint8_t CCM1Q_ZERO_SPAN_NAME(__COUNTER__)[count] \
        __attribute__((used, section(CCM1Q_DATA_SECTION), aligned(1))) = {0}
#define CCM1Q_ZERO_SPAN(count) CCM1Q_ZERO_SPAN_(, count)
#define CCM1Q_CONSTANT_ZERO_SPAN(count) CCM1Q_ZERO_SPAN_(const, count)

/* Keep an untyped anchor so aliases preserve the ELF symbol type
 * and size even when their storage is a typed C object. */
__asm__(".pushsection " CCM1Q_DATA_SECTION "\n"
        ".Lccm1q_data_start:\n"
        ".popsection\n");
#define CCM1Q_DATA_ALIAS(symbol, entry, offset) \
    __asm__(".globl " #symbol "\n" \
            ".set " #symbol ", .Lccm1q_data_start + (.Lccm1q_data_" #entry \
            " - .Lccm1q_data_start) + " #offset "\n");

#endif
