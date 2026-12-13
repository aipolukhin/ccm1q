#include "compiler_abi.h"

enum { STREAM_ERROR = 0x20 };

int report_stream_failure(void);

int check_output_stream(int stream_word)
{
  const FILE *stream = (const FILE *)stream_word;
  if (stream->_flag & STREAM_ERROR)
    return report_stream_failure();
  return stream_word;
}
