#ifndef CCM1Q_TARGET_PROFILE_H
#define CCM1Q_TARGET_PROFILE_H

enum TargetFamily {
    TARGET_FAMILY_M68K = 1,
    TARGET_FAMILY_COLDFIRE = 2,
    TARGET_FAMILY_COUNT = 4
};

/* Codes used in target options and object records. */
enum TargetMagic {
    TARGET_OPTION_68881 = 0x0004,
    TARGET_OPTION_68851 = 0x0008,
    TARGET_MAGIC_M68000 = 0x0510,
    TARGET_MAGIC_M68010 = 0x0511,
    TARGET_MAGIC_M68020 = 0x0512,
    TARGET_MAGIC_M68030 = 0x0513,
    TARGET_MAGIC_M68040 = 0x0520,
    TARGET_MAGIC_M68060 = 0x0521,
    TARGET_MAGIC_CPU32 = 0x0522,
    TARGET_MAGIC_CPU32P = 0x0523,
    TARGET_MAGIC_M68332 = 0x0530,
    TARGET_MAGIC_M68EC030 = 0x0531,
    TARGET_MAGIC_M68EC040 = 0x0532,
    TARGET_MAGIC_M68LC040 = 0x0533,
    TARGET_MAGIC_CPU00 = 0x0540,
    TARGET_MAGIC_M68HC000 = 0x0541,
    TARGET_MAGIC_M68EC000 = 0x0542,
    TARGET_MAGIC_M68008 = 0x0543,
    TARGET_MAGIC_M68302 = 0x0550,
    TARGET_MAGIC_M68306 = 0x0551,
    TARGET_MAGIC_SCC68070 = 0x0552,
    TARGET_MAGIC_M68330 = 0x0553,
    TARGET_MAGIC_M68331 = 0x0560,
    TARGET_MAGIC_M68333 = 0x0561,
    TARGET_MAGIC_M68334 = 0x0562,
    TARGET_MAGIC_M68340 = 0x0563,
    TARGET_MAGIC_M68341 = 0x0570,
    TARGET_MAGIC_M68349 = 0x0571,
    TARGET_MAGIC_M68360 = 0x0572,
    TARGET_MAGIC_M68EC060 = 0x0573,
    TARGET_MAGIC_M68LC060 = 0x0580,
    TARGET_MAGIC_M68307 = 0x0581,
    TARGET_MAGIC_M68356 = 0x0582,
    TARGET_MAGIC_M68322 = 0x0583,
    TARGET_MAGIC_M68328 = 0x0590,
    TARGET_MAGIC_MCF5102 = 0x0591,
    TARGET_MAGIC_CPU32X = 0x0592,
    TARGET_MAGIC_DEFAULT_COLDFIRE = 0x0a00,
    TARGET_OPTION_68882 = 0x4000,
    TARGET_MAGIC_PROCESSOR_MASK =
        0xffffu & ~(TARGET_OPTION_68851 | TARGET_OPTION_68881 | TARGET_OPTION_68882)
};

enum M68kInstructionFeatures {
    M68K_STACK_ALIGN_LONG = 0x0008,
    M68K_FPU_MOVE_CONSTANT = 0x0020,
    M68K_FPU_BRANCH = 0x0080
};

enum M68kAddressingFeatures {
    M68K_ADDRESS_SCALED_INDEX = 0x0002
};

#define M68K_CPU_FPU                    0x00000002u
#define M68K_CPU_BIT_FIELD              0x00000080u
#define M68K_CPU_RETURN_AND_DEALLOCATE  0x00002000u
#define M68K_CPU_ENHANCED_BYTE_RULES    0x00004000u
#define M68K_CPU_FPU_FINTRZ             0x08000000u
#define M68K_CPU_LONG_BRANCH_AND_LINK   0x10000000u
#define M68K_CPU_LONG_MULTIPLY_DIVIDE   0x80000000u

/* A processor supplies the initial profile. Target options add features. */
typedef struct SdsTargetProfile {
    unsigned short magic;
    unsigned char target_index;
    unsigned char reserved;
    unsigned short instruction_features;
    unsigned short addressing_features;
    unsigned int auxiliary_features;
    unsigned int cpu_flags;
} SdsTargetProfile;

extern SdsTargetProfile target_profile;

typedef struct SdsTargetProfileEntry {
    const unsigned short *selectors;
    SdsTargetProfile profile;
} SdsTargetProfileEntry;

_Static_assert(sizeof(SdsTargetProfile) == 16, "target profile size");
_Static_assert(__builtin_offsetof(SdsTargetProfile, target_index) == 2, "target profile index");
_Static_assert(__builtin_offsetof(SdsTargetProfile, instruction_features) == 4, "target option flags");
_Static_assert(__builtin_offsetof(SdsTargetProfile, addressing_features) == 6, "target option flags");
_Static_assert(__builtin_offsetof(SdsTargetProfile, auxiliary_features) == 8, "target option flags");
_Static_assert(__builtin_offsetof(SdsTargetProfile, cpu_flags) == 12, "target CPU flags");
_Static_assert(__builtin_offsetof(SdsTargetProfileEntry, profile) == 4, "target profile entry");
_Static_assert(sizeof(SdsTargetProfileEntry) == 20, "target profile entry size");

int trgt_init(unsigned short magic, int target_index);
void select_arithmetic_and_condition_rules(void);
void select_bit_field_test_rule(void);
void select_byte_extension_rule(void);
void select_displacement_address_form(void);
void select_fbcc_condition_rules(void);
void select_fpu_condition_value_extension_rule(void);
void select_fpu_rule_tables(void);
void select_indexed_address_rules(void);
void select_long_multiply_assign_rules(void);
void select_scaled_index_forms(void);

#endif
