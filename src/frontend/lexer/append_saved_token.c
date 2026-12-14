/* Links a saved token at the end of the replay list and returns the appended token. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "cxx_parse_state.h"

extern char str_addstok[];
SdsSavedToken *append_saved_token(SdsSavedToken *token, SdsTokenReplay *stream)
{
  if ( !stream->last )
    report_internal_error(str_addstok);
  stream->last->next = token;
  stream->last = token;
  return token;
}
