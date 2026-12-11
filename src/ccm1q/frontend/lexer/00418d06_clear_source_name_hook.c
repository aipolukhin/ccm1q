/* 00418d06 clear_source_name_hook (READ: the hook DAT_004b58e0 (set to 00418c6b with the source name, called by report_diagnostic) cleared) */
#include "ccm1q_raw.h"
extern int (__cdecl *ccm1q_ref_004b58e0)(_DWORD) __asm__("DAT_004b58e0");
void clear_source_name_hook() __asm__("FUN_00418d06");

void clear_source_name_hook()
{
  ccm1q_ref_004b58e0 = 0;
}
