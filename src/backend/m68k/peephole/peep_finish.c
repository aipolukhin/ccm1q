#include "compiler_abi.h"
extern int peeplab(char *Source, size_t Count);
int peep_finish()
{
  return peeplab(0, 0);
}
