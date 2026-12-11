/* 00490f17. Return 512, the size of the diagnostic buffer at 004beaa0. */
#include "ccm1q_raw.h"
unsigned int diagnostic_message_capacity(void) __asm__("FUN_00490f17");

unsigned int diagnostic_message_capacity(void)
{
    return 512;
}
