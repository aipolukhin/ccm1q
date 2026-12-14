#include "driver_diagnostics.h"

extern int enabled_warning_classes;

int warning_class_enabled(const char *message)
{
  unsigned char warning_class = *message;

  return warning_class && (signed char)warning_class < 32 &&
         ((1u << (warning_class & 31)) & enabled_warning_classes) != 0;
}
