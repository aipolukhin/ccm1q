/* Print the prefix and, once assigned, a record's offset and registers. */
#include "compiler_abi.h"
#include "statement_allocation.h"

int lib_fprintf(FILE *, const char *, ...);
int print_record_allocation(FILE *, const char *, void *);

int print_record_allocation(FILE *stream, const char *prefix, void *source_record)
{
    if (!source_record || !statement_allocation_chunks)
        return lib_fprintf(stream, "%s\n", prefix);
    const unsigned long long assignment = read_statement_allocation(source_record);
    return lib_fprintf(stream, "%soff=%lx, regs=%lx\n", prefix,
                       (unsigned long)assignment, (unsigned long)(assignment >> 32));
}
