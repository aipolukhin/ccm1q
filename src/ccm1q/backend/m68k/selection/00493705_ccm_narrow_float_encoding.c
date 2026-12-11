/* 00493705. Decode a two-word constant, then round it to a scalar float. */
#include "ccm1q_raw.h"
#include "float_record.h"

extern int __cdecl ccm_decode_fp(int record, int words) __asm__("FUN_00494d60");
extern unsigned int __cdecl round_to_float(unsigned int *destination, SdsFloatRecord *record) __asm__("FUN_00496180");
extern unsigned int __cdecl ccm1q_convert_scalar_to_pair(void *destination, const void *source) __asm__("FUN_004936d0");
unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words) __asm__("FUN_00493705");

unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words)
{
  SdsFloatRecord unpacked = {0};
  ccm_decode_fp((int)&unpacked, (int)words);
  return round_to_float(destination, &unpacked);
}

/* The two node fields are contiguous in the PE. Use the same word order in
 * an array for the codec, which reads and writes both words. */
void __cdecl round_node_float_constant(SdsNodeCandidate *node)
{
  unsigned int words[] = {node->value_or_left_1c, node->value_hi_or_right_20};
  unsigned int scalar;
  ccm_narrow_float_encoding(&scalar, words);
  ccm1q_convert_scalar_to_pair(words, &scalar);
  node->value_or_left_1c = words[0];
  node->value_hi_or_right_20 = words[1];
}
