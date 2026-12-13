#include "compiler_abi.h"
extern int vfree(char *, unsigned int);
extern void *token_storage_pool;
extern unsigned int bufd_ptrs(void *, int);
int reset_token_storage_pool()
{
  vfree((char *)token_storage_pool, 0);
  return bufd_ptrs(token_storage_pool, 4);
}
