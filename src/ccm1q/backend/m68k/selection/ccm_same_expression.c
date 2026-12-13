/* Compare two backend expressions using the ordinary equivalence mode. */
#include "compiler_abi.h"
extern unsigned int __cdecl expressions_equal(int, int, unsigned int);
int __cdecl ccm_same_expression(int left_address, int right_address);

int __cdecl ccm_same_expression(int left_address, int right_address)
{
  return expressions_equal(left_address, right_address, 0);
}
