/* Print the prefix and, once assigned, a record's offset and registers. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
extern long long __cdecl get_ian_asn(void *);
extern const void *ccm1q_index_chunks;
int __cdecl print_record_allocation(FILE *, const char *, void *);

int __cdecl print_record_allocation(FILE *stream, const char *prefix, void *source_record)
{
    if (!source_record || !ccm1q_index_chunks)
        return lib_fprintf(stream, "%s\n", prefix);
    const unsigned long long assignment = get_ian_asn(source_record);
    return lib_fprintf(stream, "%soff=%lx, regs=%lx\n", prefix,
                       (unsigned long)assignment, (unsigned long)(assignment >> 32));
}
