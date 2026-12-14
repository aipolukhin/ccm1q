#ifndef CCM1Q_TYPES_H
#define CCM1Q_TYPES_H
/* i386 host ABI. Emitted target code is MC68332/CPU32. */
typedef unsigned char ccm1q_u8;
typedef unsigned short ccm1q_u16;
typedef unsigned int ccm1q_u32;
typedef short ccm1q_i16;
typedef int ccm1q_i32;
typedef signed char ccm1q_i8;
typedef char ccm1q_u16_width_check[(sizeof(ccm1q_u16) == 2) ? 1 : -1];
typedef char ccm1q_u32_width_check[(sizeof(ccm1q_u32) == 4) ? 1 : -1];
typedef char ccm1q_pointer_width_check[(sizeof(void *) == 4) ? 1 : -1];

enum CcmTypeKind {
    CCM1Q_TYPE_KIND_UNSPECIFIED = 0,
    CCM1Q_TYPE_KIND_VOID = 1,
    CCM1Q_TYPE_KIND_CHAR = 2,
    CCM1Q_TYPE_KIND_SHORT = 3,
    CCM1Q_TYPE_KIND_INT = 4,
    CCM1Q_TYPE_KIND_LONG = 5,
    CCM1Q_TYPE_KIND_FLOAT = 6,
    CCM1Q_TYPE_KIND_DOUBLE = 7,
    CCM1Q_TYPE_KIND_LONG_DOUBLE = 8,
    CCM1Q_TYPE_KIND_ENUM = 9,
    CCM1Q_TYPE_KIND_STRUCT = 10,
    CCM1Q_TYPE_KIND_BIT_FIELD = 11,
    CCM1Q_TYPE_KIND_UNION = 12,
    CCM1Q_TYPE_KIND_ALTERNATE_CHAR = 13,
    CCM1Q_TYPE_KIND_LONG_LONG = 14,
    CCM1Q_TYPE_KIND_WIDE_CHAR = 15,
    CCM1Q_TYPE_KIND_COUNT
};

enum {
    CCM1Q_TYPE_BASE_MASK = 0x0f,
    CCM1Q_TYPE_IMPLICIT_SIGNEDNESS = 0x10,
    CCM1Q_TYPE_UNSIGNED = 0x20,
    CCM1Q_TYPE_CONST = 0x40,
    CCM1Q_TYPE_VOLATILE = 0x80
};

/* The scanner stores token metadata and its spelling together. */
#endif
