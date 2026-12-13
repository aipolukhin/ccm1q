/* Decode a two-word constant, then round it to a scalar float. */
#include "compiler_abi.h"
#include "float_record.h"

extern int __cdecl ccm_decode_fp(int record, int words);
extern unsigned int __cdecl round_to_float(unsigned int *destination, SdsFloatRecord *record);
extern unsigned int __cdecl ccm1q_convert_scalar_to_pair(void *destination, const void *source);
unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words);

unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words)
{
  SdsFloatRecord unpacked = {0};
  ccm_decode_fp((int)&unpacked, (int)words);
  return round_to_float(destination, &unpacked);
}

/* The two node fields are contiguous in the PE. Use the same word order in
 * an array for the codec, which reads and writes both words. */
void __cdecl round_node_float_constant(SdsExpression *node)
{
  unsigned int words[] = {node->value_or_left, node->high_word_or_right};
  unsigned int scalar;
  ccm_narrow_float_encoding(&scalar, words);
  ccm1q_convert_scalar_to_pair(words, &scalar);
  node->value_or_left = words[0];
  node->high_word_or_right = words[1];
}
