#include "compiler_abi.h"
#include "flow_blocks.h"

void reset_pred_chunk_free_list(void)
{
  pred_chunk_free_list = 0;
}
