#ifndef CCM1Q_DRIVER_STREAMS_H
#define CCM1Q_DRIVER_STREAMS_H

typedef struct _iobuf CompilerStream;

CompilerStream *ccm1q_open_output(char *path, char *mode);
int stream_size(CompilerStream *stream);
int close_stream_slot(CompilerStream **slot);

#endif
