#include "compiler_abi.h"

extern char integer_kinds[CCM1Q_TYPE_KIND_COUNT];

int init_integer_kinds(void)
{
  unsigned int kind;

  for (kind = 0; kind < CCM1Q_TYPE_KIND_COUNT; ++kind)
    integer_kinds[kind] = 0;
  integer_kinds[CCM1Q_TYPE_KIND_CHAR] = 1;
  integer_kinds[CCM1Q_TYPE_KIND_SHORT] = 1;
  integer_kinds[CCM1Q_TYPE_KIND_INT] = 1;
  integer_kinds[CCM1Q_TYPE_KIND_LONG] = 1;
  integer_kinds[CCM1Q_TYPE_KIND_ENUM] = 1;
  integer_kinds[CCM1Q_TYPE_KIND_BIT_FIELD] = 1;
  return CCM1Q_TYPE_KIND_COUNT - 1;
}
