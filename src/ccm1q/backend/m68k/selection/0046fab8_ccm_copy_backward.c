/* 0046fab8. Copy a right-aligned string, including the leading nul. */
#include "ccm1q_raw.h"
int __cdecl ccm_copy_backward(char *destination, const char *source) __asm__("FUN_0046fab8");

int __cdecl ccm_copy_backward(char *destination, const char *source)
{
  while ((*destination = *source) != 0)
  {
    --destination;
    --source;
  }
  return 0;
}
