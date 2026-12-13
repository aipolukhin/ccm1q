/* Read the current backend rule mode. */
#include "ccm1q_types.h"

extern ccm1q_u32 rule_mode;
ccm1q_u32 __stdcall get_state(void);

ccm1q_u32 __stdcall get_state(void)
{
    return rule_mode;
}
