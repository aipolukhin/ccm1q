/* 00410c9c bv_test (BINARY_TAG: reports "bv_test" when the bit is past the vector) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bv_test[] __asm__("s_bv_test_004a1f5c");
extern int ccm1q_ref_004a1ed0[32] __asm__("DAT_004a1ed0");
BOOL __cdecl bv_test(_DWORD *vector, unsigned int bit) __asm__("FUN_00410c9c");

/* The slot read by block_tests_symbol (004446e5) holds this word index
 * after the call from find_fold_use at 00443cfb. The write is at 00410d0c.
 */
BOOL __cdecl bv_test_with_word_index(_DWORD *vector, unsigned int bit, int *chunk_word_index)
{
  int word_index; // [esp+10h] [ebp-8h]
  _DWORD *chunk; // [esp+14h] [ebp-4h]

  word_index = bit >> 5;
  while ( vector )
  {
    chunk = vector;
    word_index -= vector[1];
    if ( word_index < 0 )
      break;
    vector = (_DWORD *)*vector;
  }
  if ( !vector )
    ccm_template_error(str_bv_test);
  word_index += chunk[1];
  if ( chunk_word_index )
    *chunk_word_index = word_index;
  return (chunk[word_index + 2] & ccm1q_ref_004a1ed0[bit & 0x1F]) != 0;
}

BOOL __cdecl bv_test(_DWORD *vector, unsigned int bit)
{
  return bv_test_with_word_index(vector, bit, nullptr);
}
