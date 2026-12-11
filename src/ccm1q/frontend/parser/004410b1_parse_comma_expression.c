/* 004410b1 parse_comma_expression (READ: parse_operator from level 0: a full (comma) expression) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl parse_operator(int a1, int a2, _BYTE *a3) __asm__("FUN_00440cf0");
SdsNodeCandidate *__cdecl parse_comma_expression(int parse_flags, _BYTE *shape_flag) __asm__("FUN_004410b1");

SdsNodeCandidate *__cdecl parse_comma_expression(int parse_flags, _BYTE *shape_flag)
{
  return parse_operator(0, parse_flags, shape_flag);
}
