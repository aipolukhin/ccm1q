/* 004530e7. Report one lifetime transition and its source variable name. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
int __cdecl print_live_bit(const SdsSourceVariableAnalysisCandidate *, unsigned int, const char *) __asm__("FUN_004530e7");

int __cdecl print_live_bit(const SdsSourceVariableAnalysisCandidate *variable, unsigned int bit_index, const char *transition)
{
    return lib_printf("%20s: %4d: %s\n", transition, (int)bit_index, variable ? variable->name_prefix_30 : "");
}
