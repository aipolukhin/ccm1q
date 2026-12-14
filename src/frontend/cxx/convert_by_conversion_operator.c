#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
#include "record_copy.h"

char *cxx_class_name_text(SdsSymbol *);
extern char str_ambiguous_conversions_from_class[];
char *lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_docnvop[];
SdsExpression *cxx_member_address(SdsExpression *);
SdsExpression *cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
SdsExpression *bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
void cxx_after_call(SdsExpression **);
int convert_by_conversion_operator(SdsSymbol *class_record, SdsConversionRanker rank,
                                   SdsExpression **node_slot, unsigned char *reference_flag)
{
  const char *class_name;
  SdsExpression *object_value;
  int visited_count;
  SdsSymbol *base_path;
  int access_flags;
  SdsExpression *argument_tree;
  int overload_rank;
  SdsSymbol *visited[CXX_VISITED_BASE_LIMIT];
  SdsExpression *object_node;
  SdsTypeHeader operator_type;
  int operator_ambiguous;
  SdsExpression *callee_node;
  SdsSymbol *operator_record;

  visited_count = 0;
  operator_record = find_conversion_operator(class_record, rank, &operator_ambiguous, visited, &visited_count);
  if ( !operator_record )
    return 0;
  if ( node_slot )
  {
    if ( operator_ambiguous )
    {
      class_name = cxx_class_name_text(class_record);
      report_error_with_text(str_ambiguous_conversions_from_class, class_name);
    }
    lib_strcpy(&identifier_text, operator_record->name);
    overload_rank = cxx_find_member_in_class(class_record, &operator_record, &base_path, &access_flags, 0);
    if ( !operator_ambiguous && overload_rank > 0 )
      cxx_report_ambiguous_lookup(class_record, 0);
    if ( !operator_record )
      report_internal_error(str_docnvop);
    if ( reference_flag && *reference_flag )
    {
      object_value = make_indirection(*node_slot);
      object_node = make_address_of_function(object_value);
      *reference_flag = 0;
    }
    else
    {
      object_node = cxx_member_address(*node_slot);
    }
    cxx_check_member_access(operator_record, 0, class_record, base_path, access_flags, 0, 0);
    copy_type_header(&operator_type, &operator_record->type_header);
    callee_node = make_symbol_value(operator_record, &operator_type, 0);
    argument_tree = (SdsExpression *)cxx_resolve_member_call(&operator_record, &callee_node->type_header, 0, object_node, base_path, 0);
    diagnostic_function_symbol = operator_record;
    *node_slot = bcall(argument_tree, callee_node);
    cxx_after_call(node_slot);
  }
  return 1;
}
