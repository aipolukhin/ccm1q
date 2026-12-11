/* 0048b150 make_address_of_function (READ: unary token 5 (&), second form) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl take_address(int function_address) __asm__("FUN_0048ae77");
SdsNodeCandidate *__cdecl make_address_of_function(int function_address) __asm__("FUN_0048b150");

SdsNodeCandidate *__cdecl make_address_of_function(int function_address)
{
  return take_address(function_address);
}
