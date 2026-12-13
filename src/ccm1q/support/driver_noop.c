/* The original creates and tears down its frame without side
 * effects. No whole-image reference consumes the preserved entry EAX. */
#include "compiler_abi.h"
void driver_noop(void);

void driver_noop(void)
{
}
