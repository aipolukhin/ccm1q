#include "compiler_abi.h"
#include "scanner_text.h"

int copy_token_text(int token, unsigned char *out_text, int capacity)
{
  const SdsScannedTokenText *scanned = (const SdsScannedTokenText *)token;
  const SdsTokenTextFragment *suffix;
  int copied;
  const char *text;
  int remaining;

  text = scanned->text;
  copied = 0;
  suffix = scanned->suffix;
  for ( remaining = capacity - 1; remaining > 0; --remaining )
  {
    while ( !*text && suffix )
    {
      text = suffix->text;
      suffix = suffix->next;
    }
    if ( !*text )
      break;
    *out_text++ = *text++;
    ++copied;
  }
  *out_text = 0;
  return copied;
}
