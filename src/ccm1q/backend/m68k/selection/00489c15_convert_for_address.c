/* 00489c15 convert_for_address (READ: sets address_conversion (DAT_004b4ef0) and calls backend_convert_expression_type: the conversion of a pointer to an integer for address arithmetic) */
#include "ccm1q_raw.h"
extern char address_conversion __asm__("DAT_004b4ef0");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");

SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type)
{
  address_conversion = 1;
  return backend_convert_expression_type(node, target_type);
}
