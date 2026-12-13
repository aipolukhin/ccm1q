/* Append a pending increment in discovery order. */
#include "compiler_abi.h"
#include "address_increments.h"

extern SdsPendingAddressIncrement *pending_address_increments;
SdsPendingAddressIncrement *__cdecl append_pending_address_increment(SdsPendingAddressIncrement *increment);

SdsPendingAddressIncrement *__cdecl append_pending_address_increment(SdsPendingAddressIncrement *increment)
{
  SdsPendingAddressIncrement **link = &pending_address_increments;
  while (*link)
    link = &(*link)->next;
  *link = increment;
  return increment;
}
