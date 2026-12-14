#include "compiler_abi.h"

void reset_event_handles(SdsEventHandleTable *table)
{
  table->head = 0;
  table->tail = 0;
}
