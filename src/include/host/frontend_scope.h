#ifndef CCM1Q_FRONTEND_SCOPE_H
#define CCM1Q_FRONTEND_SCOPE_H

typedef struct SdsScopeEntry {
    unsigned short scope_number;
    unsigned short lookup_floor;
} SdsScopeEntry;

_Static_assert(sizeof(SdsScopeEntry) == 4, "SDS scope stack stride");

void __stdcall advance_counter(void);
void leave_block_scope(int advance);

#endif
