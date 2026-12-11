/* 004698dc. Append a pending increment in discovery order. */
#include "ccm1q_raw.h"
#include "address_increments.h"

extern SdsPendingAddressIncrement *pending_address_increments __asm__("DAT_004b8be0");
SdsPendingAddressIncrement *__cdecl append_chain_24(SdsPendingAddressIncrement *increment) __asm__("FUN_004698dc");

SdsPendingAddressIncrement *__cdecl append_chain_24(SdsPendingAddressIncrement *increment)
{
  SdsPendingAddressIncrement **link = &pending_address_increments;
  while (*link)
    link = &(*link)->next;
  *link = increment;
  return increment;
}
