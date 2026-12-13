#include "driver_unit.h"

extern unsigned int internal_label_counter;

void reset_internal_labels(void)
{
    internal_label_counter = 1;
}
