/* 004945a0. Round the two-word mantissa to double precision, then encode it. */
#include "ccm1q_raw.h"
#include "float_record.h"

extern const int fp_rounding_direction __asm__("DAT_004a02a8");
extern const int fp_rounding_precision __asm__("DAT_004a02ac");
extern int __cdecl normalize64(int high_part, int *low_part) __asm__("FUN_00494b35");
extern unsigned int __cdecl ccm1q_encode_pair(unsigned int *destination, const SdsFloatRecord *record) __asm__("FUN_00494eb3");
extern int __cdecl sds_shift(unsigned int *high_part, int *low_part, int shift_count, int fill) __asm__("FUN_00494950");
extern BOOL __cdecl add64(unsigned int *high_part, unsigned int *low_part,
                          unsigned int *addend_high, unsigned int *addend_low) __asm__("FUN_00494aa1");
int __cdecl ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record) __asm__("FUN_004945a0");

int __cdecl ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record)
{
    enum { MIN_EXPONENT = -1022, MAX_EXPONENT = 1023 };
    int single_mantissa = fp_rounding_precision == SDS_ROUND_SINGLE_MANTISSA;
    unsigned int discard_high_mask = single_mantissa ? 0xffu : 0u;
    unsigned int discard_low_mask = single_mantissa ? 0xffffffffu : 0x7ffu;
    unsigned int kept_high_bit = single_mantissa ? 0x100u : 0u;
    unsigned int kept_low_bit = single_mantissa ? 0u : 0x800u;
    unsigned int half_high = single_mantissa ? 0x80u : 0u;
    unsigned int half_low = single_mantissa ? 0u : 0x400u;

    if (!record->mantissa_high && !record->mantissa_low)
    {
        record->exponent = 0;
        return (int)ccm1q_encode_pair(destination, record);
    }

    short exponent_before = record->exponent;
    record->exponent = (short)(exponent_before - normalize64((int)&record->mantissa_high, (int *)&record->mantissa_low));
    if (record->exponent < MIN_EXPONENT)
    {
        int subnormal_shift = MIN_EXPONENT - record->exponent;
        if (subnormal_shift > 63)
        {
            record->mantissa_high = 0;
            record->mantissa_low = 0;
            record->exponent = 0;
            return (int)ccm1q_encode_pair(destination, record);
        }
        sds_shift(&record->mantissa_high, (int *)&record->mantissa_low, subnormal_shift, 0);
        record->exponent = MIN_EXPONENT;
    }

    if (record->exponent > MAX_EXPONENT)
    {
        record->flags |= SDS_FLOAT_INFINITY;
        return (int)ccm1q_encode_pair(destination, record);
    }

    unsigned int discarded_high = record->mantissa_high & discard_high_mask;
    unsigned int discarded_low = record->mantissa_low & discard_low_mask;
    unsigned int increment_high = 0;
    unsigned int increment_low = 0;
    int direction = fp_rounding_direction;
    if (direction == SDS_ROUND_TOWARD_POSITIVE || direction == SDS_ROUND_TOWARD_NEGATIVE)
    {
        int negative = (record->flags & SDS_FLOAT_SIGN) != 0;
        if ((discarded_high || discarded_low) && negative != (direction == SDS_ROUND_TOWARD_POSITIVE))
        {
            increment_high = kept_high_bit;
            increment_low = kept_low_bit;
        }
    }
    else if (direction != SDS_ROUND_TOWARD_ZERO)
    {
        int halfway = discarded_high == half_high && discarded_low == half_low;
        /* The native upper-bound comparison subtracts half from each complemented mask. */
        if (halfway && record->exponent == MAX_EXPONENT
            && record->mantissa_high == ~discard_high_mask - half_high
            && record->mantissa_low == ~discard_low_mask - half_low)
        {
            record->flags |= SDS_FLOAT_INFINITY;
        }
        else if (!halfway || (record->mantissa_high & kept_high_bit) || (record->mantissa_low & kept_low_bit))
        {
            increment_high = half_high;
            increment_low = half_low;
        }
    }
    if ((increment_high || increment_low)
        && add64(&record->mantissa_high, &record->mantissa_low, &increment_high, &increment_low))
    {
        sds_shift(&record->mantissa_high, (int *)&record->mantissa_low, 1, 1);
        ++record->exponent;
    }

    record->mantissa_high &= ~discard_high_mask;
    record->mantissa_low &= ~discard_low_mask;
    if (!record->mantissa_high && !record->mantissa_low)
        record->exponent = 0;
    else if (record->exponent > MAX_EXPONENT)
        record->flags |= SDS_FLOAT_INFINITY;
    return (int)ccm1q_encode_pair(destination, record);
}
