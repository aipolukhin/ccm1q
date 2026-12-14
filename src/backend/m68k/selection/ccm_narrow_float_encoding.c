/* Decode a two-word constant, then round it to a scalar float. */
#include "compiler_abi.h"
#include "float_arithmetic.h"

unsigned int round_to_float(unsigned int *destination, SdsFloatRecord *record);
unsigned int ccm1q_convert_scalar_to_pair(void *destination, const void *source);
unsigned int ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words)
{
  SdsFloatRecord unpacked = {0};
  ccm_decode_fp(&unpacked, words);
  return round_to_float(destination, &unpacked);
}

/* Pass the two words to the codec in expression payload order.
 * The codec can update both words. */
void round_node_float_constant(SdsExpression *node)
{
  unsigned int words[] = {node->constant_word, node->constant_high_word};
  unsigned int scalar;
  ccm_narrow_float_encoding(&scalar, words);
  ccm1q_convert_scalar_to_pair(words, &scalar);
  node->constant_word = words[0];
  node->constant_high_word = words[1];
}
