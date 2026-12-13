#include "compiler_abi.h"
extern unsigned int __cdecl find_conversion_operator(int, int, int *, unsigned char *, int *);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_ambiguous_conversions_from_class[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern int __cdecl cxx_find_member_in_class(SdsSymbol *, SdsSymbol **, SdsTypeHeader **, int *, char);
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_docnvop[];
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
extern int diagnostic_function_symbol;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
extern void __cdecl cxx_after_call(SdsExpression **);
int __cdecl convert_by_conversion_operator(int class_record, int rank_callback, SdsExpression **node_slot, unsigned char *reference_flag);

int __cdecl convert_by_conversion_operator(int class_record, int rank_callback, SdsExpression **node_slot, unsigned char *reference_flag)
{
  int class_name;
  SdsExpression *object_value;
  int ambiguous;
  int access_level;
  int access_flags;
  SdsExpression *argument_tree;
  int overload_rank;
  unsigned char candidate_text[256];
  SdsExpression *object_node;
  SdsTypeHeader operator_type;
  int operator_ambiguous;
  SdsExpression *callee_node;
  SdsDerivationEntry *operator_record;

  ambiguous = 0;
  operator_record = (SdsDerivationEntry *)find_conversion_operator(class_record, rank_callback, &operator_ambiguous, candidate_text, &ambiguous);
  if ( !operator_record )
    return 0;
  if ( node_slot )
  {
    if ( operator_ambiguous )
    {
      class_name = (int)cxx_class_name_text((SdsSymbol *)class_record);
      report_error_with_text(str_ambiguous_conversions_from_class, class_name);
    }
    lib_strcpy(&identifier_text, (const char *)&operator_record[6]);
    overload_rank = cxx_find_member_in_class((SdsSymbol *)class_record, (SdsSymbol **)&operator_record, (SdsTypeHeader **)&access_level, &access_flags, 0);
    if ( !operator_ambiguous && overload_rank > 0 )
      cxx_report_ambiguous_lookup(class_record, access_level, 0);
    if ( !operator_record )
      ccm_template_error(str_docnvop);
    if ( reference_flag && *reference_flag )
    {
      object_value = make_indirection(*node_slot);
      object_node = make_address_of_function((int)object_value);
      *reference_flag = 0;
    }
    else
    {
      object_node = (SdsExpression *)cxx_member_address((SdsExpression *)&(*node_slot)->type_header);
    }
    cxx_check_member_access((SdsSymbol *)operator_record, 0, (SdsSymbol *)class_record, (SdsTypeHeader *)access_level, access_flags, 0, 0);
    copy_words8(&operator_type, &operator_record[3].kind_or_flags);
    callee_node = make_symbol_value(operator_record, &operator_type, 0);
    argument_tree = (SdsExpression *)cxx_resolve_member_call((SdsSymbol **)&operator_record, &callee_node->type_header, 0, object_node, (SdsSymbol *)access_level, 0);
    diagnostic_function_symbol = (int)operator_record;
    *node_slot = bcall(argument_tree, callee_node);
    cxx_after_call(node_slot);
  }
  return 1;
}
