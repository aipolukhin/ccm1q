/* 004337b3 initialize_token_replay (READ: IDA. Initializes a five-word token replay record with a file-name marker and empty read cursors.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsSavedToken *__cdecl save_token_file_marker(void) __asm__("FUN_00433a7a");
SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream) __asm__("FUN_004337b3");

SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream)
{
  stream->first = save_token_file_marker();
  stream->last = stream->first;
  stream->current = nullptr;
  stream->previous = nullptr;
  stream->text = nullptr;
  return stream;
}
