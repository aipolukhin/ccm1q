#ifndef CCM1Q_LINUX_CONSOLE_TABLES_H
#define CCM1Q_LINUX_CONSOLE_TABLES_H

#include <stdint.h>

/* The enhanced scan code is followed by normal, shift, control and alt pairs. */
struct extended_key_map {
    uint16_t scan_code;
    unsigned char code[4][2];
};

_Static_assert(sizeof(struct extended_key_map) == 10, "extended console key record size");

#endif
