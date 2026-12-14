/* Processor names, feature profiles and target register names. */

/* Processor names and option spellings, in target matching order. */
static SdsTargetEntry target_names[46] CCM1Q_DATA_AT(target_names) = {
    { .name = ref_target_name_68000, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu00, .magic = TARGET_MAGIC_CPU00,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68010, .magic = TARGET_MAGIC_M68010,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68020, .magic = TARGET_MAGIC_M68020,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68030, .magic = TARGET_MAGIC_M68030,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68040, .magic = TARGET_MAGIC_M68040,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68060, .magic = TARGET_MAGIC_M68060,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_mcf5102, .magic = TARGET_MAGIC_MCF5102,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu32, .magic = TARGET_MAGIC_CPU32,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu32p, .magic = TARGET_MAGIC_CPU32P,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec030, .magic = TARGET_MAGIC_M68EC030,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec040, .magic = TARGET_MAGIC_M68EC040,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68lc040, .magic = TARGET_MAGIC_M68LC040,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec060, .magic = TARGET_MAGIC_M68EC060,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68lc060, .magic = TARGET_MAGIC_M68LC060,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68hc000, .magic = TARGET_MAGIC_M68HC000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec000, .magic = TARGET_MAGIC_M68EC000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68008, .magic = TARGET_MAGIC_M68008,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68302, .magic = TARGET_MAGIC_M68302,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68306, .magic = TARGET_MAGIC_M68306,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68307, .magic = TARGET_MAGIC_M68307,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68322, .magic = TARGET_MAGIC_M68322,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68328, .magic = TARGET_MAGIC_M68328,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68356, .magic = TARGET_MAGIC_M68356,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_scc68070, .magic = TARGET_MAGIC_SCC68070,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_tmp68301, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_tmp68303, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_tmp68305, .magic = TARGET_MAGIC_M68000,
      .base_processor_magic = TARGET_MAGIC_CPU00,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68012, .magic = TARGET_MAGIC_M68010,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68330, .magic = TARGET_MAGIC_M68330,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68331, .magic = TARGET_MAGIC_M68331,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68332, .magic = TARGET_MAGIC_M68332,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68333, .magic = TARGET_MAGIC_M68333,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68f333, .magic = TARGET_MAGIC_M68333,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68334, .magic = TARGET_MAGIC_M68334,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68340, .magic = TARGET_MAGIC_M68340,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68341, .magic = TARGET_MAGIC_M68341,
      .base_processor_magic = TARGET_MAGIC_CPU32,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68349, .magic = TARGET_MAGIC_M68349,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68360, .magic = TARGET_MAGIC_M68360,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_quicc, .magic = TARGET_MAGIC_M68360,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_cpu32x, .magic = TARGET_MAGIC_CPU32X,
      .base_processor_magic = TARGET_MAGIC_CPU32P,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68ec020, .magic = TARGET_MAGIC_M68020,
      .base_processor_magic = 0x0000,
      .is_option = 0, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68851, .magic = TARGET_OPTION_68851,
      .base_processor_magic = 0x0000,
      .is_option = 1, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68881, .magic = TARGET_OPTION_68881,
      .base_processor_magic = 0x0000,
      .is_option = 1, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    { .name = ref_target_name_68882, .magic = TARGET_OPTION_68882,
      .base_processor_magic = 0x0000,
      .is_option = 1, .family = TARGET_FAMILY_M68K, .family_filter = TARGET_FAMILY_M68K },
    {0},
};
static uint16_t target_family_masks[TARGET_FAMILY_COUNT] CCM1Q_DATA_AT(target_family_masks) = {
    [TARGET_FAMILY_M68K] = TARGET_OPTION_68851 | TARGET_OPTION_68881 | TARGET_OPTION_68882,
    [TARGET_FAMILY_COLDFIRE] = TARGET_OPTION_68881,
};
static const char *m68k_processor_help_names[38] CCM1Q_DATA_AT(m68k_processor_help_names) = {
    ref_a68000_0, ref_a68008_0, ref_a68010_0,
    ref_a68012_0, ref_a68020_0, ref_a68030_0,
    ref_a68040_0, ref_a68060_0, mcf5102_text,
    ref_a68302_0, ref_a68306_0, ref_a68307_0,
    ref_a68322_0, ref_a68328_0, ref_a68356_0,
    cpu32_text, ref_a68330_0, ref_a68331_0,
    ref_a68332_0, ref_a68f333_0, ref_a68334_0,
    ref_a68340_0, ref_a68341_0, cpu32_p_text,
    ref_a68349_0, ref_a68360_0, ref_a68hc000_0,
    ref_a68ec000_0, ref_a68ec020_0, ref_a68ec030_0,
    ref_a68ec040_0, ref_a68lc040_0, ref_a68ec060_0,
    ref_a68lc060_0, scc68070_text, tmp68301_text,
    tmp68303_text, tmp68305_text,
};
CCM1Q_ZERO_SPAN(8);
static const char *m68k_feature_help_names[5] CCM1Q_DATA_AT(m68k_feature_help_names) = {
    ref_a68851_0, ref_a68881_0, ref_a68882_0,
    ref_a6885168881, ref_a6885168882,
};
CCM1Q_ZERO_SPAN(4);
static const char *cpu32_processor_help_names[12] CCM1Q_DATA_AT(cpu32_processor_help_names) = {
    cpu32_3_text, ref_a68330_1, ref_a68331_1,
    ref_a68332_1, ref_a68f333_1, ref_a68334_1,
    ref_a68340_1, ref_a68341_1, cpu32_p_2_text,
    ref_a68349_1, ref_a68360_1, cpu32_x_text,
};
CCM1Q_ZERO_SPAN(8);
static const char *coldfire_processor_help_names[7] CCM1Q_DATA_AT(coldfire_processor_help_names) = {
    mcf5200_text, mcf5202_text, mcf5203_text,
    mcf5204_text, mcf5206_text, mcf5206_e_text,
    mcf5307_text,
};
CCM1Q_ZERO_SPAN(12);
static int32_t register_part_layout CCM1Q_DATA_AT(register_part_layout) = 0;
CCM1Q_ZERO_SPAN(4);
static uint32_t target_byte_order_prefix[6] CCM1Q_DATA_AT(target_byte_order_prefix) = { 1, 0, 0x00000123u, 0, 0, 0 };
static uint32_t byte_order_word CCM1Q_DATA_AT(byte_order_word) = 0x01234567;
CCM1Q_ZERO_SPAN(4);
/* Processor and feature selectors in profile matching order. */
static unsigned short m68000_profile_selectors[] CCM1Q_DATA_AT(m68000_profile_selectors) = {
    TARGET_MAGIC_M68000, TARGET_MAGIC_CPU00, TARGET_MAGIC_M68HC000, TARGET_MAGIC_M68EC000,
    TARGET_MAGIC_M68008, TARGET_MAGIC_M68302, TARGET_MAGIC_M68306, TARGET_MAGIC_M68307,
    TARGET_MAGIC_M68322, TARGET_MAGIC_M68328, TARGET_MAGIC_M68356, 0,
};
static unsigned short scc68070_profile_selectors[] CCM1Q_DATA_AT(scc68070_profile_selectors) = {
    TARGET_MAGIC_SCC68070, 0,
};
static unsigned short m68010_profile_selectors[] CCM1Q_DATA_AT(m68010_profile_selectors) = {
    TARGET_MAGIC_M68010, 0,
};
static unsigned short m68020_profile_selectors[] CCM1Q_DATA_AT(m68020_profile_selectors) = {
    TARGET_MAGIC_M68020, 0,
};
static unsigned short m68030_profile_selectors[] CCM1Q_DATA_AT(m68030_profile_selectors) = {
    TARGET_MAGIC_M68030, 0,
};
static unsigned short m68040_profile_selectors[] CCM1Q_DATA_AT(m68040_profile_selectors) = {
    TARGET_MAGIC_M68040, 0,
};
static unsigned short m68060_profile_selectors[] CCM1Q_DATA_AT(m68060_profile_selectors) = {
    TARGET_MAGIC_M68060, 0,
};
static unsigned short cpu32_profile_selectors[] CCM1Q_DATA_AT(cpu32_profile_selectors) = {
    TARGET_MAGIC_CPU32, TARGET_MAGIC_M68331, TARGET_MAGIC_M68332, TARGET_MAGIC_M68333,
    TARGET_MAGIC_M68334, 0, 0, 0,
};
static unsigned short m68330_profile_selectors[] CCM1Q_DATA_AT(m68330_profile_selectors) = {
    TARGET_MAGIC_M68330, TARGET_MAGIC_M68340, TARGET_MAGIC_M68341, 0,
};
static unsigned short cpu32p_profile_selectors[] CCM1Q_DATA_AT(cpu32p_profile_selectors) = {
    TARGET_MAGIC_CPU32P, 0,
};
static unsigned short m68349_profile_selectors[] CCM1Q_DATA_AT(m68349_profile_selectors) = {
    TARGET_MAGIC_M68349, 0,
};
static unsigned short m68360_profile_selectors[] CCM1Q_DATA_AT(m68360_profile_selectors) = {
    TARGET_MAGIC_M68360, 0,
};
static unsigned short m68ec030_profile_selectors[] CCM1Q_DATA_AT(m68ec030_profile_selectors) = {
    TARGET_MAGIC_M68EC030, 0,
};
static unsigned short m68ec040_profile_selectors[] CCM1Q_DATA_AT(m68ec040_profile_selectors) = {
    TARGET_MAGIC_M68EC040, TARGET_MAGIC_MCF5102, 0, 0,
};
static unsigned short m68lc040_profile_selectors[] CCM1Q_DATA_AT(m68lc040_profile_selectors) = {
    TARGET_MAGIC_M68LC040, 0,
};
static unsigned short m68ec060_profile_selectors[] CCM1Q_DATA_AT(m68ec060_profile_selectors) = {
    TARGET_MAGIC_M68EC060, 0,
};
static unsigned short m68lc060_profile_selectors[] CCM1Q_DATA_AT(m68lc060_profile_selectors) = {
    TARGET_MAGIC_M68LC060, 0, 0, 0,
};
static unsigned short coldfire_base_profile_selectors[] CCM1Q_DATA_AT(coldfire_base_profile_selectors) = {
    TARGET_MAGIC_DEFAULT_COLDFIRE, 0x0a01, 0, 0,
};
static unsigned short coldfire_profile_02_selectors[] CCM1Q_DATA_AT(coldfire_profile_02_selectors) = {
    0x0a02, 0x0a03, 0, 0,
};
static unsigned short coldfire_profile_11_selectors[] CCM1Q_DATA_AT(coldfire_profile_11_selectors) = {
    0x0a11, 0x0a10, 0, 0,
};
static unsigned short coldfire_profile_12_selectors[] CCM1Q_DATA_AT(coldfire_profile_12_selectors) = {
    0x0a12, 0,
};
static unsigned short coldfire_profile_20_selectors[] CCM1Q_DATA_AT(coldfire_profile_20_selectors) = {
    0x0a20, 0,
};
static unsigned short mmu_option_selectors[] CCM1Q_DATA_AT(mmu_option_selectors) = {
    TARGET_OPTION_68851, 0, 0, 0,
};
static unsigned short fpu_option_selectors[] CCM1Q_DATA_AT(fpu_option_selectors) = {
    TARGET_OPTION_68881, TARGET_OPTION_68882, 0, 0,
};

/* Default CPU profiles selected by the processor magic word. */
static SdsTargetProfileEntry target_processor_profiles[23] CCM1Q_DATA_AT(target_processor_profiles) = {
    { .selectors = ref_m68000_profile_selectors,
      .profile = { .instruction_features = 0x2000, .addressing_features = 0x0001,
                   .auxiliary_features = 0x00000001, .cpu_flags = 0x00000001 } },
    { .selectors = ref_scc68070_profile_selectors,
      .profile = { .instruction_features = 0x2001, .addressing_features = 0x0001,
                   .auxiliary_features = 0x00000001, .cpu_flags = 0x00000001 } },
    { .selectors = ref_m68010_profile_selectors,
      .profile = { .instruction_features = 0x2001, .addressing_features = 0x0001,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0x0003a021 } },
    { .selectors = ref_m68020_profile_selectors,
      .profile = { .instruction_features = 0x201f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0000007d, .cpu_flags = 0xf003fbb9 } },
    { .selectors = ref_m68030_profile_selectors,
      .profile = { .instruction_features = 0x201f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x00008f7d, .cpu_flags = 0xf00bfbb1 } },
    { .selectors = ref_m68040_profile_selectors,
      .profile = { .instruction_features = 0x221f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0007003f, .cpu_flags = 0xf017f7b7 } },
    { .selectors = ref_m68060_profile_selectors,
      .profile = { .instruction_features = 0x23df, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0039002f, .cpu_flags = 0xfb07f7b7 } },
    { .selectors = ref_cpu32_profile_selectors,
      .profile = { .instruction_features = 0x3013, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68330_profile_selectors,
      .profile = { .instruction_features = 0x3413, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_cpu32p_profile_selectors,
      .profile = { .instruction_features = 0x301f, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68349_profile_selectors,
      .profile = { .instruction_features = 0x341f, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68360_profile_selectors,
      .profile = { .instruction_features = 0x3c1f, .addressing_features = 0x0003,
                   .auxiliary_features = 0x0000000d, .cpu_flags = 0xf103f261 } },
    { .selectors = ref_m68ec030_profile_selectors,
      .profile = { .instruction_features = 0x201f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0000817d, .cpu_flags = 0xf043fbb1 } },
    { .selectors = ref_m68ec040_profile_selectors,
      .profile = { .instruction_features = 0x221f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0001003d, .cpu_flags = 0xf087f7b1 } },
    { .selectors = ref_m68lc040_profile_selectors,
      .profile = { .instruction_features = 0x221f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0007003d, .cpu_flags = 0xf017f7b1 } },
    { .selectors = ref_m68ec060_profile_selectors,
      .profile = { .instruction_features = 0x225f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0031002d, .cpu_flags = 0xf507f7b1 } },
    { .selectors = ref_m68lc060_profile_selectors,
      .profile = { .instruction_features = 0x225f, .addressing_features = 0x0007,
                   .auxiliary_features = 0x0039002d, .cpu_flags = 0xf307f7b1 } },
    { .selectors = ref_coldfire_base_profile_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0x10000004, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_02_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0x38000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_11_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0xf8000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_12_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0xfc000024, .cpu_flags = 0x7081d491 } },
    { .selectors = ref_coldfire_profile_20_selectors,
      .profile = { .instruction_features = 0x8008, .addressing_features = 0x0007,
                   .auxiliary_features = 0xfe000024, .cpu_flags = 0x7081d491 } },
    {0},
};
CCM1Q_ZERO_SPAN(4);

/* Optional processor features merged into the selected profile. */
static SdsTargetProfileEntry target_option_profiles[3] CCM1Q_DATA_AT(target_option_profiles) = {
    { .selectors = ref_mmu_option_selectors,
      .profile = { .instruction_features = 0x0000, .addressing_features = 0x0000,
                   .auxiliary_features = 0x00007f00, .cpu_flags = 0x00200000 } },
    { .selectors = ref_fpu_option_selectors,
      .profile = { .instruction_features = 0x0020, .addressing_features = 0x0000,
                   .auxiliary_features = 0x00000002, .cpu_flags = 0x08000002 } },
    {0},
};
CCM1Q_ZERO_SPAN(4);
static char text_cc68000[8] CCM1Q_DATA_AT(text_cc68000) = "cc68000";

/* Register spelling table in backend register-index order. */
static const char * register_names[25] CCM1Q_DATA_AT(register_names) = {
    ref_text_d0,
    ref_text_d1,
    ref_text_d2,
    ref_text_d3,
    ref_text_d4,
    ref_text_d5,
    ref_text_d6,
    ref_text_d7,
    ref_text_a0,
    ref_text_a1,
    ref_text_a2,
    ref_text_a3,
    ref_text_a4,
    ref_text_a5,
    ref_text_a6_4,
    ref_text_a7_6,
    ref_text_fp0,
    ref_text_fp1,
    ref_text_fp2,
    ref_text_fp3,
    ref_text_fp4,
    ref_text_fp5,
    ref_text_fp6,
    ref_text_fp7,
    0,
};
CCM1Q_ZERO_SPAN(4);

/* Branch condition spellings used by the assembly emitter. */
static const char * branch_condition_names[23] CCM1Q_DATA_AT(branch_condition_names) = {
    empty_register_spelling_text,
    ref_text_eq,
    ref_text_ne,
    ref_text_lt,
    ref_text_ge,
    ref_text_gt,
    ref_text_le,
    ref_text_lo,
    ref_text_hs,
    ref_text_hi,
    ref_text_ls,
    ref_text_t_0,
    ref_float_condition_false_suffix,
    ref_text_eq_0,
    ref_text_ne_0,
    ref_text_gt_0,
    ref_text_ngt,
    ref_text_ge_0,
    ref_text_nge,
    ref_text_lt_0,
    ref_text_nlt,
    ref_text_le_0,
    ref_text_nle,
};
CCM1Q_ZERO_SPAN(4);
static const void * assembler_field_width_spelling CCM1Q_DATA_AT(assembler_field_width_spelling) = ref_assembler_column_width_text;
static uint8_t float_rules_flag CCM1Q_DATA_AT(float_rules_flag) = 0;
CCM1Q_ZERO_SPAN(3);
static char register_placeholder_text[TARGET_REGISTER_COUNT][4] CCM1Q_DATA_AT(register_placeholder_text) = {
    "&0&", "&0&", "&0&", "&0&", "&0&", "&0&",
    "&0&", "&0&", "&0&", "&0&", "&0&", "&0&",
    "&0&", "&0&", "&0&", "&0&", "&0&", "&0&",
    "&0&", "&0&", "&0&", "&0&", "&0&", "&0&",
};

/* Register placeholders in the same index order as the register names. */
static const char * register_placeholders[24] CCM1Q_DATA_AT(register_placeholders) = {
    register_placeholder_text_text,
    register_placeholder_1_text,
    register_placeholder_2_text,
    register_placeholder_3_text,
    register_placeholder_4_text,
    register_placeholder_5_text,
    register_placeholder_6_text,
    register_placeholder_7_text,
    register_placeholder_8_text,
    register_placeholder_9_text,
    register_placeholder_10_text,
    register_placeholder_11_text,
    register_placeholder_12_text,
    register_placeholder_13_text,
    register_placeholder_14_text,
    register_placeholder_15_text,
    register_placeholder_16_text,
    register_placeholder_17_text,
    register_placeholder_18_text,
    register_placeholder_19_text,
    register_placeholder_20_text,
    register_placeholder_21_text,
    register_placeholder_22_text,
    register_placeholder_23_text,
};
static uint8_t shift_registers_allowed CCM1Q_DATA_AT(shift_registers_allowed) = 1;
CCM1Q_ZERO_SPAN(3);
static uint8_t register_count CCM1Q_DATA_AT(register_count) = 0x18;
CCM1Q_ZERO_SPAN(3);
static uint8_t reuse_address_nodes CCM1Q_DATA_AT(reuse_address_nodes) = 1;
CCM1Q_ZERO_SPAN(3);
static uint8_t shift_assignments_normalized CCM1Q_DATA_AT(shift_assignments_normalized) = 1;
CCM1Q_ZERO_SPAN(3);
static uint8_t split_constant_compound_assignments CCM1Q_DATA_AT(split_constant_compound_assignments) = 1;
CCM1Q_ZERO_SPAN(7);
/* Natural object alignment for each size reported by the target type table. */
static char type_alignment_by_size[16] CCM1Q_DATA_AT(type_alignment_by_size) = {
    [0] = 1,
    [1] = 1,
    [2] = 2,
    [4] = 2,
    [8] = 2,
};
static int16_t target_alignment_terms[44] CCM1Q_DATA_AT(target_alignment_terms) = {
    -1, 2, 4, 0, 1, -2, 4, 0,
    2, -4, 0, 0, 2, -4, 0, 0,
    -4, 8, 0, 0, 4, -8, 0, 0,
    4, -8, 0, 0, 2, -4, 0, 0,
    2, -4, 0, 0, -2, 4, 0, 0,
    -2, 4, 0, 0,
};
static uint8_t size_type_signed CCM1Q_DATA_AT(size_type_signed) = 1;
CCM1Q_ZERO_SPAN(3);
static char target_name_68000[8] CCM1Q_DATA_AT(target_name_68000) = "68000";
static char target_name_cpu00[8] CCM1Q_DATA_AT(target_name_cpu00) = "CPU00";
static char target_name_68010[8] CCM1Q_DATA_AT(target_name_68010) = "68010";
static char target_name_68020[8] CCM1Q_DATA_AT(target_name_68020) = "68020";
static char target_name_68030[8] CCM1Q_DATA_AT(target_name_68030) = "68030";
static char target_name_68040[8] CCM1Q_DATA_AT(target_name_68040) = "68040";
static char target_name_68060[8] CCM1Q_DATA_AT(target_name_68060) = "68060";
static char target_name_mcf5102[8] CCM1Q_DATA_AT(target_name_mcf5102) = "MCF5102";
static char target_name_cpu32[8] CCM1Q_DATA_AT(target_name_cpu32) = "CPU32";
static char target_name_cpu32p[8] CCM1Q_DATA_AT(target_name_cpu32p) = "CPU32P";
static char target_name_68ec030[8] CCM1Q_DATA_AT(target_name_68ec030) = "68EC030";
static char target_name_68ec040[8] CCM1Q_DATA_AT(target_name_68ec040) = "68EC040";
static char target_name_68lc040[8] CCM1Q_DATA_AT(target_name_68lc040) = "68LC040";
static char target_name_68ec060[8] CCM1Q_DATA_AT(target_name_68ec060) = "68EC060";
static char target_name_68lc060[8] CCM1Q_DATA_AT(target_name_68lc060) = "68LC060";
static char target_name_68hc000[8] CCM1Q_DATA_AT(target_name_68hc000) = "68HC000";
static char target_name_68ec000[8] CCM1Q_DATA_AT(target_name_68ec000) = "68EC000";
static char target_name_68008[8] CCM1Q_DATA_AT(target_name_68008) = "68008";
static char target_name_68302[8] CCM1Q_DATA_AT(target_name_68302) = "68302";
static char target_name_68306[8] CCM1Q_DATA_AT(target_name_68306) = "68306";
static char target_name_68307[8] CCM1Q_DATA_AT(target_name_68307) = "68307";
static char target_name_68322[8] CCM1Q_DATA_AT(target_name_68322) = "68322";
static char target_name_68328[8] CCM1Q_DATA_AT(target_name_68328) = "68328";
static char target_name_68356[8] CCM1Q_DATA_AT(target_name_68356) = "68356";
static char target_name_scc68070[12] CCM1Q_DATA_AT(target_name_scc68070) = "SCC68070";
static char target_name_tmp68301[12] CCM1Q_DATA_AT(target_name_tmp68301) = "TMP68301";
static char target_name_tmp68303[12] CCM1Q_DATA_AT(target_name_tmp68303) = "TMP68303";
static char target_name_tmp68305[12] CCM1Q_DATA_AT(target_name_tmp68305) = "TMP68305";
static char target_name_68012[8] CCM1Q_DATA_AT(target_name_68012) = "68012";
static char target_name_68330[8] CCM1Q_DATA_AT(target_name_68330) = "68330";
static char target_name_68331[8] CCM1Q_DATA_AT(target_name_68331) = "68331";
static char target_name_68332[8] CCM1Q_DATA_AT(target_name_68332) = "68332";
static char target_name_68333[8] CCM1Q_DATA_AT(target_name_68333) = "68333";
static char target_name_68f333[8] CCM1Q_DATA_AT(target_name_68f333) = "68F333";
static char target_name_68334[8] CCM1Q_DATA_AT(target_name_68334) = "68334";
static char target_name_68340[8] CCM1Q_DATA_AT(target_name_68340) = "68340";
static char target_name_68341[8] CCM1Q_DATA_AT(target_name_68341) = "68341";
static char target_name_68349[8] CCM1Q_DATA_AT(target_name_68349) = "68349";
static char target_name_68360[8] CCM1Q_DATA_AT(target_name_68360) = "68360";
static char target_name_quicc[8] CCM1Q_DATA_AT(target_name_quicc) = "QUICC";
static char target_name_cpu32x[8] CCM1Q_DATA_AT(target_name_cpu32x) = "CPU32X";
static char target_name_68ec020[8] CCM1Q_DATA_AT(target_name_68ec020) = "68EC020";
static char target_name_68851[8] CCM1Q_DATA_AT(target_name_68851) = "68851";
static char target_name_68881[8] CCM1Q_DATA_AT(target_name_68881) = "68881";
static char target_name_68882[8] CCM1Q_DATA_AT(target_name_68882) = "68882";
static char text_data_68000[8] CCM1Q_DATA_AT(text_data_68000) = "68000";
static char text_data_68008[8] CCM1Q_DATA_AT(text_data_68008) = "68008";
static char text_data_68010[8] CCM1Q_DATA_AT(text_data_68010) = "68010";
static char text_data_68012[8] CCM1Q_DATA_AT(text_data_68012) = "68012";
static char text_data_68020[8] CCM1Q_DATA_AT(text_data_68020) = "68020";
static char text_data_68030[8] CCM1Q_DATA_AT(text_data_68030) = "68030";
static char text_data_68040[8] CCM1Q_DATA_AT(text_data_68040) = "68040";
static char text_data_68060[8] CCM1Q_DATA_AT(text_data_68060) = "68060";
static char text_mcf5102[8] CCM1Q_DATA_AT(text_mcf5102) = "MCF5102";
static char text_data_68302[8] CCM1Q_DATA_AT(text_data_68302) = "68302";
static char text_data_68306[8] CCM1Q_DATA_AT(text_data_68306) = "68306";
static char text_data_68307[8] CCM1Q_DATA_AT(text_data_68307) = "68307";
static char text_data_68322[8] CCM1Q_DATA_AT(text_data_68322) = "68322";
static char text_data_68328[8] CCM1Q_DATA_AT(text_data_68328) = "68328";
static char text_data_68356[8] CCM1Q_DATA_AT(text_data_68356) = "68356";
static char text_cpu32[8] CCM1Q_DATA_AT(text_cpu32) = "CPU32";
static char text_data_68330[8] CCM1Q_DATA_AT(text_data_68330) = "68330";
static char text_data_68331[8] CCM1Q_DATA_AT(text_data_68331) = "68331";
static char text_data_68332[8] CCM1Q_DATA_AT(text_data_68332) = "68332";
static char text_data_68_f333[8] CCM1Q_DATA_AT(text_data_68_f333) = "68F333";
static char text_data_68334[8] CCM1Q_DATA_AT(text_data_68334) = "68334";
static char text_data_68340[8] CCM1Q_DATA_AT(text_data_68340) = "68340";
static char text_data_68341[8] CCM1Q_DATA_AT(text_data_68341) = "68341";
static char text_cpu32_p[8] CCM1Q_DATA_AT(text_cpu32_p) = "CPU32P";
static char text_data_68349[8] CCM1Q_DATA_AT(text_data_68349) = "68349";
static char text_data_68360[8] CCM1Q_DATA_AT(text_data_68360) = "68360";
static char text_data_68_hc000[8] CCM1Q_DATA_AT(text_data_68_hc000) = "68HC000";
static char text_data_68_ec000[8] CCM1Q_DATA_AT(text_data_68_ec000) = "68EC000";
static char text_data_68_ec020[8] CCM1Q_DATA_AT(text_data_68_ec020) = "68EC020";
static char text_data_68_ec030[8] CCM1Q_DATA_AT(text_data_68_ec030) = "68EC030";
static char text_data_68_ec040[8] CCM1Q_DATA_AT(text_data_68_ec040) = "68EC040";
static char text_data_68_lc040[8] CCM1Q_DATA_AT(text_data_68_lc040) = "68LC040";
static char text_data_68_ec060[8] CCM1Q_DATA_AT(text_data_68_ec060) = "68EC060";
static char text_data_68_lc060[8] CCM1Q_DATA_AT(text_data_68_lc060) = "68LC060";
static char text_scc68070[12] CCM1Q_DATA_AT(text_scc68070) = "SCC68070";
static char text_tmp68301[12] CCM1Q_DATA_AT(text_tmp68301) = "TMP68301";
static char text_tmp68303[12] CCM1Q_DATA_AT(text_tmp68303) = "TMP68303";
static char text_tmp68305[12] CCM1Q_DATA_AT(text_tmp68305) = "TMP68305";
static char text_data_68851[8] CCM1Q_DATA_AT(text_data_68851) = "68851";
static char text_data_68881[8] CCM1Q_DATA_AT(text_data_68881) = "68881";
static char text_data_68882[8] CCM1Q_DATA_AT(text_data_68882) = "68882";
static char text_data_68851_68881[12] CCM1Q_DATA_AT(text_data_68851_68881) = "68851/68881";
static char text_data_68851_68882[12] CCM1Q_DATA_AT(text_data_68851_68882) = "68851/68882";
static char text_cpu32_3[8] CCM1Q_DATA_AT(text_cpu32_3) = "CPU32";
static char text_data_68330_2[8] CCM1Q_DATA_AT(text_data_68330_2) = "68330";
static char text_data_68331_2[8] CCM1Q_DATA_AT(text_data_68331_2) = "68331";
static char text_data_68332_2[8] CCM1Q_DATA_AT(text_data_68332_2) = "68332";
static char text_data_68_f333_2[8] CCM1Q_DATA_AT(text_data_68_f333_2) = "68F333";
static char text_data_68334_2[8] CCM1Q_DATA_AT(text_data_68334_2) = "68334";
static char text_data_68340_2[8] CCM1Q_DATA_AT(text_data_68340_2) = "68340";
static char text_data_68341_2[8] CCM1Q_DATA_AT(text_data_68341_2) = "68341";
static char text_cpu32_p_2[8] CCM1Q_DATA_AT(text_cpu32_p_2) = "CPU32P";
static char text_data_68349_2[8] CCM1Q_DATA_AT(text_data_68349_2) = "68349";
static char text_data_68360_2[8] CCM1Q_DATA_AT(text_data_68360_2) = "68360";
static char text_cpu32_x[8] CCM1Q_DATA_AT(text_cpu32_x) = "CPU32X";
static char text_mcf5200[8] CCM1Q_DATA_AT(text_mcf5200) = "MCF5200";
static char text_mcf5202[8] CCM1Q_DATA_AT(text_mcf5202) = "MCF5202";
static char text_mcf5203[8] CCM1Q_DATA_AT(text_mcf5203) = "MCF5203";
static char text_mcf5204[8] CCM1Q_DATA_AT(text_mcf5204) = "MCF5204";
static char text_mcf5206[8] CCM1Q_DATA_AT(text_mcf5206) = "MCF5206";
static char text_mcf5206_e[12] CCM1Q_DATA_AT(text_mcf5206_e) = "MCF5206E";
static char text_mcf5307[8] CCM1Q_DATA_AT(text_mcf5307) = "MCF5307";
static char text_d0[4] CCM1Q_DATA_AT(text_d0) = "D0";
static char text_d1[4] CCM1Q_DATA_AT(text_d1) = "D1";
static char text_d2[4] CCM1Q_DATA_AT(text_d2) = "D2";
static char text_d3[4] CCM1Q_DATA_AT(text_d3) = "D3";
static char text_d4[4] CCM1Q_DATA_AT(text_d4) = "D4";
static char text_d5[4] CCM1Q_DATA_AT(text_d5) = "D5";
static char text_d6[4] CCM1Q_DATA_AT(text_d6) = "D6";
static char text_d7[4] CCM1Q_DATA_AT(text_d7) = "D7";
static char text_a0[4] CCM1Q_DATA_AT(text_a0) = "A0";
static char text_a1[4] CCM1Q_DATA_AT(text_a1) = "A1";
static char text_a2[4] CCM1Q_DATA_AT(text_a2) = "A2";
static char text_a3[4] CCM1Q_DATA_AT(text_a3) = "A3";
static char text_a4[4] CCM1Q_DATA_AT(text_a4) = "A4";
static char text_a5[4] CCM1Q_DATA_AT(text_a5) = "A5";
static char text_a6_4[4] CCM1Q_DATA_AT(text_a6_4) = "A6";
static char text_a7_6[4] CCM1Q_DATA_AT(text_a7_6) = "A7";
static char text_fp0[4] CCM1Q_DATA_AT(text_fp0) = "FP0";
static char text_fp1[4] CCM1Q_DATA_AT(text_fp1) = "FP1";
static char text_fp2[4] CCM1Q_DATA_AT(text_fp2) = "FP2";
static char text_fp3[4] CCM1Q_DATA_AT(text_fp3) = "FP3";
static char text_fp4[4] CCM1Q_DATA_AT(text_fp4) = "FP4";
static char text_fp5[4] CCM1Q_DATA_AT(text_fp5) = "FP5";
static char text_fp6[4] CCM1Q_DATA_AT(text_fp6) = "FP6";
static char text_fp7[4] CCM1Q_DATA_AT(text_fp7) = "FP7";
static uint8_t empty_register_spelling[4] CCM1Q_DATA_AT(empty_register_spelling) = {0};
static char text_eq[4] CCM1Q_DATA_AT(text_eq) = "EQ";
static char text_ne[4] CCM1Q_DATA_AT(text_ne) = "NE";
static char text_lt[4] CCM1Q_DATA_AT(text_lt) = "LT";
static char text_ge[4] CCM1Q_DATA_AT(text_ge) = "GE";
static char text_gt[4] CCM1Q_DATA_AT(text_gt) = "GT";
static char text_le[4] CCM1Q_DATA_AT(text_le) = "LE";
static char text_lo[4] CCM1Q_DATA_AT(text_lo) = "LO";
static char text_hs[4] CCM1Q_DATA_AT(text_hs) = "HS";
static char text_hi[4] CCM1Q_DATA_AT(text_hi) = "HI";
static char text_ls[4] CCM1Q_DATA_AT(text_ls) = "LS";
static char text_t_0[4] CCM1Q_DATA_AT(text_t_0) = "T";
static char float_condition_false_suffix[4] CCM1Q_DATA_AT(float_condition_false_suffix) = "F";
static char text_eq_0[4] CCM1Q_DATA_AT(text_eq_0) = "EQ";
static char text_ne_0[4] CCM1Q_DATA_AT(text_ne_0) = "NE";
static char text_gt_0[4] CCM1Q_DATA_AT(text_gt_0) = "GT";
static char text_ngt[4] CCM1Q_DATA_AT(text_ngt) = "NGT";
static char text_ge_0[4] CCM1Q_DATA_AT(text_ge_0) = "GE";
static char text_nge[4] CCM1Q_DATA_AT(text_nge) = "NGE";
static char text_lt_0[4] CCM1Q_DATA_AT(text_lt_0) = "LT";
static char text_nlt[4] CCM1Q_DATA_AT(text_nlt) = "NLT";
static char text_le_0[4] CCM1Q_DATA_AT(text_le_0) = "LE";
static char text_nle[4] CCM1Q_DATA_AT(text_nle) = "NLE";
static char assembler_column_width_text[4] CCM1Q_DATA_AT(assembler_column_width_text) = "20";
static char text_trgt_init[12] CCM1Q_DATA_AT(text_trgt_init) = "trgt_init";
static char text_trgt_init_2[12] CCM1Q_DATA_AT(text_trgt_init_2) = "trgt_init";
static char text_align[12] CCM1Q_DATA_AT(text_align) = "\t.ALIGN\t";
static char text_ds_b[8] CCM1Q_DATA_AT(text_ds_b) = "\tDS.B\t";
static char text_dc_b[8] CCM1Q_DATA_AT(text_dc_b) = "\tDC.B\t";
static char text_dc_w_2[8] CCM1Q_DATA_AT(text_dc_w_2) = "\tDC.W\t";
static char text_dc_l_2[8] CCM1Q_DATA_AT(text_dc_l_2) = "\tDC.L\t";
static char text_xdef[8] CCM1Q_DATA_AT(text_xdef) = "\tXDEF\t";
static char text_option[12] CCM1Q_DATA_AT(text_option) = "\t.OPTION\t";
static char text_section[12] CCM1Q_DATA_AT(text_section) = "\tSECTION\t";
static char text_noaligndc[16] CCM1Q_DATA_AT(text_noaligndc) = "\t.NOALIGNDC\n";
static char text_small[12] CCM1Q_DATA_AT(text_small) = "\t.SMALL\n";
static char text_optbrl[12] CCM1Q_DATA_AT(text_optbrl) = "\t.OPTBRL\n";
static char text_s_code_for_a_function_must_fit_i[48] CCM1Q_DATA_AT(text_s_code_for_a_function_must_fit_i) = "%s code for a function must fit in 32K bytes";
static char a6_local_equate_prefix_text[4] CCM1Q_DATA_AT(a6_local_equate_prefix_text) = "";
static char a6_local_equate_suffix_text[8] CCM1Q_DATA_AT(a6_local_equate_suffix_text) = "(A6)";
static char a6_negative_operand_prefix_text[4] CCM1Q_DATA_AT(a6_negative_operand_prefix_text) = "";
static char a6_negative_operand_suffix_text[8] CCM1Q_DATA_AT(a6_negative_operand_suffix_text) = "(A6)";
static char a6_argument_equate_prefix_text[4] CCM1Q_DATA_AT(a6_argument_equate_prefix_text) = " ";
static char a6_argument_equate_suffix_text[8] CCM1Q_DATA_AT(a6_argument_equate_suffix_text) = "(A6)";
static char a6_nonnegative_operand_prefix_text[4] CCM1Q_DATA_AT(a6_nonnegative_operand_prefix_text) = "";
static char a6_nonnegative_operand_suffix_text[8] CCM1Q_DATA_AT(a6_nonnegative_operand_suffix_text) = "(A6)";
static char a7_dynamic_frame_local_equate_prefix_text_data[8] CCM1Q_DATA_AT(a7_dynamic_frame_local_equate_prefix_text_data) = "%-_998";
static char a7_local_equate_prefix_text[4] CCM1Q_DATA_AT(a7_local_equate_prefix_text) = "%";
static char a7_local_equate_suffix_text[8] CCM1Q_DATA_AT(a7_local_equate_suffix_text) = "(A7)";
static char a7_dynamic_frame_negative_operand_prefix_text_data[8] CCM1Q_DATA_AT(a7_dynamic_frame_negative_operand_prefix_text_data) = "%-_998";
static char a7_negative_operand_prefix_text[4] CCM1Q_DATA_AT(a7_negative_operand_prefix_text) = "%";
static char a7_negative_operand_suffix_text[8] CCM1Q_DATA_AT(a7_negative_operand_suffix_text) = "(A7)";
static char a7_argument_equate_prefix_text[4] CCM1Q_DATA_AT(a7_argument_equate_prefix_text) = "%+";
static char a7_argument_equate_suffix_text[8] CCM1Q_DATA_AT(a7_argument_equate_suffix_text) = "(A7)";
static char a7_nonnegative_operand_prefix_text[4] CCM1Q_DATA_AT(a7_nonnegative_operand_prefix_text) = "%+";
static char a7_nonnegative_operand_suffix_text[8] CCM1Q_DATA_AT(a7_nonnegative_operand_suffix_text) = "(A7)";
static char call_fragment_x_text[8] CCM1Q_DATA_AT(call_fragment_x_text) = "BSR\t";
static uint8_t call_fragment_y_text[4] CCM1Q_DATA_AT(call_fragment_y_text) = {0};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(target_table, target_names, 0)
CCM1Q_DATA_ALIAS(target_entry_magic_words, target_names, 4)
CCM1Q_DATA_ALIAS(target_entry_option_bytes, target_names, 8)
CCM1Q_DATA_ALIAS(target_entry_family_bytes, target_names, 9)
CCM1Q_DATA_ALIAS(target_family_masks, target_family_masks, 0)
CCM1Q_DATA_ALIAS(register_part_layout, register_part_layout, 0)
CCM1Q_DATA_ALIAS(byte_order_word, byte_order_word, 0)
CCM1Q_DATA_ALIAS(ref_m68000_profile_selectors, m68000_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_scc68070_profile_selectors, scc68070_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68010_profile_selectors, m68010_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68020_profile_selectors, m68020_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68030_profile_selectors, m68030_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68040_profile_selectors, m68040_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68060_profile_selectors, m68060_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_cpu32_profile_selectors, cpu32_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68330_profile_selectors, m68330_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_cpu32p_profile_selectors, cpu32p_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68349_profile_selectors, m68349_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68360_profile_selectors, m68360_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68ec030_profile_selectors, m68ec030_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68ec040_profile_selectors, m68ec040_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68lc040_profile_selectors, m68lc040_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68ec060_profile_selectors, m68ec060_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_m68lc060_profile_selectors, m68lc060_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_coldfire_base_profile_selectors, coldfire_base_profile_selectors, 0)
CCM1Q_DATA_ALIAS(ref_coldfire_profile_02_selectors, coldfire_profile_02_selectors, 0)
CCM1Q_DATA_ALIAS(ref_coldfire_profile_11_selectors, coldfire_profile_11_selectors, 0)
CCM1Q_DATA_ALIAS(ref_coldfire_profile_12_selectors, coldfire_profile_12_selectors, 0)
CCM1Q_DATA_ALIAS(ref_coldfire_profile_20_selectors, coldfire_profile_20_selectors, 0)
CCM1Q_DATA_ALIAS(ref_mmu_option_selectors, mmu_option_selectors, 0)
CCM1Q_DATA_ALIAS(ref_fpu_option_selectors, fpu_option_selectors, 0)
CCM1Q_DATA_ALIAS(target_processor_table, target_processor_profiles, 0)
CCM1Q_DATA_ALIAS(target_option_table, target_option_profiles, 0)
CCM1Q_DATA_ALIAS(default_program_name, text_cc68000, 0)
CCM1Q_DATA_ALIAS(register_names, register_names, 0)
CCM1Q_DATA_ALIAS(branch_condition_names, branch_condition_names, 0)
CCM1Q_DATA_ALIAS(float_rules_flag, float_rules_flag, 0)
CCM1Q_DATA_ALIAS(register_placeholder_text_text, register_placeholder_text, 0)
CCM1Q_DATA_ALIAS(register_placeholder_1_text, register_placeholder_text, 4)
CCM1Q_DATA_ALIAS(register_placeholder_2_text, register_placeholder_text, 8)
CCM1Q_DATA_ALIAS(register_placeholder_3_text, register_placeholder_text, 12)
CCM1Q_DATA_ALIAS(register_placeholder_4_text, register_placeholder_text, 16)
CCM1Q_DATA_ALIAS(register_placeholder_5_text, register_placeholder_text, 20)
CCM1Q_DATA_ALIAS(register_placeholder_6_text, register_placeholder_text, 24)
CCM1Q_DATA_ALIAS(register_placeholder_7_text, register_placeholder_text, 28)
CCM1Q_DATA_ALIAS(register_placeholder_8_text, register_placeholder_text, 32)
CCM1Q_DATA_ALIAS(register_placeholder_9_text, register_placeholder_text, 36)
CCM1Q_DATA_ALIAS(register_placeholder_10_text, register_placeholder_text, 40)
CCM1Q_DATA_ALIAS(register_placeholder_11_text, register_placeholder_text, 44)
CCM1Q_DATA_ALIAS(register_placeholder_12_text, register_placeholder_text, 48)
CCM1Q_DATA_ALIAS(register_placeholder_13_text, register_placeholder_text, 52)
CCM1Q_DATA_ALIAS(register_placeholder_14_text, register_placeholder_text, 56)
CCM1Q_DATA_ALIAS(register_placeholder_15_text, register_placeholder_text, 60)
CCM1Q_DATA_ALIAS(register_placeholder_16_text, register_placeholder_text, 64)
CCM1Q_DATA_ALIAS(register_placeholder_17_text, register_placeholder_text, 68)
CCM1Q_DATA_ALIAS(register_placeholder_18_text, register_placeholder_text, 72)
CCM1Q_DATA_ALIAS(register_placeholder_19_text, register_placeholder_text, 76)
CCM1Q_DATA_ALIAS(register_placeholder_20_text, register_placeholder_text, 80)
CCM1Q_DATA_ALIAS(register_placeholder_21_text, register_placeholder_text, 84)
CCM1Q_DATA_ALIAS(register_placeholder_22_text, register_placeholder_text, 88)
CCM1Q_DATA_ALIAS(register_placeholder_23_text, register_placeholder_text, 92)
CCM1Q_DATA_ALIAS(register_placeholders, register_placeholders, 0)
CCM1Q_DATA_ALIAS(shift_registers_allowed, shift_registers_allowed, 0)
CCM1Q_DATA_ALIAS(register_count, register_count, 0)
CCM1Q_DATA_ALIAS(reuse_address_nodes, reuse_address_nodes, 0)
CCM1Q_DATA_ALIAS(shift_assignments_normalized, shift_assignments_normalized, 0)
CCM1Q_DATA_ALIAS(split_constant_compound_assignments, split_constant_compound_assignments, 0)
CCM1Q_DATA_ALIAS(type_alignment_by_size, type_alignment_by_size, 0)
CCM1Q_DATA_ALIAS(size_type_signed, size_type_signed, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68000, target_name_68000, 0)
CCM1Q_DATA_ALIAS(ref_target_name_cpu00, target_name_cpu00, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68010, target_name_68010, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68020, target_name_68020, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68030, target_name_68030, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68040, target_name_68040, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68060, target_name_68060, 0)
CCM1Q_DATA_ALIAS(ref_target_name_mcf5102, target_name_mcf5102, 0)
CCM1Q_DATA_ALIAS(ref_target_name_cpu32, target_name_cpu32, 0)
CCM1Q_DATA_ALIAS(ref_target_name_cpu32p, target_name_cpu32p, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68ec030, target_name_68ec030, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68ec040, target_name_68ec040, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68lc040, target_name_68lc040, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68ec060, target_name_68ec060, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68lc060, target_name_68lc060, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68hc000, target_name_68hc000, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68ec000, target_name_68ec000, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68008, target_name_68008, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68302, target_name_68302, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68306, target_name_68306, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68307, target_name_68307, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68322, target_name_68322, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68328, target_name_68328, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68356, target_name_68356, 0)
CCM1Q_DATA_ALIAS(ref_target_name_scc68070, target_name_scc68070, 0)
CCM1Q_DATA_ALIAS(ref_target_name_tmp68301, target_name_tmp68301, 0)
CCM1Q_DATA_ALIAS(ref_target_name_tmp68303, target_name_tmp68303, 0)
CCM1Q_DATA_ALIAS(ref_target_name_tmp68305, target_name_tmp68305, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68012, target_name_68012, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68330, target_name_68330, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68331, target_name_68331, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68332, target_name_68332, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68333, target_name_68333, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68f333, target_name_68f333, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68334, target_name_68334, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68340, target_name_68340, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68341, target_name_68341, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68349, target_name_68349, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68360, target_name_68360, 0)
CCM1Q_DATA_ALIAS(ref_target_name_quicc, target_name_quicc, 0)
CCM1Q_DATA_ALIAS(ref_target_name_cpu32x, target_name_cpu32x, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68ec020, target_name_68ec020, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68851, target_name_68851, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68881, target_name_68881, 0)
CCM1Q_DATA_ALIAS(ref_target_name_68882, target_name_68882, 0)
CCM1Q_DATA_ALIAS(ref_a68000_0, text_data_68000, 0)
CCM1Q_DATA_ALIAS(ref_a68008_0, text_data_68008, 0)
CCM1Q_DATA_ALIAS(ref_a68010_0, text_data_68010, 0)
CCM1Q_DATA_ALIAS(ref_a68012_0, text_data_68012, 0)
CCM1Q_DATA_ALIAS(ref_a68020_0, text_data_68020, 0)
CCM1Q_DATA_ALIAS(ref_a68030_0, text_data_68030, 0)
CCM1Q_DATA_ALIAS(ref_a68040_0, text_data_68040, 0)
CCM1Q_DATA_ALIAS(ref_a68060_0, text_data_68060, 0)
CCM1Q_DATA_ALIAS(mcf5102_text, text_mcf5102, 0)
CCM1Q_DATA_ALIAS(ref_a68302_0, text_data_68302, 0)
CCM1Q_DATA_ALIAS(ref_a68306_0, text_data_68306, 0)
CCM1Q_DATA_ALIAS(ref_a68307_0, text_data_68307, 0)
CCM1Q_DATA_ALIAS(ref_a68322_0, text_data_68322, 0)
CCM1Q_DATA_ALIAS(ref_a68328_0, text_data_68328, 0)
CCM1Q_DATA_ALIAS(ref_a68356_0, text_data_68356, 0)
CCM1Q_DATA_ALIAS(cpu32_text, text_cpu32, 0)
CCM1Q_DATA_ALIAS(ref_a68330_0, text_data_68330, 0)
CCM1Q_DATA_ALIAS(ref_a68331_0, text_data_68331, 0)
CCM1Q_DATA_ALIAS(ref_a68332_0, text_data_68332, 0)
CCM1Q_DATA_ALIAS(ref_a68f333_0, text_data_68_f333, 0)
CCM1Q_DATA_ALIAS(ref_a68334_0, text_data_68334, 0)
CCM1Q_DATA_ALIAS(ref_a68340_0, text_data_68340, 0)
CCM1Q_DATA_ALIAS(ref_a68341_0, text_data_68341, 0)
CCM1Q_DATA_ALIAS(cpu32_p_text, text_cpu32_p, 0)
CCM1Q_DATA_ALIAS(ref_a68349_0, text_data_68349, 0)
CCM1Q_DATA_ALIAS(ref_a68360_0, text_data_68360, 0)
CCM1Q_DATA_ALIAS(ref_a68hc000_0, text_data_68_hc000, 0)
CCM1Q_DATA_ALIAS(ref_a68ec000_0, text_data_68_ec000, 0)
CCM1Q_DATA_ALIAS(ref_a68ec020_0, text_data_68_ec020, 0)
CCM1Q_DATA_ALIAS(ref_a68ec030_0, text_data_68_ec030, 0)
CCM1Q_DATA_ALIAS(ref_a68ec040_0, text_data_68_ec040, 0)
CCM1Q_DATA_ALIAS(ref_a68lc040_0, text_data_68_lc040, 0)
CCM1Q_DATA_ALIAS(ref_a68ec060_0, text_data_68_ec060, 0)
CCM1Q_DATA_ALIAS(ref_a68lc060_0, text_data_68_lc060, 0)
CCM1Q_DATA_ALIAS(scc68070_text, text_scc68070, 0)
CCM1Q_DATA_ALIAS(tmp68301_text, text_tmp68301, 0)
CCM1Q_DATA_ALIAS(tmp68303_text, text_tmp68303, 0)
CCM1Q_DATA_ALIAS(tmp68305_text, text_tmp68305, 0)
CCM1Q_DATA_ALIAS(ref_a68851_0, text_data_68851, 0)
CCM1Q_DATA_ALIAS(ref_a68881_0, text_data_68881, 0)
CCM1Q_DATA_ALIAS(ref_a68882_0, text_data_68882, 0)
CCM1Q_DATA_ALIAS(ref_a6885168881, text_data_68851_68881, 0)
CCM1Q_DATA_ALIAS(ref_a6885168882, text_data_68851_68882, 0)
CCM1Q_DATA_ALIAS(cpu32_3_text, text_cpu32_3, 0)
CCM1Q_DATA_ALIAS(ref_a68330_1, text_data_68330_2, 0)
CCM1Q_DATA_ALIAS(ref_a68331_1, text_data_68331_2, 0)
CCM1Q_DATA_ALIAS(ref_a68332_1, text_data_68332_2, 0)
CCM1Q_DATA_ALIAS(ref_a68f333_1, text_data_68_f333_2, 0)
CCM1Q_DATA_ALIAS(ref_a68334_1, text_data_68334_2, 0)
CCM1Q_DATA_ALIAS(ref_a68340_1, text_data_68340_2, 0)
CCM1Q_DATA_ALIAS(ref_a68341_1, text_data_68341_2, 0)
CCM1Q_DATA_ALIAS(cpu32_p_2_text, text_cpu32_p_2, 0)
CCM1Q_DATA_ALIAS(ref_a68349_1, text_data_68349_2, 0)
CCM1Q_DATA_ALIAS(ref_a68360_1, text_data_68360_2, 0)
CCM1Q_DATA_ALIAS(cpu32_x_text, text_cpu32_x, 0)
CCM1Q_DATA_ALIAS(mcf5200_text, text_mcf5200, 0)
CCM1Q_DATA_ALIAS(mcf5202_text, text_mcf5202, 0)
CCM1Q_DATA_ALIAS(mcf5203_text, text_mcf5203, 0)
CCM1Q_DATA_ALIAS(mcf5204_text, text_mcf5204, 0)
CCM1Q_DATA_ALIAS(mcf5206_text, text_mcf5206, 0)
CCM1Q_DATA_ALIAS(mcf5206_e_text, text_mcf5206_e, 0)
CCM1Q_DATA_ALIAS(mcf5307_text, text_mcf5307, 0)
CCM1Q_DATA_ALIAS(ref_text_d0, text_d0, 0)
CCM1Q_DATA_ALIAS(ref_text_d1, text_d1, 0)
CCM1Q_DATA_ALIAS(ref_text_d2, text_d2, 0)
CCM1Q_DATA_ALIAS(ref_text_d3, text_d3, 0)
CCM1Q_DATA_ALIAS(ref_text_d4, text_d4, 0)
CCM1Q_DATA_ALIAS(ref_text_d5, text_d5, 0)
CCM1Q_DATA_ALIAS(ref_text_d6, text_d6, 0)
CCM1Q_DATA_ALIAS(ref_text_d7, text_d7, 0)
CCM1Q_DATA_ALIAS(ref_text_a0, text_a0, 0)
CCM1Q_DATA_ALIAS(ref_text_a1, text_a1, 0)
CCM1Q_DATA_ALIAS(ref_text_a2, text_a2, 0)
CCM1Q_DATA_ALIAS(ref_text_a3, text_a3, 0)
CCM1Q_DATA_ALIAS(ref_text_a4, text_a4, 0)
CCM1Q_DATA_ALIAS(ref_text_a5, text_a5, 0)
CCM1Q_DATA_ALIAS(ref_text_a6_4, text_a6_4, 0)
CCM1Q_DATA_ALIAS(ref_text_a7_6, text_a7_6, 0)
CCM1Q_DATA_ALIAS(ref_text_fp0, text_fp0, 0)
CCM1Q_DATA_ALIAS(ref_text_fp1, text_fp1, 0)
CCM1Q_DATA_ALIAS(ref_text_fp2, text_fp2, 0)
CCM1Q_DATA_ALIAS(ref_text_fp3, text_fp3, 0)
CCM1Q_DATA_ALIAS(ref_text_fp4, text_fp4, 0)
CCM1Q_DATA_ALIAS(ref_text_fp5, text_fp5, 0)
CCM1Q_DATA_ALIAS(ref_text_fp6, text_fp6, 0)
CCM1Q_DATA_ALIAS(ref_text_fp7, text_fp7, 0)
CCM1Q_DATA_ALIAS(empty_register_spelling_text, empty_register_spelling, 0)
CCM1Q_DATA_ALIAS(ref_text_eq, text_eq, 0)
CCM1Q_DATA_ALIAS(ref_text_ne, text_ne, 0)
CCM1Q_DATA_ALIAS(ref_text_lt, text_lt, 0)
CCM1Q_DATA_ALIAS(ref_text_ge, text_ge, 0)
CCM1Q_DATA_ALIAS(ref_text_gt, text_gt, 0)
CCM1Q_DATA_ALIAS(ref_text_le, text_le, 0)
CCM1Q_DATA_ALIAS(ref_text_lo, text_lo, 0)
CCM1Q_DATA_ALIAS(ref_text_hs, text_hs, 0)
CCM1Q_DATA_ALIAS(ref_text_hi, text_hi, 0)
CCM1Q_DATA_ALIAS(ref_text_ls, text_ls, 0)
CCM1Q_DATA_ALIAS(ref_text_t_0, text_t_0, 0)
CCM1Q_DATA_ALIAS(ref_float_condition_false_suffix, float_condition_false_suffix, 0)
CCM1Q_DATA_ALIAS(ref_text_eq_0, text_eq_0, 0)
CCM1Q_DATA_ALIAS(ref_text_ne_0, text_ne_0, 0)
CCM1Q_DATA_ALIAS(ref_text_gt_0, text_gt_0, 0)
CCM1Q_DATA_ALIAS(ref_text_ngt, text_ngt, 0)
CCM1Q_DATA_ALIAS(ref_text_ge_0, text_ge_0, 0)
CCM1Q_DATA_ALIAS(ref_text_nge, text_nge, 0)
CCM1Q_DATA_ALIAS(ref_text_lt_0, text_lt_0, 0)
CCM1Q_DATA_ALIAS(ref_text_nlt, text_nlt, 0)
CCM1Q_DATA_ALIAS(ref_text_le_0, text_le_0, 0)
CCM1Q_DATA_ALIAS(ref_text_nle, text_nle, 0)
CCM1Q_DATA_ALIAS(ref_assembler_column_width_text, assembler_column_width_text, 0)
CCM1Q_DATA_ALIAS(str_missing_default_profile, text_trgt_init, 0)
CCM1Q_DATA_ALIAS(str_missing_target_index, text_trgt_init_2, 0)
CCM1Q_DATA_ALIAS(str_align, text_align, 0)
CCM1Q_DATA_ALIAS(str_ds_b, text_ds_b, 0)
CCM1Q_DATA_ALIAS(str_dc_b, text_dc_b, 0)
CCM1Q_DATA_ALIAS(str_dc_w, text_dc_w_2, 0)
CCM1Q_DATA_ALIAS(str_dc_l, text_dc_l_2, 0)
CCM1Q_DATA_ALIAS(str_xdef, text_xdef, 0)
CCM1Q_DATA_ALIAS(str_option, text_option, 0)
CCM1Q_DATA_ALIAS(str_section, text_section, 0)
CCM1Q_DATA_ALIAS(str_noaligndc, text_noaligndc, 0)
CCM1Q_DATA_ALIAS(str_small, text_small, 0)
CCM1Q_DATA_ALIAS(str_optbrl, text_optbrl, 0)
CCM1Q_DATA_ALIAS(str_code_for_a_function_must_fit_i, text_s_code_for_a_function_must_fit_i, 0)
CCM1Q_DATA_ALIAS(a6_local_equate_prefix_text, a6_local_equate_prefix_text, 0)
CCM1Q_DATA_ALIAS(a6_local_equate_suffix_text, a6_local_equate_suffix_text, 0)
CCM1Q_DATA_ALIAS(a6_negative_operand_prefix_text, a6_negative_operand_prefix_text, 0)
CCM1Q_DATA_ALIAS(a6_negative_operand_suffix_text, a6_negative_operand_suffix_text, 0)
CCM1Q_DATA_ALIAS(a6_argument_equate_prefix_text, a6_argument_equate_prefix_text, 0)
CCM1Q_DATA_ALIAS(a6_argument_equate_suffix_text, a6_argument_equate_suffix_text, 0)
CCM1Q_DATA_ALIAS(a6_nonnegative_operand_prefix_text, a6_nonnegative_operand_prefix_text, 0)
CCM1Q_DATA_ALIAS(a6_nonnegative_operand_suffix_text, a6_nonnegative_operand_suffix_text, 0)
CCM1Q_DATA_ALIAS(a7_dynamic_frame_local_equate_prefix_text, a7_dynamic_frame_local_equate_prefix_text_data, 0)
CCM1Q_DATA_ALIAS(a7_local_equate_prefix_text, a7_local_equate_prefix_text, 0)
CCM1Q_DATA_ALIAS(a7_local_equate_suffix_text, a7_local_equate_suffix_text, 0)
CCM1Q_DATA_ALIAS(a7_dynamic_frame_negative_operand_prefix_text, a7_dynamic_frame_negative_operand_prefix_text_data, 0)
CCM1Q_DATA_ALIAS(a7_negative_operand_prefix_text, a7_negative_operand_prefix_text, 0)
CCM1Q_DATA_ALIAS(a7_negative_operand_suffix_text, a7_negative_operand_suffix_text, 0)
CCM1Q_DATA_ALIAS(a7_argument_equate_prefix_text, a7_argument_equate_prefix_text, 0)
CCM1Q_DATA_ALIAS(a7_argument_equate_suffix_text, a7_argument_equate_suffix_text, 0)
CCM1Q_DATA_ALIAS(a7_nonnegative_operand_prefix_text, a7_nonnegative_operand_prefix_text, 0)
CCM1Q_DATA_ALIAS(a7_nonnegative_operand_suffix_text, a7_nonnegative_operand_suffix_text, 0)
CCM1Q_DATA_ALIAS(call_fragment_x_text, call_fragment_x_text, 0)
CCM1Q_DATA_ALIAS(call_fragment_y_text, call_fragment_y_text, 0)
