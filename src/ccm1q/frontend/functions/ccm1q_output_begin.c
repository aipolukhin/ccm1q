/* Open the source listing stream using the "src" suffix and mark it pending. */
#include "ccm1q_types.h"
/* The suffix is a string and the stream is opaque. */


extern char ccm1q_source_suffix[];
extern char ccm1q_open_mode[];
extern void *ccm1q_active_stream;
extern void *ccm1q_output_stream;
extern ccm1q_i8 ccm1q_output_pending;
extern char *__cdecl ccm1q_make_output_name(char *);
extern void *__cdecl ccm1q_open_output(char *, char *);
void *__cdecl ccm1q_output_begin(void);
void *__cdecl ccm1q_output_begin(void)
{
    char *filename = ccm1q_make_output_name(ccm1q_source_suffix);
    ccm1q_active_stream = ccm1q_open_output(filename, ccm1q_open_mode);
    ccm1q_output_stream = ccm1q_active_stream;
    ccm1q_output_pending = 1;
    return ccm1q_active_stream;
}
