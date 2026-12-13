/* Read the process ID through the runtime import slot.
 * The temporary source-file name uses the low 15 bits of this value. */
#include "compiler_abi.h"
extern DWORD (__stdcall *runtime_get_process_id)(void);
DWORD __stdcall query_process_id_thunk(void);

DWORD __stdcall query_process_id_thunk(void)
{
  return runtime_get_process_id();
}
