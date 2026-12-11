/* 0041ff37 always_true (READ: returns 1 (its type header argument unused)) */
#include "ccm1q_raw.h"
int __cdecl always_true(SdsTypeHeaderCandidate *ignored_type_header) __asm__("FUN_0041ff37");

// ?_Getcat@?$collate@G@@SAIXZ
// doubtful name
int __cdecl always_true(SdsTypeHeaderCandidate *ignored_type_header)
{
  return 1;
}
