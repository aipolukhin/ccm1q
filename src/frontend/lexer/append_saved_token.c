/* Links a saved token at the end of the replay list and returns the appended token. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *);
extern char str_addstok[];
SdsSavedToken *__cdecl append_saved_token(SdsSavedToken *token, SdsTokenReplay *stream);

SdsSavedToken *__cdecl append_saved_token(SdsSavedToken *token, SdsTokenReplay *stream)
{
  if ( !stream->last )
    ccm_template_error(str_addstok);
  stream->last->next = token;
  stream->last = token;
  return token;
}
