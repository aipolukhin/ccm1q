/* 004323d7 cxx_begin_declarator_lookahead (READ: IDA. Saves symbol, replay and identifier state, then establishes a token recorder if needed.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern SdsTokenReplay cxx_lookahead_token_stream __asm__("DAT_004b7718");
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *) __asm__("FUN_004337b3");
extern char *__cdecl backend_save_operand_text(char *) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved) __asm__("FUN_004323d7");

char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved)
{
  saved->symbol_tail = internal_symbol_tail;
  saved->replay = token_replay_list;
  saved->recorder = token_recording_stream;
  if ( saved->replay )
  {
    saved->current = saved->replay->current;
    token_recording_stream = saved->replay;
  }
  else if ( saved->recorder )
  {
    saved->current = saved->recorder->last;
  }
  else
  {
    token_recording_stream = &cxx_lookahead_token_stream;
    initialize_token_replay(&cxx_lookahead_token_stream);
    saved->current = nullptr;
  }
  saved->identifier = backend_save_operand_text(&identifier_text);
  return saved->identifier;
}
