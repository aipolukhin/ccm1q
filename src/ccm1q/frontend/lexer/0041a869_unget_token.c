/* 0041a869 unget_token (READ: pushes the last token back (the replay buffer, or the scanner's 0041ba01)) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl unread_replayed_token(SdsTokenReplay *) __asm__("FUN_00433916");
extern SdsTokenReplay *replayed_token_list __asm__("DAT_004b73dc");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern int unget_token_words(void) __asm__("FUN_0041ba01");
extern SdsTokenReplay *recording_stream_at_unget __asm__("DAT_004b73d0");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern int token_position __asm__("DAT_004be4d4");
extern int previous_token_position __asm__("DAT_004b73d8");
int __cdecl unget_token(void) __asm__("FUN_0041a869");

int __cdecl unget_token(void)
{
  if ( replayed_token_list )
  {
    unread_replayed_token(replayed_token_list);
    token_replay_list = replayed_token_list;
  }
  else
  {
    unget_token_words();
  }
  recording_stream_at_unget = token_recording_stream;
  token_position = previous_token_position;
  return previous_token_position;
}
