#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "scanner_text.h"

void copy_token_text(const SdsScannedTokenText *scanned, char *out_text, int capacity)
{
  const SdsTokenTextFragment *suffix;
  const char *text;
  int remaining;

  text = scanned->text;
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
  }
  *out_text = 0;
}
