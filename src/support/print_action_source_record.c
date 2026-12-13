/* Describe an indexed source record and its loop-invariance state. */
#include "compiler_abi.h"
#include "flow_lists.h"

int lib_fprintf(FILE *, const char *, ...);

int print_action_source_record(FILE *stream, const SdsSourceStatement *source_record)
{
    static const char *const invariance_names[] = { "UNK", "POSS", "YES", "NO", "YESP", "MOVE" };
    if (!source_record)
        return lib_fprintf(stream, ", no index");
    if (source_record->statement_index == (unsigned int)-1)
        lib_fprintf(stream, ", no index");
    else
        lib_fprintf(stream, ", Index: %ld", (long)source_record->statement_index);
    lib_fprintf(stream, ", lineno = %ld", (long)source_record->diagnostic_position);
    const unsigned int kind = ((const SdsInvariantWorkItem *)source_record)->state;
    return lib_fprintf(stream, ", inv:%s", kind < sizeof(invariance_names) / sizeof(invariance_names[0])
                       ? invariance_names[kind] : "???");
}
