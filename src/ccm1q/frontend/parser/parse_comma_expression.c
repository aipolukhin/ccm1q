#include "compiler_abi.h"
extern SdsExpression *__cdecl parse_operator(int, int, unsigned char *);
SdsExpression *__cdecl parse_comma_expression(int parse_flags, unsigned char *shape_flag);

SdsExpression *__cdecl parse_comma_expression(int parse_flags, unsigned char *shape_flag)
{
  return parse_operator(0, parse_flags, shape_flag);
}
