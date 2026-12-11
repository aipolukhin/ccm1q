/* 00490deb. The original creates and tears down its frame without side
 * effects. No whole-image reference consumes the preserved entry EAX. */
#include "ccm1q_raw.h"
void driver_noop(void) __asm__("FUN_00490deb");

void driver_noop(void)
{
}
