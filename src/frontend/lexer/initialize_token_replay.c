/* Initializes a five-word token replay record with a file-name marker and empty read cursors. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSavedToken *save_token_file_marker(void);
SdsTokenReplay *initialize_token_replay(SdsTokenReplay *stream)
{
  stream->first = save_token_file_marker();
  stream->last = stream->first;
  stream->current = 0;
  stream->previous = 0;
  stream->text = 0;
  return stream;
}
