/* Unpack a scalar word and encode a pair with a zero low mantissa. */
#include "ccm1q_types.h"
#include "float_record.h"

int ccm1q_decode_scalar(int record, int words);
unsigned int ccm1q_encode_pair(unsigned int *destination, const SdsFloatRecord *record);
ccm1q_u32 ccm1q_convert_scalar_to_pair(void *destination, const void *source)
{
    SdsFloatRecord unpacked = {0};
    ccm1q_decode_scalar((int)&unpacked, (int)source);
    return ccm1q_encode_pair(destination, &unpacked);
}
