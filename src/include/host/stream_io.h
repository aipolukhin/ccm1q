#ifndef CCM1Q_STREAM_IO_H
#define CCM1Q_STREAM_IO_H

#include "compiler_abi.h"
#include "driver_streams.h"

int lib_fgetc(CompilerStream *stream);
int lib_flsbuf(int character, CompilerStream *stream);

/* The refill entry retains the compiler CRT's count and error handling. */
static inline void stream_write_byte(CompilerStream *stream, int character)
{
  if (--stream->_cnt < 0)
    lib_flsbuf(character, stream);
  else
    *stream->_ptr++ = (unsigned char)character;
}

enum {
  COMPILER_STREAM_EOF_FLAG = 0x10,
  COMPILER_STREAM_ERROR_FLAG = 0x20
};

static inline int stream_at_end(const CompilerStream *stream)
{
  return (stream->_flag & COMPILER_STREAM_EOF_FLAG) != 0;
}

static inline int stream_has_error(const CompilerStream *stream)
{
  return (stream->_flag & COMPILER_STREAM_ERROR_FLAG) != 0;
}

#endif
