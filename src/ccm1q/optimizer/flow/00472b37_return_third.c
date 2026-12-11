/* 00472b37. Return the third argument unchanged in EAX. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

ccm1q_u32 __cdecl return_third(ccm1q_u32 first, ccm1q_u32 second, ccm1q_u32 third)
    CCM1Q_ELF_LABEL(FUN_00472b37);

ccm1q_u32 __cdecl return_third(ccm1q_u32 first, ccm1q_u32 second, ccm1q_u32 third)
{
    (void)first;
    (void)second;
    return third;
}
