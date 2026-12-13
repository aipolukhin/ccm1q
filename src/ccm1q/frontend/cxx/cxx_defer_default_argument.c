/* Saves a token cursor for a class default argument and leaves the parameter delimiter for its caller. The only caller discards EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
extern SdsTokenReplay *token_replay_list;
extern SdsTokenReplay *token_recording_stream;
extern SdsTokenReplay cxx_deferred_argument_stream;
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream);
extern int __cdecl next_token(void);
extern int __cdecl unget_token(void);
extern int default_argument_count;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_default_argument_fragments;
extern SdsNameListBlock *cxx_default_argument_scope_markers;
extern int home_frames_off;
void __cdecl cxx_defer_default_argument(void);

void __cdecl cxx_defer_default_argument(void)
{
  SdsSavedToken *argument_start;
  if ( token_replay_list )
  {
    argument_start = token_replay_list->current;
  }
  else
  {
    if ( !token_recording_stream )
    {
      token_recording_stream = &cxx_deferred_argument_stream;
      initialize_token_replay(&cxx_deferred_argument_stream);
    }
    argument_start = token_recording_stream->last;
  }

  /* Leave the separator for the parameter parser. Nested parentheses can contain commas. */
  int paren_depth = 0;
  for ( ;; )
  {
    int token = next_token();
    if ( token == TOKEN_END_OF_FILE || (paren_depth == 0 && (token == TOKEN_COMMA || token == TOKEN_RIGHT_PAREN)) )
      break;
    if ( token == TOKEN_LEFT_PAREN )
      ++paren_depth;
    else if ( token == TOKEN_RIGHT_PAREN )
      --paren_depth;
  }
  if ( token_recording_stream )
    token_recording_stream = 0;
  unget_token();
  if ( home_frames_off )
    --default_argument_count;
  else
  {
    /* These block lists store the token cursor and its paired scope marker. */
    append_symbol_to_block_list((SdsSymbol *)argument_start, &cxx_default_argument_fragments);
    append_symbol_to_block_list(0, &cxx_default_argument_scope_markers);
  }
}
