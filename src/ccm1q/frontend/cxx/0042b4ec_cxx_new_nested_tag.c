/* 0042b4ec cxx_new_nested_tag (READ: IDA. Creates the tag record, attaches the scope number selected by the enclosing class depth, and registers the tag in that scope.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern const unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern BOOL nominal_record_unflagged(void) __asm__("FUN_0042a0a9");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
SdsNominalRecordCandidate *__cdecl cxx_new_nested_tag(char record_class) __asm__("FUN_0042b4ec");

SdsNominalRecordCandidate *__cdecl cxx_new_nested_tag(char record_class)
{
  const unsigned short *scope = scope_stack_top;
  if ( nominal_record_unflagged() && cxx_class_depth.depth )
    scope += 2 * cxx_class_depth.depth;

  SdsNominalRecordCandidate *symbol;
  ccm_create_internal_symbol((_DWORD *)&symbol, &identifier_text, record_class, 1);
  const unsigned short tag_scope_id = scope[1];
  cxx_set_symbol_scope_id(symbol, tag_scope_id);
  ccm_install_internal_symbol((int)symbol, scope[1] + 1);
  return symbol;
}
