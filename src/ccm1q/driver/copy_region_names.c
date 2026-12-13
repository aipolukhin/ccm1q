#include "driver_regions.h"

const char **copy_region_names(void)
{
    return copy_section_names(section_names, default_region_names);
}
