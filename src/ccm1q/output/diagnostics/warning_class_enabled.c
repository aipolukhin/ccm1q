#include "compiler_abi.h"
extern int enabled_warning_classes;
int __cdecl warning_class_enabled(unsigned char *message);

int __cdecl warning_class_enabled(unsigned char *message)
{
  return *message && (char)*message < 32 && ((1 << *message) & enabled_warning_classes) != 0;
}
