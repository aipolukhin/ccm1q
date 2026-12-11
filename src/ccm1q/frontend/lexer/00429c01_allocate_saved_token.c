/* 00429c01 allocate_saved_token (READ: IDA. Allocates the 16-byte saved-token record in the token storage pool and returns the output slot address.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl bufd_ptrs(char *, short) __asm__("FUN_0048ed0d");
extern char *saved_token_pool __asm__("DAT_004a2b34");
SdsSavedToken **__cdecl allocate_saved_token(SdsSavedToken **token_out) __asm__("FUN_00429c01");

SdsSavedToken **__cdecl allocate_saved_token(SdsSavedToken **token_out)
{
  *token_out = (SdsSavedToken *)bufd_ptrs(saved_token_pool, sizeof **token_out);
  return token_out;
}
