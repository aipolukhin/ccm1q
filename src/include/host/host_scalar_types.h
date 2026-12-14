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

typedef struct SdsPowerOfTwo {
    int out_of_range;
    int inexact;
    int value;
    int exponent;
} SdsPowerOfTwo;

/* The next call reuses this scratch record. */
const SdsPowerOfTwo *power_of_two(int number);
int leading_zero_count(unsigned int word);
int leading_zeros64(unsigned int high_word, unsigned int low_word);
int fits_signed(int number, int width);
int fits_unsigned(int number, int width);
int constant_fits_width(int number, int width);
int is_single_bit_in(int candidate, int low_width, int high_width);
int narrow_shifted_width(unsigned int number, int width, int shift_count);
_Static_assert(sizeof(SdsPowerOfTwo) == 16 &&
               __builtin_offsetof(SdsPowerOfTwo, exponent) == 12, "power of two scratch record");

#endif
