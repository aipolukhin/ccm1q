#include "compiler_abi.h"
extern int last_action_kind;
extern int last_listing_line_number;
void reset_listing_action_state();

void reset_listing_action_state()
{
  last_action_kind = 0;
  last_listing_line_number = 0;
}
