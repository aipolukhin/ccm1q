#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char *__cdecl unread_replayed_token(SdsTokenReplay *);
extern SdsTokenReplay *replayed_token_list;
extern SdsTokenReplay *token_replay_list;
extern int unget_token_words(void);
extern SdsTokenReplay *recording_stream_at_unget;
extern SdsTokenReplay *token_recording_stream;
extern int token_position;
extern int previous_token_position;
int __cdecl unget_token(void);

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
