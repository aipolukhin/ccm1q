/* 0045584f warning_enabled (READ: option || warning_class_enabled(message): deadcode_removal's unused value warning) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl warning_class_enabled(const char *) __asm__("FUN_00493740");
BOOL warning_enabled(int forced, const char *message, ...) __asm__("FUN_0045584f");

BOOL warning_enabled(int forced, const char *message, ...)
{
  return forced || warning_class_enabled(message);
}
