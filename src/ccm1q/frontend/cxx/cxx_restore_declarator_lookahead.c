/* Discards temporary symbols and restores the replay cursor, recorder and identifier state after lookahead. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSymbol *__cdecl discard_lookahead_symbols(SdsSymbol *);
extern SdsSymbol *internal_symbol_tail;
extern SdsTokenReplay *token_replay_list;
extern char position_saved;
extern SdsTokenReplay *token_recording_stream;
extern void __cdecl ccm_restore_diagnostic_text(char *, char *);
extern char identifier_text;
void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved);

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
