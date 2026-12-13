/* Check whether a parenthesized prefix starts a declaration. */
#include "compiler_abi.h"

extern char cxx_noninitializer_prefix_tokens[14];
int cxx_is_noninitializer_prefix(int token)
{
  unsigned int token_index;

  for ( token_index = 0; token_index < sizeof cxx_noninitializer_prefix_tokens; ++token_index )
  {
    if ( cxx_noninitializer_prefix_tokens[token_index] == token )
      return 1;
  }
  return 0;
}
