/* 00481bd5 token_message_text (READ: get_token's invalid directive: the token's text (copy_token_text, at most 59 characters) in token_message_buffer, its value (for "invalid #%s directive"). Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl copy_token_text(int, _BYTE *, int) __asm__("FUN_00481b31");
extern _BYTE token_message_buffer[64] __asm__("DAT_004b9d58");
_BYTE *__cdecl token_message_text(int token) __asm__("FUN_00481bd5");

_BYTE *__cdecl token_message_text(int token)
{
  copy_token_text(token, token_message_buffer, 60);
  return token_message_buffer;
}
