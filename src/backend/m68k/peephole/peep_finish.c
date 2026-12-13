#include "compiler_abi.h"

int peeplab(char *Source, size_t Count);
int peep_finish(void)
{
  return peeplab(0, 0);
}
