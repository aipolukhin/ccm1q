#ifndef CCM1Q_DRIVER_STREAMS_H
#define CCM1Q_DRIVER_STREAMS_H

typedef struct _iobuf CompilerStream;

extern CompilerStream *asm_output;
extern CompilerStream *ccm1q_active_stream;

CompilerStream *ccm1q_output_begin(void);
CompilerStream *ccm1q_open_output(char *path, char *mode);
int stream_size(CompilerStream *stream);
int close_stream_slot(CompilerStream **slot);
void check_stream_error(const CompilerStream *stream);

int print_hex_word(CompilerStream *stream, int word);

/* Debug dumps use the host's 32-bit pointer representation. */
static inline int print_debug_address(CompilerStream *stream, const void *address)
{
  return print_hex_word(stream, (int)address);
}

void finish_output(void);

#endif
