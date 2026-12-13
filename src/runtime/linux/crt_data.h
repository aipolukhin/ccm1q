#ifndef CCM1Q_LINUX_CRT_DATA_H
#define CCM1Q_LINUX_CRT_DATA_H

#include <stdint.h>

struct CrtExceptionPointers;

typedef void (*CrtInitializer)(void);
typedef void (*SignalHandler)(int);

typedef struct {
    int code;
    const char *text;
} CrtErrorMessage;

typedef struct {
    uint32_t status;
    int signal_number;
    SignalHandler handler;
} CrtExceptionAction;

typedef struct {
    CrtExceptionAction actions[10];
    uint32_t first_floating_action;
    uint32_t floating_action_count;
    uint32_t action_count;
    int floating_subcode;
    const struct CrtExceptionPointers *exception_pointers;
} CrtExceptionTable;

/* Each code page can define two case-folding ranges and four byte classes. */
struct multibyte_case_range {
    uint16_t first;
    uint16_t last;
    uint16_t lowercase_delta;
};

struct msvc_code_page {
    uint32_t page;
    struct multibyte_case_range lowercase[2];
    unsigned char byte_ranges[4][8];
};

_Static_assert(sizeof(CrtExceptionAction) == 12, "CRT exception action");
_Static_assert(__builtin_offsetof(CrtExceptionTable, first_floating_action) == 120,
               "CRT exception table");
_Static_assert(__builtin_offsetof(CrtExceptionTable, exception_pointers) == 136,
               "CRT exception pointers");
_Static_assert(sizeof(CrtErrorMessage) == 8, "CRT error message");
_Static_assert(sizeof(struct msvc_code_page) == 48, "CRT multibyte code page");

#endif
