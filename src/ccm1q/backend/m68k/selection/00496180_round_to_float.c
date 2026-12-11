/* 00496180. Round the high mantissa word to single precision, then encode it. */
#include "ccm1q_raw.h"
#include "float_record.h"

extern const int fp_rounding_direction __asm__("DAT_004a02a8");
extern int __cdecl normalize32(unsigned int *mantissa) __asm__("FUN_00496501");
extern unsigned int __cdecl ccm1q_encode_scalar(unsigned int *destination, const SdsFloatRecord *record) __asm__("FUN_00496067");
extern int __cdecl shift_word_right(unsigned int *word, int shift_count, int fill_top) __asm__("FUN_00496410");
extern BOOL __cdecl add32_carry(unsigned int *sum, const unsigned int *addend) __asm__("FUN_004964cb");
unsigned int __cdecl round_to_float(unsigned int *destination, SdsFloatRecord *record) __asm__("FUN_00496180");

unsigned int __cdecl round_to_float(unsigned int *destination, SdsFloatRecord *record)
{
    enum { MIN_EXPONENT = -126, MAX_EXPONENT = 127, DISCARDED_BITS = 0xff, LOW_KEPT_BIT = 0x100 };
    const unsigned int half = 0x80;

    if (!record->mantissa_high)
    {
        record->exponent = 0;
        return ccm1q_encode_scalar(destination, record);
    }

    short exponent_before = record->exponent;
    record->exponent = (short)(exponent_before - normalize32(&record->mantissa_high));
    if (record->exponent < MIN_EXPONENT)
    {
        int subnormal_shift = MIN_EXPONENT - record->exponent;
        if (subnormal_shift > 31)
        {
            record->mantissa_high = 0;
            record->exponent = 0;
            return ccm1q_encode_scalar(destination, record);
        }
        shift_word_right(&record->mantissa_high, subnormal_shift, 0);
        record->exponent = MIN_EXPONENT;
    }

    if (record->exponent > MAX_EXPONENT)
    {
        record->flags |= SDS_FLOAT_INFINITY;
        return ccm1q_encode_scalar(destination, record);
    }

    unsigned int mantissa = record->mantissa_high;
    unsigned int discarded = mantissa & DISCARDED_BITS;
    unsigned int increment = 0;
    int direction = fp_rounding_direction;
    if (direction == SDS_ROUND_TOWARD_POSITIVE || direction == SDS_ROUND_TOWARD_NEGATIVE)
    {
        int negative = (record->flags & SDS_FLOAT_SIGN) != 0;
        if (discarded && negative != (direction == SDS_ROUND_TOWARD_POSITIVE))
            increment = LOW_KEPT_BIT;
    }
    else if (direction != SDS_ROUND_TOWARD_ZERO)
    {
        int halfway = discarded == half;
        if (halfway && record->exponent == MAX_EXPONENT && mantissa == 0xffffff80u)
            record->flags |= SDS_FLOAT_INFINITY;
        else if (!halfway || (mantissa & LOW_KEPT_BIT))
            increment = half;
    }
    if (increment && add32_carry(&record->mantissa_high, &increment))
    {
        shift_word_right(&record->mantissa_high, 1, 1);
        ++record->exponent;
    }

    record->mantissa_high &= ~(unsigned int)DISCARDED_BITS;
    if (!record->mantissa_high)
        record->exponent = 0;
    else if (record->exponent > MAX_EXPONENT)
        record->flags |= SDS_FLOAT_INFINITY;
    return ccm1q_encode_scalar(destination, record);
}
