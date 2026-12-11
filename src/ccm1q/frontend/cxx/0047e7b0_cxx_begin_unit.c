/* 0047e7b0 cxx_begin_unit (READ: IDA 0047e7b6–0047e879 resets C++ lists and initializes member-pointer and operator new types. The sole call at 0043a07c does not consume EAX.) */
#include "ccm1q_raw.h"
extern int cxx_deferred_definitions __asm__("DAT_004bc46c");
extern int cxx_static_constructor_list __asm__("DAT_004bc468");
extern int cxx_static_destructor_list __asm__("DAT_004bc464");
extern int cxx_deferred_virtual_thunks __asm__("DAT_004bc478");
extern int cxx_static_initializers __asm__("DAT_004bc474");
extern int cxx_static_objects __asm__("DAT_004bd6a4");
extern int cxx_local_static_dtors __asm__("DAT_004bd6dc");
extern int cxx_referenced_static_functions __asm__("DAT_004bc470");
extern int cxx_virtual_call_classes __asm__("DAT_004b9d04");
extern int cxx_inline_owner_records __asm__("DAT_004bd620");
extern int cxx_inline_fragments __asm__("DAT_004bd618");
extern int cxx_inline_scope_markers __asm__("DAT_004bd614");
extern int cxx_default_argument_fragments __asm__("DAT_004bd250");
extern int cxx_default_argument_scope_markers __asm__("DAT_004bd244");
extern int cxx_virtual_cast_thunk_groups __asm__("DAT_004b9d10");
extern int cxx_virtual_call_symbols __asm__("DAT_004b9d18");
extern int cxx_anonymous_member_paths __asm__("DAT_004bc3e8");
extern SdsDerivationEntryCandidate *cxx_default_function_derivations __asm__("DAT_004b9d0c");
extern int cxx_pending_names __asm__("DAT_004bcc88");
extern unsigned int __cdecl cxx_init_member_pointer_types(void) __asm__("FUN_0045bbc5");
extern int __cdecl cxx_declare_builtin_operator_new(void) __asm__("FUN_0045fa70");
void __cdecl cxx_begin_unit(void) __asm__("FUN_0047e7b0");

void __cdecl cxx_begin_unit(void)
{
  cxx_deferred_definitions = 0;
  cxx_static_constructor_list = 0;
  cxx_static_destructor_list = 0;
  cxx_deferred_virtual_thunks = 0;
  cxx_static_initializers = 0;
  cxx_static_objects = 0;
  cxx_local_static_dtors = 0;
  cxx_referenced_static_functions = 0;
  cxx_virtual_call_classes = 0;
  cxx_inline_owner_records = 0;
  cxx_inline_fragments = 0;
  cxx_inline_scope_markers = 0;
  cxx_default_argument_fragments = 0;
  cxx_default_argument_scope_markers = 0;
  cxx_virtual_cast_thunk_groups = 0;
  cxx_virtual_call_symbols = 0;
  cxx_anonymous_member_paths = 0;
  cxx_default_function_derivations = nullptr;
  cxx_pending_names = 0;
  cxx_init_member_pointer_types();
  cxx_declare_builtin_operator_new();
}
