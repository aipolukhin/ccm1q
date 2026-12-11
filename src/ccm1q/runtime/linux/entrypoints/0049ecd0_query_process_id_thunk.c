/* 0049ecd0. Read the process ID through the runtime import slot.
 * The temporary source-file name uses the low 15 bits of this value. */
#include "ccm1q_raw.h"
extern DWORD (__stdcall *runtime_get_process_id)(void) __asm__("PTR_GetCurrentProcessId_004c0218");
DWORD __stdcall query_process_id_thunk(void) __asm__("KERNEL32.DLL::GetCurrentProcessId__at_0049ecd0");

DWORD __stdcall query_process_id_thunk(void)
{
  return runtime_get_process_id();
}
