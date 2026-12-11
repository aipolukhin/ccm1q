/* 0041ac40 open_token_space (READ: the token space opened (vopen), then open_pools) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern void *ccm1q_ref_004a2b20 __asm__("DAT_004a2b20");
extern char *__cdecl vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit) __asm__("FUN_0048e590");
extern SdsVirtualPoolOptions *virtual_pool_options __asm__("PTR_DAT_004b59c0");
extern void __cdecl fatal_definition_pool_limit(void) __asm__("FUN_0041ac68");
extern int open_pools(void) __asm__("FUN_00429456");
int open_token_space() __asm__("FUN_0041ac40");

int open_token_space()
{
  ccm1q_ref_004a2b20 = (void *)vopen(virtual_pool_options, fatal_definition_pool_limit);
  return open_pools();
}
