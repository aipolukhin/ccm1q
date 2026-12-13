#ifndef CCM1Q_HOST_FIELD_ACCESS_H
#define CCM1Q_HOST_FIELD_ACCESS_H

/* Scalar types and field access helpers. */
typedef unsigned char ccm_host_u8;
typedef unsigned short ccm_host_u16;
typedef unsigned int ccm_host_u32;
typedef unsigned long long ccm_host_u64;
typedef char ccm_opaque_byte;
typedef int bool;

#define __noreturn __attribute__((noreturn))
#ifndef NULL
#define NULL 0
#endif

/* Part accesses are assignable and follow the little-endian host layout.
 * The highest part's offset depends on the width of the whole object. */
#define CCM1Q_PART(type, object, index) (((type *)&(object))[index])
#define CCM1Q_LAST_PART(type, object) (sizeof(object) / sizeof(type) - 1)
#define CCM1Q_LOW_U8(object) CCM1Q_PART(unsigned char, object, 0)
#define CCM1Q_LOW_U16(object) CCM1Q_PART(unsigned short, object, 0)
#define CCM1Q_LOW_U32(object) CCM1Q_PART(unsigned int, object, 0)
#define CCM1Q_HIGH_U8(object) CCM1Q_PART(unsigned char, object, CCM1Q_LAST_PART(unsigned char, object))
#define CCM1Q_HIGH_U16(object) CCM1Q_PART(unsigned short, object, CCM1Q_LAST_PART(unsigned short, object))
#define CCM1Q_HIGH_U32(object) CCM1Q_PART(unsigned int, object, CCM1Q_LAST_PART(unsigned int, object))
#define CCM1Q_BYTE_1(object) CCM1Q_PART(unsigned char, object, 1)
#define CCM1Q_BYTE_2(object) CCM1Q_PART(unsigned char, object, 2)
#define CCM1Q_SIGNED_BYTE_2(object) CCM1Q_PART(char, object, 2)
#define CCM1Q_LOW_CHAR(object) CCM1Q_PART(char, object, 0)
#define CCM1Q_LOW_I16(object) CCM1Q_PART(short, object, 0)
#define CCM1Q_HIGH_CHAR(object) CCM1Q_PART(char, object, CCM1Q_LAST_PART(char, object))
#define CCM1Q_HIGH_I16(object) CCM1Q_PART(short, object, CCM1Q_LAST_PART(short, object))
#define CCM1Q_HIGH_I32(object) CCM1Q_PART(int, object, CCM1Q_LAST_PART(int, object))

/* Pair the two 32-bit halves, as in EDX:EAX on i386. */
#define CCM1Q_JOIN_U32(high, low) (((unsigned long long)(unsigned int)(high) << 32) | (unsigned int)(low))

/* Preserve the low 32 bits of the absolute value, including INT_MIN. */
static inline int abs32(int value)
{
    return value < 0 ? (int)(0U - (unsigned int)value) : value;
}

#endif
