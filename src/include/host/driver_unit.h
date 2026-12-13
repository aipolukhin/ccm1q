#ifndef CCM1Q_DRIVER_UNIT_H
#define CCM1Q_DRIVER_UNIT_H

#include <stdint.h>

typedef struct InternalSymbolHeader {
    struct InternalSymbolHeader *next;
    unsigned int source_mode;
    unsigned int flags;
} InternalSymbolHeader;

_Static_assert(sizeof(InternalSymbolHeader) == 12, "internal symbol header size");

extern void reset_internal_labels(void);
extern char init_unit_modes(void);
extern int __cdecl begin_unit(char *source, int include_mode);
extern uintptr_t compile_unit(void);

#endif
