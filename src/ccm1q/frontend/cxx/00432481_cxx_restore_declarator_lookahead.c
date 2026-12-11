/* 00432481 cxx_restore_declarator_lookahead (READ: IDA. Discards temporary symbols and restores the replay cursor, recorder and identifier state after lookahead.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *__cdecl discard_lookahead_symbols(SdsNominalRecordCandidate *) __asm__("FUN_0043254f");
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern char position_saved __asm__("DAT_004be4d2");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern void __cdecl ccm_restore_diagnostic_text(char *, char *) __asm__("FUN_0041a722");
extern char identifier_text __asm__("DAT_004be4e0");
void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved) __asm__("FUN_00432481");

void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved)
{
  if ( saved->symbol_tail != internal_symbol_tail )
    discard_lookahead_symbols(saved->symbol_tail);
  token_replay_list = saved->replay;
  if ( saved->replay )
  {
    saved->replay->current = saved->current;
    saved->replay->previous = saved->current;
    position_saved = 0;
  }
  else if ( token_recording_stream && token_recording_stream->last != token_recording_stream->first )
  {
    token_replay_list = token_recording_stream;
    token_recording_stream->current = saved->current;
    position_saved = 0;
  }
  token_recording_stream = saved->recorder;
  ccm_restore_diagnostic_text(&identifier_text, saved->identifier);
}
