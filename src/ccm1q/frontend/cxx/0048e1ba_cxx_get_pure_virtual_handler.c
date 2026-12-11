/* 0048e1ba cxx_get_pure_virtual_handler (READ: IDA. Looks up or declares the __pure_error handler and restores the working identifier.) */
#include "ccm1q_raw.h"
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_pure_error[] __asm__("s__pure_error_004b52a4");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table() __asm__("FUN_0047f742");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class) __asm__("FUN_00434d80");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
int __cdecl cxx_get_pure_virtual_handler(void) __asm__("FUN_0048e1ba");

int __cdecl cxx_get_pure_virtual_handler(void)
{
  SdsTypeHeaderCandidate type_header;
  char *saved_identifier;
  int pure_handler_symbol;

  saved_identifier = backend_save_operand_text(&identifier_text);
  lib_strcpy(&identifier_text, str_pure_error);
  pure_handler_symbol = ccm_find_internal_symbol(0);
  if ( !pure_handler_symbol )
  {
    type_header.kind_qualifiers = 1;
    type_header.derivation_count = 1;
    type_header.derivation_table = cxx_default_function_derivation_table();
    type_header.derivation_index = 0;
    pure_handler_symbol = declare_implicit_with_storage(&type_header, 0, 1, 1);
  }
  ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
  return pure_handler_symbol;
}
