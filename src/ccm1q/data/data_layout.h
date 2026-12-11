#ifndef CCM1Q_DATA_LAYOUT_H
#define CCM1Q_DATA_LAYOUT_H

#include <stdint.h>

_Static_assert(sizeof(void *) == 4, "compiler data requires a 32-bit host ABI");

/* The original offsets are part of the interface to the recovered code.
 * Place the objects in source order without inserting padding between them. */
#define CCM1Q_DATA_START(address) \
    __asm__(".Lccm1q_data_" #address) __attribute__((used, section(CCM1Q_DATA_SECTION), aligned(16)))
#define CCM1Q_DATA_AT(address) \
    __asm__(".Lccm1q_data_" #address) __attribute__((used, section(CCM1Q_DATA_SECTION), aligned(1)))

/* Keep an untyped anchor so aliases preserve the original ELF symbol type
 * and size even when their storage is a typed C object. */
__asm__(".pushsection " CCM1Q_DATA_SECTION "\n"
        ".Lccm1q_data_start:\n"
        ".popsection\n");
#define CCM1Q_DATA_ALIAS(symbol, address, offset) \
    __asm__(".globl " #symbol "\n" \
            ".set " #symbol ", .Lccm1q_data_start + (.Lccm1q_data_" #address \
            " - .Lccm1q_data_start) + " #offset "\n");

#endif
