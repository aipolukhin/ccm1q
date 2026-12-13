/* Compare two backend expressions using the ordinary equivalence mode. */
#include "compiler_abi.h"
extern unsigned int expressions_equal(int, int, unsigned int);
int ccm_same_expression(int left_address, int right_address)
{
  return expressions_equal(left_address, right_address, 0);
}
