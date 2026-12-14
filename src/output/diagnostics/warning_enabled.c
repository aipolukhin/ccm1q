#include "driver_diagnostics.h"

int warning_enabled(int forced, const char *message)
{
  return forced || warning_class_enabled(message);
}
