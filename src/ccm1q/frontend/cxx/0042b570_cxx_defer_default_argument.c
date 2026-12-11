/* 0042b570 cxx_defer_default_argument (READ: IDA. Saves a token cursor for a class default argument and leaves the parameter delimiter for its caller. The only caller discards EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern SdsTokenReplay cxx_deferred_argument_stream __asm__("DAT_004b74f8");
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream) __asm__("FUN_004337b3");
extern int __cdecl next_token(void) __asm__("FUN_0041a750");
extern int __cdecl unget_token(void) __asm__("FUN_0041a869");
extern int default_argument_count __asm__("DAT_004bd248");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_default_argument_fragments __asm__("DAT_004bd250");
extern SdsNameListBlock *cxx_default_argument_scope_markers __asm__("DAT_004bd244");
extern int home_frames_off __asm__("DAT_004be754");
void __cdecl cxx_defer_default_argument(void) __asm__("FUN_0042b570");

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
    if ( token == 63 || (paren_depth == 0 && (token == 44 || token == 14)) )
      break;
    if ( token == 13 )
      ++paren_depth;
    else if ( token == 14 )
      --paren_depth;
  }
  if ( token_recording_stream )
    token_recording_stream = nullptr;
  unget_token();
  if ( home_frames_off )
    --default_argument_count;
  else
  {
    /* These block lists store the token cursor and its paired scope marker. */
    append_symbol_to_block_list((SdsNominalRecordCandidate *)argument_start, &cxx_default_argument_fragments);
    append_symbol_to_block_list(nullptr, &cxx_default_argument_scope_markers);
  }
}
