/* Return the third argument unchanged in EAX. */
#include "ccm1q_types.h"

ccm1q_u32 __cdecl return_third(ccm1q_u32 first, ccm1q_u32 second, ccm1q_u32 third)
;

ccm1q_u32 __cdecl return_third(ccm1q_u32 first, ccm1q_u32 second, ccm1q_u32 third)
{
    (void)first;
    (void)second;
    return third;
}
