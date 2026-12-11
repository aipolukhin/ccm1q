/* 004936d0. Unpack a scalar word and encode a pair with a zero low mantissa. */
#include "ccm1q_types.h"
#include "float_record.h"

extern int __cdecl ccm1q_decode_scalar(int record, int words) __asm__("FUN_00495f50");
extern unsigned int __cdecl ccm1q_encode_pair(unsigned int *destination, const SdsFloatRecord *record) __asm__("FUN_00494eb3");
ccm1q_u32 __cdecl ccm1q_convert_scalar_to_pair(void *destination, const void *source) __asm__("FUN_004936d0");

ccm1q_u32 __cdecl ccm1q_convert_scalar_to_pair(void *destination, const void *source)
{
    SdsFloatRecord unpacked = {0};
    ccm1q_decode_scalar((int)&unpacked, (int)source);
    return ccm1q_encode_pair(destination, &unpacked);
}
