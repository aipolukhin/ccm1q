/* Copy a right-aligned string, including the leading nul. */
#include "compiler_abi.h"

int ccm_copy_backward(char *destination, const char *source)
{
  while ((*destination = *source) != 0)
  {
    --destination;
    --source;
  }
  return 0;
}
