/* 00494eb3. Encode the unpacked record as a high and low target word. */
#include "ccm1q_raw.h"
#include "float_record.h"

unsigned int __cdecl ccm1q_encode_pair(unsigned int *destination, const SdsFloatRecord *record) __asm__("FUN_00494eb3");

unsigned int __cdecl ccm1q_encode_pair(unsigned int *destination, const SdsFloatRecord *record)
{
    unsigned int sign_word = record->flags & SDS_FLOAT_SIGN ? 0x80000000u : 0u;
    unsigned int nan_flags = record->flags & SDS_FLOAT_NAN_MASK;
    unsigned int low_word = 0;
    unsigned int high_word;
    if (nan_flags)
    {
        high_word = ((record->mantissa_high & 0x7ffff800u) >> 11) | sign_word | 0x7ff00000u;
        low_word = (record->mantissa_high << 21) | (record->mantissa_low >> 11);
        if (!low_word && !(high_word & 0x7ffffu))
        {
            high_word |= 0xfffffu;
            low_word = 0xffffffffu;
        }
        if (nan_flags == SDS_FLOAT_QUIET_NAN)
            high_word |= 0x80000u;
        else
            high_word &= ~0x80000u;
    }
    else if (record->flags & SDS_FLOAT_INFINITY)
    {
        high_word = sign_word | 0x7ff00000u;
    }
    else if (record->mantissa_high || record->mantissa_low)
    {
        unsigned int fraction_high = record->mantissa_high >> 11;
        if (record->exponent == -1022)
        {
            high_word = fraction_high | sign_word;
        }
        else
        {
            unsigned int biased_exponent = (unsigned int)(record->exponent + 1023);
            high_word = (fraction_high & 0xfffffu) | (biased_exponent << 20) | sign_word;
        }
        low_word = (record->mantissa_high << 21) | (record->mantissa_low >> 11);
    }
    else
    {
        high_word = 0;
    }
    destination[0] = high_word;
    destination[1] = low_word;
    return low_word;
}
