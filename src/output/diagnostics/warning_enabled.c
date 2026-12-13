#include "compiler_abi.h"
extern unsigned int __cdecl warning_class_enabled(const char *);
int warning_enabled(int forced, const char *message, ...);

int warning_enabled(int forced, const char *message, ...)
{
  return forced || warning_class_enabled(message);
}
