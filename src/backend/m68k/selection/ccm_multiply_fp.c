/* Multiply unpacked mantissas and round the encoded product. */
#include "float_record.h"

extern int __cdecl ccm_decode_fp(int record, int words);
extern int __cdecl ccm_multiply_mantissas(unsigned int *product_high, unsigned int *product_low,
    const unsigned int *left_high, const unsigned int *left_low,
    const unsigned int *right_high, const unsigned int *right_low);
extern int __cdecl ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record);
int __cdecl ccm_multiply_fp(unsigned int *destination, const unsigned int *first,
                           const unsigned int *second);

int __cdecl ccm_multiply_fp(unsigned int *destination, const unsigned int *first, const unsigned int *second)
{
    SdsFloatRecord left = {0};
    SdsFloatRecord right = {0};
    ccm_decode_fp((int)&left, (int)first);
    ccm_decode_fp((int)&right, (int)second);

    SdsFloatRecord product = {
        .exponent = (short)(left.exponent + right.exponent),
        .flags = (left.flags ^ right.flags) & SDS_FLOAT_SIGN,
    };
    ccm_multiply_mantissas(&product.mantissa_high, &product.mantissa_low,
                          &left.mantissa_high, &left.mantissa_low,
                          &right.mantissa_high, &right.mantissa_low);
    ++product.exponent;
    return ccm_encode_fp(destination, &product);
}
