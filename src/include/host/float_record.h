#ifndef CCM1Q_FLOAT_RECORD_H
#define CCM1Q_FLOAT_RECORD_H

/* Unpacked host representation passed to the SDS numeric routines. */
typedef struct SdsFloatRecord {
  unsigned int mantissa_high;
  unsigned int mantissa_low;
  short exponent;
  unsigned short reserved;
  unsigned int flags;
} SdsFloatRecord;

enum {
  SDS_FLOAT_SIGN = 0x1,
  SDS_FLOAT_INFINITY = 0x2,
  SDS_FLOAT_QUIET_NAN = 0x4,
  SDS_FLOAT_SIGNALING_NAN = 0x8,
  SDS_FLOAT_NAN_MASK = SDS_FLOAT_QUIET_NAN | SDS_FLOAT_SIGNALING_NAN,
};

enum {
  SDS_ROUND_TOWARD_POSITIVE = 1,
  SDS_ROUND_TOWARD_NEGATIVE = 2,
  SDS_ROUND_TOWARD_ZERO = 3,
  SDS_ROUND_SINGLE_MANTISSA = 1,
};

_Static_assert(sizeof(SdsFloatRecord) == 16 &&
               __builtin_offsetof(SdsFloatRecord, exponent) == 8 &&
               __builtin_offsetof(SdsFloatRecord, flags) == 12,
               "SDS unpacked floating-point record layout");

#endif
