#ifndef CCM1Q_TARGET_PROFILE_H
#define CCM1Q_TARGET_PROFILE_H

/* 004672e0 copies this 16-byte profile from a processor row, then replaces
 * its magic and target index. Options merge the same fields from +4 onward. */
typedef struct SdsTargetProfile {
    unsigned short magic;
    unsigned char target_index;
    unsigned char flags_03;
    unsigned short option_flags_04;
    unsigned short option_flags_06;
    unsigned int option_flags_08;
    unsigned int cpu_flags;
} SdsTargetProfile;

typedef struct SdsTargetProfileEntry {
    const unsigned short *selectors;
    SdsTargetProfile profile;
} SdsTargetProfileEntry;

_Static_assert(sizeof(SdsTargetProfile) == 16, "target profile size");
_Static_assert(__builtin_offsetof(SdsTargetProfile, target_index) == 2, "target profile index");
_Static_assert(__builtin_offsetof(SdsTargetProfile, option_flags_04) == 4, "target option flags");
_Static_assert(__builtin_offsetof(SdsTargetProfile, option_flags_06) == 6, "target option flags");
_Static_assert(__builtin_offsetof(SdsTargetProfile, option_flags_08) == 8, "target option flags");
_Static_assert(__builtin_offsetof(SdsTargetProfile, cpu_flags) == 12, "target CPU flags");
_Static_assert(__builtin_offsetof(SdsTargetProfileEntry, profile) == 4, "target profile entry");
_Static_assert(sizeof(SdsTargetProfileEntry) == 20, "target profile entry size");

#endif
