#ifndef CCM1Q_DRIVER_STREAMS_H
#define CCM1Q_DRIVER_STREAMS_H

typedef struct _iobuf CompilerStream;

CompilerStream *__cdecl ccm1q_open_output(char *path, char *mode);
int __cdecl stream_size(CompilerStream *stream);
int __cdecl close_stream_slot(CompilerStream **slot);

#endif
