#ifndef CCM_LINUX_ABI_H
#define CCM_LINUX_ABI_H
#define __cdecl __attribute__((cdecl))
#define __stdcall __attribute__((stdcall))
#define __fastcall __attribute__((fastcall))
#define __thiscall __attribute__((thiscall))
#define __unaligned
_Static_assert(sizeof(void*)==4 && sizeof(long)==4,"ILP32 required");
_Static_assert(sizeof(long double)==8,"Win32 long double required");

#include "../../src/ccm1q/runtime/linux/linux_time32_abi.h"

/* The SDS object-record header precedes its separately supplied word array. */
typedef struct SdsObjectRecordHeader {
    unsigned char unknown_00[2];
    unsigned char word_count;
    unsigned char unknown_03[7];
    unsigned short encoding_flags;
} SdsObjectRecordHeader;
_Static_assert(sizeof(SdsObjectRecordHeader) == 12, "SDS object header size");
_Static_assert(__builtin_offsetof(SdsObjectRecordHeader, word_count) == 2, "SDS object word count");
_Static_assert(__builtin_offsetof(SdsObjectRecordHeader, encoding_flags) == 10, "SDS object flags");

typedef struct SdsTargetEntry {
    const char *name;
    unsigned short magic;
    unsigned short base_processor_magic;
    unsigned char is_option;
    unsigned char family;
    unsigned char family_filter;
    unsigned char unknown_0b;
} SdsTargetEntry;
_Static_assert(sizeof(SdsTargetEntry) == 12, "SDS target entry size");
_Static_assert(__builtin_offsetof(SdsTargetEntry, magic) == 4, "SDS target magic");
_Static_assert(__builtin_offsetof(SdsTargetEntry, base_processor_magic) == 6, "SDS base processor magic");
_Static_assert(__builtin_offsetof(SdsTargetEntry, is_option) == 8, "SDS option flag");
_Static_assert(__builtin_offsetof(SdsTargetEntry, family) == 9, "SDS target family");

#ifdef CCM1Q_TRACE
void ccm_tracef(const char *, const char *, int, const char *, ...);
void *ccm_trace_node(const char *, int, int, const void *, const void *, void *);
void ccm_trace_rule_list(const char *, int, const void *, const void *);
void ccm_trace_rule_choice(const char *, int, const void *, const void *);
void ccm_trace_rule_event(const char *, const char *, int, const void *, const void *);
void ccm_trace_action(const char *, const char *, int, const void *, const void *);
void ccm_trace_node_snapshot(const char *, int, const void *);
void ccm_trace_pre_lowering(const char *, int, const void *);
void ccm_trace_alloc_node(const char *, int, const void *);
void ccm_trace_alloc_site(const char *, int, const void *, const void *);
void ccm_trace_symbol_alloc(const char *, int, const void *);
void ccm_trace_field_type(const char *, int, const void *);
void ccm_trace_nominal_alias(const char *, int, const void *);
void ccm_trace_match_enter(const char *, int, const void *, const void *, unsigned, int, unsigned);
int ccm_trace_match_return(int, const char *, int, const void *, const void *, unsigned, int, unsigned);
void ccm_trace_template(const char *, int, const void *, const void *, const char *, const char *, unsigned);
#endif
#endif
