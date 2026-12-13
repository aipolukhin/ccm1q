/* Finds and checks the class operator new, or uses the global allocation function. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_operator_new_2[];
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsClassLookupState name_lookup_cache;
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern SdsExpression *__cdecl cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
extern SdsSymbol *diagnostic_function_symbol;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
extern int __cdecl ccm_find_internal_symbol(char);
extern int __cdecl ccm_template_error(char *Source);
extern char str_newcall[];
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
SdsExpression *__cdecl cxx_call_operator_new(SdsExpression *argument_tree, SdsSymbol *class_record);

SdsExpression *__cdecl cxx_call_operator_new(SdsExpression *argument_tree, SdsSymbol *class_record)
{
  int member_in_class;
  SdsTypeHeader *path_out;
  int access_out[2];
  SdsTypeHeader operator_type;
  SdsExpression *callee_node;
  SdsSymbol *member_out;
  SdsExpression *class_arguments;
  SdsExpression *global_arguments;

  lib_strcpy(&identifier_text, str_operator_new_2);
  if ( class_record
    && (member_in_class = cxx_find_member_in_class(class_record, &member_out, &path_out, access_out, 0),
        access_out[1] = member_in_class,
        member_in_class >= 0) )
  {
    if ( member_in_class > 0 )
      cxx_report_ambiguous_lookup((int)class_record, (int)path_out, 0);
    cxx_check_member_access(member_out, 0, class_record, path_out, access_out[0], 0, 0);
    copy_words8(&operator_type, &member_out->type_header.kind_qualifiers);
    callee_node = make_symbol_value((SdsDerivationEntry *)member_out, &operator_type, 0);
    if ( path_out )
      class_record = (SdsSymbol *)ccm_function_descriptor(path_out + 3);
    name_lookup_cache.depth = 0;
    cxx_push_class_scope(&name_lookup_cache, class_record);
    class_arguments = (SdsExpression *)cxx_resolve_member_call(&member_out, &callee_node->type_header, argument_tree, 0, 0, 0);
    diagnostic_function_symbol = member_out;
    return bcall(class_arguments, callee_node);
  }
  else
  {
    member_out = (SdsSymbol *)ccm_find_internal_symbol(0);
    if ( !member_out )
      ccm_template_error(str_newcall);
    copy_words8(&operator_type, &member_out->type_header.kind_qualifiers);
    callee_node = make_symbol_value((SdsDerivationEntry *)member_out, &operator_type, 0);
    global_arguments = (SdsExpression *)cxx_resolve_member_call(&member_out, &callee_node->type_header, argument_tree, 0, 0, 0);
    diagnostic_function_symbol = member_out;
    return bcall(global_arguments, callee_node);
  }
}
