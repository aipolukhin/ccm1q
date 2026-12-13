#include "compiler_abi.h"
extern int spill_open_tail;
extern SdsSpillBookkeeping *spill_open_records;
extern int spill_closed_tail;
extern SdsSpillBookkeeping *spill_closed_records;
int reset_spill_records();

int reset_spill_records()
{
  spill_open_tail = 0;
  spill_open_records = 0;
  spill_closed_tail = 0;
  spill_closed_records = 0;
  return 0;
}
