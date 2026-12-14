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

#endif
