/* 00433730 cxx_rewind_lookahead_tokens (READ: IDA. Restarts replay at the saved cursor while retaining the recorder and speculative symbol state.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern char position_saved __asm__("DAT_004be4d2");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *saved) __asm__("FUN_00433730");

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
