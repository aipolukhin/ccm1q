#ifndef CCM1Q_FLOAT_ARITHMETIC_H
#define CCM1Q_FLOAT_ARITHMETIC_H

#include "float_record.h"

/* The arithmetic routines access the flags through a volatile lvalue. */
#define SDS_FLOAT_ARITHMETIC_FLAGS(record) (*(volatile unsigned int *)&(record).flags)

void ccm_decode_fp(SdsFloatRecord *record, const unsigned int words[2]);
/* A scalar updates the high word and leaves the caller's low word intact. */
void ccm1q_decode_scalar(SdsFloatRecord *record, const unsigned int *source);
int ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record);
int sds_shift(unsigned int *high, unsigned int *low, int distance, int fill);
int add64(unsigned int *high, unsigned int *low,
          unsigned int *addend_high, unsigned int *addend_low);
int float_words_nonzero(const unsigned int *words);
int ccm_add_fp(unsigned int *output, const unsigned int *first, const unsigned int *second);
int ccm_compare_fp(const unsigned int *left, const unsigned int *right);
int ccm_divide_fp(unsigned int *output, const unsigned int *first, const unsigned int *second);
int ccm_multiply_fp(unsigned int *output, const unsigned int *first, const unsigned int *second);
unsigned int ccm_narrow_float_encoding(unsigned int *output, const unsigned int *words);
int scale_by_power_of_ten(unsigned int *words, int decimal_exponent, int divide_by_power);
void divide64(unsigned int *remainder_high, unsigned int *remainder_low,
              unsigned int *quotient_high, unsigned int *quotient_low,
              const unsigned int *divisor_high, const unsigned int *divisor_low);

int normalize64(unsigned int *high, unsigned int *low);
int sds_shift_left(unsigned int *high, unsigned int *low, int distance, int fill);

#endif
