/* 00472966. Print the prefix and, once assigned, a record's offset and registers. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern __int64 __cdecl get_ian_asn(void *) __asm__("FUN_00406540");
extern const void *ccm1q_index_chunks __asm__("DAT_004bd668");
int __cdecl print_record_allocation(FILE *, const char *, void *) __asm__("FUN_00472966");

int __cdecl print_record_allocation(FILE *stream, const char *prefix, void *source_record)
{
    if (!source_record || !ccm1q_index_chunks)
        return lib_fprintf(stream, "%s\n", prefix);
    const unsigned __int64 assignment = get_ian_asn(source_record);
    return lib_fprintf(stream, "%soff=%lx, regs=%lx\n", prefix,
                       (unsigned long)assignment, (unsigned long)(assignment >> 32));
}
