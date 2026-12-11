/* 00493740 warning_class_enabled (READ: a message whose first byte (its class, below 32) has its bit set in DAT_004b58c0) */
#include "ccm1q_raw.h"
extern int enabled_warning_classes __asm__("DAT_004b58c0");
BOOL __cdecl warning_class_enabled(_BYTE *message) __asm__("FUN_00493740");

BOOL __cdecl warning_class_enabled(_BYTE *message)
{
  return *message && (char)*message < 32 && ((1 << *message) & enabled_warning_classes) != 0;
}
