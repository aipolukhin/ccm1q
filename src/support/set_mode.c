/* Set the current section index to slot 8. */
#include "ccm1q_types.h"

extern ccm1q_u32 current_section;
void __stdcall set_mode(void);

void __stdcall set_mode(void)
{
    current_section = 8u;
}
