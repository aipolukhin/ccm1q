/* 00496067. Encode the unpacked record into one target floating-point word. */
#include "ccm1q_raw.h"
#include "float_record.h"

unsigned int __cdecl ccm1q_encode_scalar(unsigned int *destination, const SdsFloatRecord *record) __asm__("FUN_00496067");

unsigned int __cdecl ccm1q_encode_scalar(unsigned int *destination, const SdsFloatRecord *record)
{
    unsigned int sign_word = record->flags & SDS_FLOAT_SIGN ? 0x80000000u : 0u;
    unsigned int nan_flags = record->flags & SDS_FLOAT_NAN_MASK;
    unsigned int encoded_word;
    if (nan_flags)
    {
        encoded_word = ((record->mantissa_high & 0x7fffff00u) >> 8) | sign_word | 0x7f800000u;
        if (!(encoded_word & 0x3ffffu))
            encoded_word |= 0x7ffffu;
        if (nan_flags == SDS_FLOAT_QUIET_NAN)
            encoded_word |= 0x40000u;
        else
            encoded_word &= ~0x40000u;
    }
    else if (record->flags & SDS_FLOAT_INFINITY)
    {
        encoded_word = sign_word | 0x7f800000u;
    }
    else if (record->mantissa_high)
    {
        unsigned int fraction = record->mantissa_high >> 8;
        if (record->exponent == -126)
        {
            encoded_word = fraction | sign_word;
        }
        else
        {
            unsigned int biased_exponent = (unsigned int)(record->exponent + 127);
            encoded_word = (fraction & 0x7fffffu) | (biased_exponent << 23) | sign_word;
        }
    }
    else
    {
        encoded_word = 0;
    }
    *destination = encoded_word;
    return encoded_word;
}
