#include "driver_unit.h"
#include "options_file.h"

enum { SWITCH_MODE_FREQ = 1, SWITCH_MODE_NOFREQ = 2 };

extern char unit_mode;
extern char current_mode;
extern char pending_mode_flag;

char init_unit_modes(void)
{
    unit_mode = compiler_options.disable_switch_frequency_order ? SWITCH_MODE_NOFREQ : SWITCH_MODE_FREQ;
    current_mode = unit_mode;
    pending_mode_flag = 0;
    return unit_mode;
}
