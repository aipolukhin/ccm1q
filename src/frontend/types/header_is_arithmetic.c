#include "compiler_abi.h"
extern int ccm_header_is_integer(SdsTypeHeader *type_header);
extern int ccm_header_is_floating(unsigned char *);
int header_is_arithmetic(SdsTypeHeader *type_header)
{
  return ccm_header_is_integer(type_header) || ccm_header_is_floating(type_header);
}
