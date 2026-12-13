/* Test for an underived float, double or long double. */
#include "compiler_abi.h"
int __cdecl ccm_header_is_floating(unsigned char *header_bytes);

int __cdecl ccm_header_is_floating(unsigned char *header_bytes)
{
  int kind;

  if ( header_bytes[1] )
    return 0;
  kind = *header_bytes & CCM1Q_TYPE_BASE_MASK;
  return kind == CCM1Q_TYPE_KIND_FLOAT || kind == CCM1Q_TYPE_KIND_DOUBLE || kind == CCM1Q_TYPE_KIND_LONG_DOUBLE;
}
