/* 00429c29 allocate_saved_token_text (READ: IDA. Allocates the requested 32-bit byte count, narrowed by the pool allocator in the token storage pool and returns the output slot address.) */
#include "ccm1q_raw.h"
extern int __cdecl bufd_ptrs(char *, short) __asm__("FUN_0048ed0d");
extern char *saved_token_pool __asm__("DAT_004a2b34");
char **__cdecl allocate_saved_token_text(char **text_out, unsigned int bytes) __asm__("FUN_00429c29");

char **__cdecl allocate_saved_token_text(char **text_out, unsigned int bytes)
{
  *text_out = (char *)bufd_ptrs(saved_token_pool, (short)bytes);
  return text_out;
}
