#include "compiler_abi.h"

extern short pool_disk_disabled;
void disable_pool_disk(void)
{
  pool_disk_disabled = 1;
}
