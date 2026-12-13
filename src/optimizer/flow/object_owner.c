#include "compiler_abi.h"
#include "options_file.h"
#include "expression_operands.h"
#include "object_uses.h"
#include "symbol_kinds.h"

char alias_access_kind(int, SdsTypeHeader *type_header);
int base_type_is_array(unsigned char *);
SdsSourceScopeOwner *ccm_get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
int backend_type_class(SdsTypeHeader *type_header);
int class_size_bytes(unsigned int type_class);
int leaf_operand_class(SdsExpression *node, void **payload_output);
int is_opc(int);
int operand_cost(SdsExpression *node, void **payload_output, SdsCostPair *cost_output);
int weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern int unary_primary_cost_increment;
extern int unary_secondary_cost_increment;
unsigned int object_owner(SdsExpression *node)
{
  SdsCostPair coefficients;
  int right_weight;
  int left_weight;
  int right_class;
  int left_class;
  SdsCostPair cost_output;
  signed char leaf_flags;
  SdsExpression *expression;
  signed char flags;
  unsigned int node_owner;
  void *source_record;
  signed char access_kind;
  void *payload_output;
  int opcode;

  if ( !node )
    return 0;
  node_owner = node->rewrite_owner;
  opcode = (char)node->opcode;
  SdsSymbol *symbol;
  int variable_address = node->opcode == EXPR_VARIABLE;
  if ( !variable_address && is_variable_address(node, &symbol) )
  {
    int width = class_size_bytes(backend_type_class(&symbol->type_header));
    const SdsExpression *left = (const SdsExpression *)node->value_or_left;
    const SdsExpression *right = (const SdsExpression *)node->high_word_or_right;
    variable_address = (expression_is_literal(left) && (int)left->value_or_left < width)
                       || (expression_is_literal(right) && (int)right->value_or_left < width);
  }
  if ( variable_address )
  {
    if ( node->opcode == EXPR_VARIABLE )
    {
      symbol = (SdsSymbol *)node->value_or_left;
      expression = node;
    }
    else
    {
      SdsExpression *right = (SdsExpression *)node->high_word_or_right;
      expression = right->opcode == EXPR_VARIABLE ? right : (SdsExpression *)node->value_or_left;
    }
    payload_output = symbol;
    symbol->flags |= SDS_SYMBOL_ANALYZED_OPERAND;
    if ( base_type_is_array((unsigned char *)&symbol->type_header) )
    {
      flags = 32;
      access_kind = SDS_ACCESS_COST_ARRAY_ADDRESS;
    }
    else
    {
      flags = 4;
      access_kind = alias_access_kind((int)symbol, &symbol->type_header);
    }
    if ( !node_owner )
    {
      node_owner = (unsigned int)ccm_get_expression_owner(expression, flags, payload_output);
      node->rewrite_owner = node_owner;
    }
record_owner_access:
    set_owner_access((SdsSourceScopeOwner *)node_owner, access_kind, &operand_cost_by_class[access_kind], 0, 0);
    return node_owner;
  }
  if ( compiler_options.promote_expressions_to_registers )
  {
    access_kind = leaf_operand_class(node, &payload_output);
    if ( access_kind != -2 && access_kind != -1 )
    {
      if ( access_kind != SDS_ACCESS_COST_ARRAY_ADDRESS || compiler_options.allocate_registers_by_frequency )
        leaf_flags = 0;
      else
        leaf_flags = 32;
      if ( !node_owner )
      {
        node_owner = (unsigned int)ccm_get_expression_owner(node, leaf_flags, payload_output);
        node->rewrite_owner = node_owner;
      }
      goto record_owner_access;
    }
  }
  if ( !compiler_options.promote_expressions_to_registers || !is_opc((int)node) )
    return 0;
  left_class = operand_cost((SdsExpression *)node->value_or_left, &payload_output, &coefficients);
  left_weight = weighted_cost(0, &coefficients);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 )
  {
    right_class = -1;
    right_weight = 0;
    cost_output.first = 0;
    cost_output.second = 0;
  }
  else
  {
    right_class = operand_cost((SdsExpression *)node->high_word_or_right, &source_record, &cost_output);
    right_weight = weighted_cost(0, &cost_output);
  }
  if ( left_class != -2 && right_class != -2 )
  {
    if ( right_weight >= left_weight )
    {
      if ( right_weight <= left_weight )
      {
        if ( !node_owner )
        {
          node_owner = (unsigned int)ccm_get_expression_owner(node, 0, payload_output);
          node->rewrite_owner = node_owner;
        }
        coefficients.first += cost_output.first;
        coefficients.second += cost_output.second;
        if ( !weighted_cost(0, &coefficients) )
        {
          coefficients.first = 1;
          coefficients.second = 1;
        }
        set_owner_access((SdsSourceScopeOwner *)node_owner, SDS_ACCESS_COST_COMPUTED, &coefficients, 0, 0);
      }
      else
      {
        if ( !node_owner )
        {
          node_owner = (unsigned int)ccm_get_expression_owner(node, 0, source_record);
          node->rewrite_owner = node_owner;
        }
        coefficients.first += unary_primary_cost_increment + cost_output.first;
        coefficients.second += unary_secondary_cost_increment + cost_output.second;
        set_owner_access((SdsSourceScopeOwner *)node_owner, SDS_ACCESS_COST_PARENT, &coefficients, (SdsExpression *)node->high_word_or_right, &cost_output);
      }
    }
    else
    {
      if ( !node_owner )
      {
        node_owner = (unsigned int)ccm_get_expression_owner(node, 0, payload_output);
        node->rewrite_owner = node_owner;
      }
      cost_output.first += unary_primary_cost_increment + coefficients.first;
      cost_output.second += unary_secondary_cost_increment + coefficients.second;
      set_owner_access((SdsSourceScopeOwner *)node_owner, SDS_ACCESS_COST_PARENT, &cost_output, (SdsExpression *)node->value_or_left, &coefficients);
    }
  }
  return node_owner;
}
