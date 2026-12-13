/* Report one lifetime transition and its source variable name. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
int __cdecl print_live_bit(const SdsSourceVariableAnalysis *, unsigned int, const char *);

int __cdecl print_live_bit(const SdsSourceVariableAnalysis *variable, unsigned int bit_index, const char *transition)
{
    return lib_printf("%20s: %4d: %s\n", transition, (int)bit_index, variable ? variable->name : "");
}
