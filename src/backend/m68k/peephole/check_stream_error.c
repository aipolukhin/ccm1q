#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "stream_io.h"

void check_stream_error(const CompilerStream *stream)
{
  if (stream_has_error(stream))
    report_stream_failure();
}
