/* 00418bbb dialect_option (READ: returns opt_50_dialect (the scanner's dialect tests)) */
#include "ccm1q_raw.h"
extern char opt_50_dialect __asm__("DAT_004be690");
int dialect_option() __asm__("FUN_00418bbb");

int dialect_option()
{
  return opt_50_dialect;
}
