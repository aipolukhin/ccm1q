/* Looks up or declares the __pure_error handler and restores the working identifier. */
#include "compiler_abi.h"
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_pure_error[];
extern int __cdecl ccm_find_internal_symbol(char);
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table();
extern int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class);
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
int __cdecl cxx_get_pure_virtual_handler(void);

int __cdecl cxx_get_pure_virtual_handler(void)
{
  SdsTypeHeader type_header;
  char *saved_identifier;
  int pure_handler_symbol;

  saved_identifier = backend_save_operand_text(&identifier_text);
  lib_strcpy(&identifier_text, str_pure_error);
  pure_handler_symbol = ccm_find_internal_symbol(0);
  if ( !pure_handler_symbol )
  {
    type_header.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
    type_header.derivation_count = 1;
    type_header.derivation_table = cxx_default_function_derivation_table();
    type_header.derivation_index = 0;
    pure_handler_symbol = declare_implicit_with_storage(&type_header, 0, 1, 1);
  }
  ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
  return pure_handler_symbol;
}
