/* Reset or read the function's pending address increment list. */
#include "compiler_abi.h"
#include "address_increments.h"

extern SdsPendingAddressIncrement *pending_address_increments;
extern char pending_increments_initialized;
SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset);

SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset)
{
  if (reset || !pending_increments_initialized)
  {
    pending_address_increments = 0;
    pending_increments_initialized = 1;
  }
  return pending_address_increments;
}
