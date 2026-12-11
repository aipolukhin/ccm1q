/* 0041a750 next_token (READ: the next token: from the replay buffer 004bdc2c, else the scanner 0041b541) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern SdsTokenReplay *replayed_token_list __asm__("DAT_004b73dc");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern int __cdecl read_replayed_token(SdsTokenReplay *) __asm__("FUN_004337f8");
extern int previous_token_position __asm__("DAT_004b73d8");
extern int token_position __asm__("DAT_004be4d4");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char position_saved __asm__("DAT_004be4d2");
extern int get_token(void) __asm__("FUN_0041b541");
extern _DWORD __cdecl listing_source_line(_DWORD) __asm__("FUN_00419406");
extern int scanned_token __asm__("DAT_004a2e1c");
extern SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *, int) __asm__("FUN_004339c7");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern SdsTokenReplay *recording_stream_at_unget __asm__("DAT_004b73d0");
int next_token() __asm__("FUN_0041a750");

int next_token()
{
  unsigned __int16 replayed_kind; // [esp+Ch] [ebp-8h]
  unsigned __int16 scanned_kind; // [esp+Ch] [ebp-8h]
  char was_pushed_back; // [esp+10h] [ebp-4h]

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
    listing_source_line(*(_DWORD *)(scanned_token + 4));
    previous_token_position = token_position;
    token_position = *(_DWORD *)(scanned_token + 4);
    if ( token_recording_stream && (!was_pushed_back || !recording_stream_at_unget) )
      record_scanned_token(token_recording_stream, scanned_kind);
    return scanned_kind;
  }
}
