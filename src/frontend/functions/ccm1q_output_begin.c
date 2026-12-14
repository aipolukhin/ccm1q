/* Open the source listing stream using the "src" suffix and mark it pending. */
#include "ccm1q_types.h"
#include "driver_source.h"
#include "driver_streams.h"
extern char ccm1q_source_suffix[];
extern char ccm1q_open_mode[];
extern ccm1q_i8 ccm1q_output_pending;
CompilerStream *ccm1q_output_begin(void)
{
    char *filename = temporary_output_name(ccm1q_source_suffix);
    ccm1q_active_stream = ccm1q_open_output(filename, ccm1q_open_mode);
    asm_output = ccm1q_active_stream;
    ccm1q_output_pending = 1;
    return ccm1q_active_stream;
}
