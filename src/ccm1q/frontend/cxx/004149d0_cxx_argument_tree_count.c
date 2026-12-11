/* 004149d0 cxx_argument_tree_count (READ: IDA. Counts argument entries down the right spine of the original opcode-50 list.) */
#include "ccm1q_raw.h"
int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *arguments) __asm__("FUN_004149d0");

int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *arguments)
{
  if ( !arguments )
    return 0;
  int count = 1;
  while ( arguments && arguments->opcode == 50 )
  {
    ++count;
    arguments = (const SdsNodeCandidate *)arguments->value_hi_or_right_20;
  }
  return count;
}
