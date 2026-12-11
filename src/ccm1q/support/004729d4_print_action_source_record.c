/* 004729d4. Describe an indexed source record and its loop-invariance state. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");

/* This view uses the source record fields at +0, +0x18 and +0x48. */
typedef struct SdsDumpSourceRecord {
    long line;
    unsigned int reserved_04[5];
    long index;
    unsigned int reserved_1c[11];
    unsigned char invariance;
} SdsDumpSourceRecord;

_Static_assert(__builtin_offsetof(SdsDumpSourceRecord, index) == 0x18, "record index offset");
_Static_assert(__builtin_offsetof(SdsDumpSourceRecord, invariance) == 0x48, "record invariance offset");
int __cdecl print_action_source_record(FILE *, const SdsDumpSourceRecord *) __asm__("FUN_004729d4");

int __cdecl print_action_source_record(FILE *stream, const SdsDumpSourceRecord *source_record)
{
    static const char *const invariance_names[] = { "UNK", "POSS", "YES", "NO", "YESP", "MOVE" };
    if (!source_record)
        return lib_fprintf(stream, ", no index");
    if (source_record->index == -1)
        lib_fprintf(stream, ", no index");
    else
        lib_fprintf(stream, ", Index: %ld", source_record->index);
    lib_fprintf(stream, ", lineno = %ld", source_record->line);
    const unsigned int kind = source_record->invariance;
    return lib_fprintf(stream, ", inv:%s", kind < sizeof(invariance_names) / sizeof(invariance_names[0])
                       ? invariance_names[kind] : "???");
}
