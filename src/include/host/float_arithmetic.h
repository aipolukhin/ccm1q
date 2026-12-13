#ifndef CCM1Q_FLOAT_ARITHMETIC_H
#define CCM1Q_FLOAT_ARITHMETIC_H

#include "float_record.h"

/* The arithmetic routines access the flags through a volatile lvalue. */
#define SDS_FLOAT_ARITHMETIC_FLAGS(record) (*(volatile unsigned int *)&(record).flags)

int ccm_decode_fp(int record, int words);
int ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record);
int sds_shift(unsigned int *high, int *low, int distance, int fill);
int add64(unsigned int *high, unsigned int *low,
          unsigned int *addend_high, unsigned int *addend_low);
int nonzero(unsigned int *words);
void divide64(unsigned int *remainder_high, int *remainder_low,
              int quotient_high, int *quotient_low,
              unsigned int *divisor_high, unsigned int *divisor_low);

static inline void copy_float_record(SdsFloatRecord *destination, const SdsFloatRecord *source)
{
  unsigned char *output = (unsigned char *)destination;
  const unsigned char *input = (const unsigned char *)source;

  for (unsigned int index = 0; index < sizeof(*destination); ++index)
    output[index] = input[index];
}

#endif
