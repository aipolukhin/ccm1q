/* 00481450 reset_spill_records (READ: the spill bookkeeping lists (DAT_004b9d38, DAT_004b9d20) and their counts (DAT_004b9d3c, DAT_004b9d24) emptied) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b9d3c __asm__("DAT_004b9d3c");
extern SdsSpillBookkeepingCandidate *spill_open_records __asm__("DAT_004b9d38");
extern int ccm1q_ref_004b9d24 __asm__("DAT_004b9d24");
extern SdsSpillBookkeepingCandidate *spill_closed_records __asm__("DAT_004b9d20");
int reset_spill_records() __asm__("FUN_00481450");

int reset_spill_records()
{
  ccm1q_ref_004b9d3c = 0;
  spill_open_records = nullptr;
  ccm1q_ref_004b9d24 = 0;
  spill_closed_records = nullptr;
  return 0;
}
