/* 0041a722. Restore the saved diagnostic text and release its storage. */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern void __cdecl backend_release_operand_text(int a1) __asm__("FUN_0041a6ee");
void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");

void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source)
{
  lib_strcpy(Destination, Source);
  backend_release_operand_text((int)Source);
}
