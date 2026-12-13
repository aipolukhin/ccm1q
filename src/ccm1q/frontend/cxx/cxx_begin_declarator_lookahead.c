/* Saves symbol, replay and identifier state, then establishes a token recorder if needed. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSymbol *internal_symbol_tail;
extern SdsTokenReplay *token_replay_list;
extern SdsTokenReplay *token_recording_stream;
extern SdsTokenReplay cxx_lookahead_token_stream;
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *);
extern char *__cdecl backend_save_operand_text(char *);
extern char identifier_text;
char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved);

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
    saved->current = 0;
  }
  saved->identifier = backend_save_operand_text(&identifier_text);
  return saved->identifier;
}
