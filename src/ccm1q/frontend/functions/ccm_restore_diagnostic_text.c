/* Restore the saved diagnostic text and release its storage. */
#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern void __cdecl backend_release_operand_text(int);
void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);

void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source)
{
  lib_strcpy(Destination, Source);
  backend_release_operand_text((int)Source);
}
