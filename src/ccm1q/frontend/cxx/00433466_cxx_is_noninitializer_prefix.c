/* 00433466 cxx_is_noninitializer_prefix (READ: IDA. Tests a token against the original 14-entry table of tokens indicating a declaration during parenthesis lookahead.) */
#include "ccm1q_raw.h"
extern char cxx_noninitializer_prefix_tokens[14] __asm__("DAT_004a5a98");
int __cdecl cxx_is_noninitializer_prefix(int token) __asm__("FUN_00433466");

int __cdecl cxx_is_noninitializer_prefix(int token)
{
  unsigned int token_index;

  for ( token_index = 0; token_index < sizeof cxx_noninitializer_prefix_tokens; ++token_index )
  {
    if ( cxx_noninitializer_prefix_tokens[token_index] == token )
      return 1;
  }
  return 0;
}
