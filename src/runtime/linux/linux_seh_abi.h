#ifndef CCM1Q_LINUX_SEH_ABI_H
#define CCM1Q_LINUX_SEH_ABI_H

#include <stddef.h>
#include <stdint.h>

typedef struct CrtExceptionRecord {
    uint32_t status;
    uint32_t flags;
    struct CrtExceptionRecord *previous;
    void *address;
    uint32_t parameter_count;
    uintptr_t information[15];
} CrtExceptionRecord;

typedef struct CrtExceptionPointers {
    const CrtExceptionRecord *record;
    void *context;
} CrtExceptionPointers;

typedef struct CrtSehRegistration CrtSehRegistration;
typedef int CrtSehDispatcher(CrtExceptionRecord *, CrtSehRegistration *, void *, CrtSehRegistration **);

struct CrtSehRegistration {
    CrtSehRegistration *previous;
    CrtSehDispatcher *dispatch;
};

typedef struct CrtSehFrame CrtSehFrame;
typedef struct CrtSehScope {
    int enclosing_level;
    int (*filter)(CrtSehFrame *);
    void (*handler)(CrtSehFrame *);
} CrtSehScope;

struct CrtSehFrame {
    const CrtExceptionPointers *exception;
    CrtSehRegistration registration;
    const CrtSehScope *scopes;
    int level;
    /* Scope callbacks on Win32 use EBP to address their parent frame.
     * The C port passes the frame explicitly. NLG still records these words. */
    uint32_t parent_frame[3];
    void *payload;
};

typedef struct CrtJumpBuffer CrtJumpBuffer;
typedef CrtSehRegistration *(__attribute__((stdcall)) CrtJumpUnwind)(const CrtJumpBuffer *);

struct CrtJumpBuffer {
    uintptr_t ebp, ebx, edi, esi, esp, eip;
    CrtSehRegistration *registration;
    int level;
    uint32_t cookie;
    CrtJumpUnwind *unwind;
    uint32_t unwind_data[6];
};

#define CRT_SEH_END ((CrtSehRegistration *)(uintptr_t)-1)

_Static_assert(offsetof(CrtExceptionRecord, information) == 20, "Win32 exception record");
_Static_assert(sizeof(CrtSehScope) == 12, "Win32 scope table entry");
_Static_assert(sizeof(CrtSehRegistration) == 8, "Win32 exception registration");
_Static_assert(offsetof(CrtSehFrame, level) - offsetof(CrtSehFrame, registration) == 12,
               "Win32 frame try level");
_Static_assert(offsetof(CrtSehFrame, parent_frame) - offsetof(CrtSehFrame, registration) == 16,
               "MSVC scope parent frame");
_Static_assert(sizeof(CrtJumpBuffer) == 64 && offsetof(CrtJumpBuffer, registration) == 24 &&
               offsetof(CrtJumpBuffer, cookie) == 32, "MSVC 64-byte jump buffer");

#endif
