#ifndef CCM_LINUX_ABI_H
#define CCM_LINUX_ABI_H
#define __cdecl __attribute__((cdecl))
#define __stdcall __attribute__((stdcall))
#define __fastcall __attribute__((fastcall))
#define __thiscall __attribute__((thiscall))
#define __unaligned
_Static_assert(sizeof(void*)==4 && sizeof(long)==4,"ILP32 required");
_Static_assert(sizeof(long double)==8,"Win32 long double required");

#include "../../src/runtime/linux/linux_time32_abi.h"

/* The SDS object-record header precedes its separately supplied word array. */
typedef struct SdsObjectRecordHeader {
    unsigned char record_prefix[2];
    unsigned char word_count;
    unsigned char encoding_metadata[7];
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
    unsigned char family_padding;
} SdsTargetEntry;
_Static_assert(sizeof(SdsTargetEntry) == 12, "SDS target entry size");
_Static_assert(__builtin_offsetof(SdsTargetEntry, magic) == 4, "SDS target magic");
_Static_assert(__builtin_offsetof(SdsTargetEntry, base_processor_magic) == 6, "SDS base processor magic");
_Static_assert(__builtin_offsetof(SdsTargetEntry, is_option) == 8, "SDS option flag");
_Static_assert(__builtin_offsetof(SdsTargetEntry, family) == 9, "SDS target family");

#endif
