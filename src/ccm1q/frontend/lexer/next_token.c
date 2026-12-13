#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int poll_break();
extern int poll_break_counter;
extern SdsTokenReplay *replayed_token_list;
extern SdsTokenReplay *token_replay_list;
extern int __cdecl read_replayed_token(SdsTokenReplay *);
extern int previous_token_position;
extern int token_position;
extern int diagnostic_position;
extern char position_saved;
extern int get_token(void);
extern unsigned int __cdecl listing_source_line(unsigned int);
extern int scanned_token;
extern SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *, int);
extern SdsTokenReplay *token_recording_stream;
extern SdsTokenReplay *recording_stream_at_unget;
int next_token();

int next_token()
{
  unsigned short replayed_kind;
  unsigned short scanned_kind;
  char was_pushed_back;

  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  replayed_token_list = token_replay_list;
  if ( token_replay_list )
  {
    replayed_kind = read_replayed_token(token_replay_list);
    previous_token_position = token_position;
    token_position = diagnostic_position;
    if ( token_replay_list->last == token_replay_list->current )
      token_replay_list = 0;
    return replayed_kind;
  }
  else
  {
    was_pushed_back = position_saved;
    scanned_kind = get_token();
    listing_source_line(*(unsigned int *)(scanned_token + 4));
    previous_token_position = token_position;
    token_position = *(unsigned int *)(scanned_token + 4);
    if ( token_recording_stream && (!was_pushed_back || !recording_stream_at_unget) )
      record_scanned_token(token_recording_stream, scanned_kind);
    return scanned_kind;
  }
}
