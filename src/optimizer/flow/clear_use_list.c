#include "compiler_abi.h"
#include "object_uses.h"

void clear_use_list(SdsSourceStatement *statement)
{
  SdsSourceUseRecord *use = statement->first_use;

  while (use) {
    SdsSourceUseRecord *next = use->next;
    free_rewrite_use(use);
    use = next;
  }
  statement->first_use = 0;
}
