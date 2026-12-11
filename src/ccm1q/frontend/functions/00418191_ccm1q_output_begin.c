/* 00418191. Open the source listing stream using the "src" suffix and mark it pending. */
#include "ccm1q_types.h"
/* CLEAN Hex-Rays 00418191, corrected for actual PE32 address operands.
 * The original PUSH at 0041819a passes the address of "src" at 004a27f0;
 * it does not read a pointer cell from that address. FILE stays opaque. */
extern char ccm1q_source_suffix[] __asm__("DAT_004a27f0");
extern char ccm1q_open_mode[] __asm__("DAT_004b5644");
extern void *ccm1q_active_stream __asm__("DAT_004a26b8");
extern void *ccm1q_output_stream __asm__("DAT_004a26c0");
extern ccm1q_i8 ccm1q_output_pending __asm__("DAT_004a26c4");
extern char *__cdecl ccm1q_make_output_name(char *) __asm__("FUN_00491440");
extern void *__cdecl ccm1q_open_output(char *, char *) __asm__("FUN_00491400");
void *__cdecl ccm1q_output_begin(void) __asm__("FUN_00418191");
void *__cdecl ccm1q_output_begin(void)
{
    char *filename = ccm1q_make_output_name(ccm1q_source_suffix);
    ccm1q_active_stream = ccm1q_open_output(filename, ccm1q_open_mode);
    ccm1q_output_stream = ccm1q_active_stream;
    ccm1q_output_pending = 1;
    return ccm1q_active_stream;
}
