/* 00433c72 append_saved_token (READ: IDA. Links a saved token at the end of the replay list and returns the appended token.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_addstok[] __asm__("s_addstok_004a5ad4");
SdsSavedToken *__cdecl append_saved_token(SdsSavedToken *token, SdsTokenReplay *stream) __asm__("FUN_00433c72");

SdsSavedToken *__cdecl append_saved_token(SdsSavedToken *token, SdsTokenReplay *stream)
{
  if ( !stream->last )
    ccm_template_error(str_addstok);
  stream->last->next = token;
  stream->last = token;
  return token;
}
