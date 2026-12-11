/* 004606e0 cxx_call_operator_new (READ: IDA. Finds and checks the class operator new, or uses the global allocation function.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_operator_new_004a8520[] __asm__("s_operator_new_004a8520");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call(SdsNominalRecordCandidate **, SdsTypeHeaderCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_00415752");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_newcall[] __asm__("s_newcall_004a8678");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
SdsNodeCandidate *__cdecl cxx_call_operator_new(SdsNodeCandidate *argument_tree, SdsNominalRecordCandidate *class_record) __asm__("FUN_004606e0");

SdsNodeCandidate *__cdecl cxx_call_operator_new(SdsNodeCandidate *argument_tree, SdsNominalRecordCandidate *class_record)
{
  int member_in_class;
  SdsTypeHeaderCandidate *path_out;
  int access_out[2];
  SdsTypeHeaderCandidate operator_type;
  SdsNodeCandidate *callee_node;
  SdsNominalRecordCandidate *member_out;
  SdsNodeCandidate *class_arguments;
  SdsNodeCandidate *global_arguments;

  lib_strcpy(&identifier_text, str_operator_new_004a8520);
  if ( class_record
    && (member_in_class = cxx_find_member_in_class(class_record, &member_out, &path_out, access_out, 0),
        access_out[1] = member_in_class,
        member_in_class >= 0) )
  {
    if ( member_in_class > 0 )
      cxx_report_ambiguous_lookup((int)class_record, (int)path_out, 0);
    cxx_check_member_access(member_out, 0, class_record, path_out, access_out[0], nullptr, 0);
    copy_words8(&operator_type, &member_out->type_header_18.kind_qualifiers);
    callee_node = make_symbol_value((SdsDerivationEntryCandidate *)member_out, &operator_type, 0);
    if ( path_out )
      class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(path_out + 3);
    name_lookup_cache.depth = 0;
    cxx_push_class_scope(&name_lookup_cache, class_record);
    class_arguments = (SdsNodeCandidate *)cxx_resolve_member_call(&member_out, &callee_node->type_header, argument_tree, 0, 0, 0);
    diagnostic_function_symbol = member_out;
    return bcall(class_arguments, callee_node);
  }
  else
  {
    member_out = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
    if ( !member_out )
      ccm_template_error(str_newcall);
    copy_words8(&operator_type, &member_out->type_header_18.kind_qualifiers);
    callee_node = make_symbol_value((SdsDerivationEntryCandidate *)member_out, &operator_type, 0);
    global_arguments = (SdsNodeCandidate *)cxx_resolve_member_call(&member_out, &callee_node->type_header, argument_tree, 0, 0, 0);
    diagnostic_function_symbol = member_out;
    return bcall(global_arguments, callee_node);
  }
}
