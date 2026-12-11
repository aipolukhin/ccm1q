/* 00414554 parse_parenthesized_condition (READ: "(" expression ")" (parse_expression), the tree checked (check_const_assignments)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
extern _DWORD __cdecl parse_expression(int) __asm__("FUN_00441093");
extern int __cdecl check_const_assignments(int a1) __asm__("FUN_00406bf0");
int __cdecl parse_parenthesized_condition(int parse_flags) __asm__("FUN_00414554");

int __cdecl parse_parenthesized_condition(int parse_flags)
{
  int condition; // [esp+Ch] [ebp-4h]

  expect_token(13);
  condition = parse_expression(parse_flags);
  expect_token(14);
  return check_const_assignments(condition);
}
