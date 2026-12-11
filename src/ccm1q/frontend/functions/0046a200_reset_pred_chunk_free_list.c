/* 0046a200 reset_pred_chunk_free_list (READ: pred_chunk_free_list emptied (0)) */
#include "ccm1q_raw.h"
extern int pred_chunk_free_list __asm__("DAT_004b8be4");
void reset_pred_chunk_free_list() __asm__("FUN_0046a200");

void reset_pred_chunk_free_list()
{
  pred_chunk_free_list = 0;
}
