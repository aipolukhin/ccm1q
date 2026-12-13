/* Restarts replay at the saved cursor while retaining the recorder and speculative symbol state. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsTokenReplay *token_replay_list;
extern char position_saved;
extern SdsTokenReplay *token_recording_stream;
void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *saved);

void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *saved)
{
  token_replay_list = saved->replay;
  if ( saved->replay )
  {
    saved->replay->current = saved->current;
    saved->replay->previous = saved->current;
    position_saved = 0;
    return saved->current;
  }
  if ( token_recording_stream->last != token_recording_stream->first )
  {
    token_replay_list = token_recording_stream;
    token_recording_stream->current = saved->current;
    position_saved = 0;
    return saved->current;
  }
  return token_recording_stream;
}
