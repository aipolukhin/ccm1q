#include "compiler_abi.h"
extern int is_code_action(int action_address);
int no_code_after(unsigned int *action_words)
{
  const SdsAction *action = (const SdsAction *)action_words;
  while ( action && !is_code_action((int)action) )
    action = action->next;
  return action == 0;
}
