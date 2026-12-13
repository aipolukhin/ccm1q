#include "compiler_abi.h"
extern char assign_operator_text[];
extern char add_assign_operator_text[];
extern char subtract_assign_operator_text[];
extern char multiply_assign_operator_text[];
extern char divide_assign_operator_text[];
extern char remainder_assign_operator_text[];
extern char shift_right_assign_operator_text[];
extern char shift_left_assign_operator_text[];
extern char and_assign_operator_text[];
extern char xor_assign_operator_text[];
extern char or_assign_operator_text[];
extern char add_operator_text[];
extern char subtract_operator_text[];
extern char multiply_operator_text[];
extern char divide_operator_text[];
extern char remainder_operator_text[];
extern char shift_right_operator_text[];
extern char shift_left_operator_text[];
extern char bitwise_and_operator_text[];
extern char bitwise_xor_operator_text[];
extern char bitwise_or_operator_text[];
extern char equal_operator_text[];
extern char not_equal_operator_text[];
extern char less_operator_text[];
extern char greater_operator_text[];
extern char less_equal_operator_text[];
extern char greater_equal_operator_text[];
extern int __cdecl hex_byte_text(char *Buffer, int);
extern char rule_kind_hex_buffer[24];
char *__cdecl rule_kind_name(int rule_kind);

char *__cdecl rule_kind_name(int rule_kind)
{
  char *name;

  switch ( rule_kind )
  {
    case '3':
      name = assign_operator_text;
      break;
    case '4':
      name = add_assign_operator_text;
      break;
    case '5':
      name = subtract_assign_operator_text;
      break;
    case '6':
      name = multiply_assign_operator_text;
      break;
    case '7':
      name = divide_assign_operator_text;
      break;
    case '8':
      name = remainder_assign_operator_text;
      break;
    case 'C':
      name = shift_right_assign_operator_text;
      break;
    case 'D':
      name = shift_left_assign_operator_text;
      break;
    case 'E':
      name = and_assign_operator_text;
      break;
    case 'F':
      name = xor_assign_operator_text;
      break;
    case 'G':
      name = or_assign_operator_text;
      break;
    case 'H':
      name = add_operator_text;
      break;
    case 'I':
      name = subtract_operator_text;
      break;
    case 'J':
    case 'L':
    case 'M':
      name = multiply_operator_text;
      break;
    case 'K':
      name = divide_operator_text;
      break;
    case 'P':
      name = remainder_operator_text;
      break;
    case 'Q':
      name = shift_right_operator_text;
      break;
    case 'R':
      name = shift_left_operator_text;
      break;
    case 'S':
      name = bitwise_and_operator_text;
      break;
    case 'T':
      name = bitwise_xor_operator_text;
      break;
    case 'U':
      name = bitwise_or_operator_text;
      break;
    case 'V':
      name = equal_operator_text;
      break;
    case 'W':
      name = not_equal_operator_text;
      break;
    case 'X':
      name = less_operator_text;
      break;
    case 'Y':
      name = greater_operator_text;
      break;
    case 'Z':
      name = less_equal_operator_text;
      break;
    case '[':
      name = greater_equal_operator_text;
      break;
    default:
      name = (char *)hex_byte_text(rule_kind_hex_buffer, rule_kind);
      break;
  }
  return name;
}
