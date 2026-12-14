#ifndef CCM1Q_HOST_SCALAR_TYPES_H
#define CCM1Q_HOST_SCALAR_TYPES_H

typedef unsigned char ccm_host_u8;
typedef unsigned short ccm_host_u16;
typedef unsigned int ccm_host_u32;
typedef unsigned long long ccm_host_u64;
typedef char ccm_opaque_byte;
typedef int bool;

#ifndef NULL
#define NULL 0
#endif

/* Preserve the low 32 bits of the absolute value, including INT_MIN. */
static inline int abs32(int value)
{
    return value < 0 ? (int)(0U - (unsigned int)value) : value;
}

int fits_signed(int number, int width);
int fits_unsigned(int number, int width);
int constant_fits_width(int number, int width);

#endif
