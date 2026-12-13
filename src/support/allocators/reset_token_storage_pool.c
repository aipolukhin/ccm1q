#include "compiler_abi.h"

int vfree(char *, unsigned int);
extern void *token_storage_pool;
unsigned int bufd_ptrs(void *, int);
int reset_token_storage_pool(void)
{
  vfree((char *)token_storage_pool, 0);
  return bufd_ptrs(token_storage_pool, 4);
}
