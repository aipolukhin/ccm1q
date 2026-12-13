#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern char __cdecl alias_access_kind(int, SdsTypeHeader *type_header);
extern int __cdecl base_type_is_array(unsigned char *);
extern SdsSourceScopeOwner *__cdecl ccm_get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
extern void __cdecl set_owner_access(int, char, unsigned int *, SdsExpression *expression, unsigned int *);
extern unsigned int operand_cost_by_class[42];
extern int __cdecl is_variable_address(int, unsigned int *);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl class_size_bytes(unsigned int type_class);
extern int __cdecl leaf_operand_class(SdsExpression *node, void **payload_output);
extern int __cdecl is_opc(int);
extern int __cdecl operand_cost(SdsExpression *node, void **payload_output, SdsCostPair *cost_output);
extern int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern int unary_primary_cost_increment;
extern int unary_secondary_cost_increment;
unsigned int __cdecl object_owner(SdsExpression *node);

unsigned int __cdecl object_owner(SdsExpression *node)
{
  unsigned int payload_type_class;
  int right_small;
  int left_small;
  SdsCostPair coefficients;
  int right_weight;
  int left_weight;
  int right_class;
  int left_class;
  SdsCostPair cost_output;
  signed char leaf_flags[4];
  SdsExpression *expression;
  signed char flags[4];
  unsigned int node_owner;
  void *source_record;
  signed char access_kind;
  void *payload_output;
  int opcode;
  unsigned int value_or_left;
  int entry_size;

  if ( !node )
    return 0;
  node_owner = node->rewrite_owner;
  opcode = (char)node->opcode;
  if ( node->opcode == EXPR_VARIABLE
    || is_variable_address((int)node, &payload_output)
    && ((payload_type_class = backend_type_class((SdsTypeHeader *)payload_output + 3),
         entry_size = class_size_bytes(payload_type_class),
         value_or_left = node->value_or_left,
         *(unsigned char *)(value_or_left + 10) != 8)
     || (*(unsigned short *)(value_or_left + 8) & 8) != 0
     || (signed int)*(unsigned int *)(value_or_left + 28) >= (signed int)entry_size
      ? (left_small = 0)
      : (left_small = 1),
        left_small
     || ((value_or_left = node->high_word_or_right, *(unsigned char *)(value_or_left + 10) != 8)
      || (*(unsigned short *)(value_or_left + 8) & 8) != 0
      || (signed int)*(unsigned int *)(value_or_left + 28) >= (signed int)entry_size
       ? (right_small = 0)
       : (right_small = 1),
         right_small)) )
  {
    if ( node->opcode == EXPR_VARIABLE )
    {
      payload_output = (void *)node->value_or_left;
      expression = node;
    }
    else if ( *(unsigned char *)(node->high_word_or_right + 10) == 9 )
    {
      expression = (SdsExpression *)node->high_word_or_right;
    }
    else
    {
      expression = (SdsExpression *)node->value_or_left;
    }
    *((unsigned int *)payload_output + 2) |= 0x800000u;
    if ( base_type_is_array((unsigned char *)payload_output + 24) )
    {
      flags[0] = 32;
      access_kind = 19;
    }
    else
    {
      flags[0] = 4;
      access_kind = alias_access_kind((int)payload_output, (SdsTypeHeader *)payload_output + 3);
    }
    if ( !node_owner )
    {
      node_owner = (unsigned int)ccm_get_expression_owner(expression, flags[0], payload_output);
      node->rewrite_owner = node_owner;
    }
record_owner_access:
    set_owner_access(node_owner, access_kind, &operand_cost_by_class[2 * access_kind], 0, 0);
    return node_owner;
  }
  if ( compiler_options.promote_expressions_to_registers )
  {
    access_kind = leaf_operand_class(node, &payload_output);
    if ( access_kind != -2 && access_kind != -1 )
    {
      if ( access_kind != 19 || compiler_options.allocate_registers_by_frequency )
        leaf_flags[0] = 0;
      else
        leaf_flags[0] = 32;
      if ( !node_owner )
      {
        node_owner = (unsigned int)ccm_get_expression_owner(node, leaf_flags[0], payload_output);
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
        set_owner_access(node_owner, 16, &coefficients, 0, 0);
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
        set_owner_access(node_owner, 18, &coefficients, (SdsExpression *)node->high_word_or_right, &cost_output);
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
      set_owner_access(node_owner, 18, &cost_output, (SdsExpression *)node->value_or_left, &coefficients);
    }
  }
  return node_owner;
}
