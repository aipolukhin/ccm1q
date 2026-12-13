#include "compiler_abi.h"
extern int pred_chunk_free_list;
void reset_pred_chunk_free_list();

void reset_pred_chunk_free_list()
{
  pred_chunk_free_list = 0;
}
