/* 00468dc0. Reset or read the function's pending address increment list. */
#include "ccm1q_raw.h"
#include "address_increments.h"

extern SdsPendingAddressIncrement *pending_address_increments __asm__("DAT_004b8be0");
extern char pending_increments_initialized __asm__("DAT_004b8bdc");
SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset) __asm__("FUN_00468dc0");

SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset)
{
  if (reset || !pending_increments_initialized)
  {
    pending_address_increments = nullptr;
    pending_increments_initialized = 1;
  }
  return pending_address_increments;
}
