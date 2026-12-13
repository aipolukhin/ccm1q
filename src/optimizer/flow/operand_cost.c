#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl leaf_operand_class(SdsExpression *node, void **payload_output);
extern int unary_primary_cost_increment;
extern int unary_secondary_cost_increment;
extern int __cdecl is_opc(int);
extern unsigned int operand_cost_by_class[42];
int __cdecl operand_cost(SdsExpression *node, void **payload_output, SdsCostPair *cost_output);

int __cdecl operand_cost(SdsExpression *node, void **payload_output, SdsCostPair *cost_output)
{
  int *table_pair;
  int table_first;
  int table_second;
  int second;
  int right_class;
  SdsCostPair right_cost;
  SdsCostPair left_cost;
  int leaf_class;

  leaf_class = leaf_operand_class(node, payload_output);
  if ( leaf_class == -2 )
  {
    if ( is_opc((int)node) )
    {
      leaf_class = operand_cost((SdsExpression *)node->value_or_left, payload_output, &left_cost);
      if ( leaf_class == -2 )
        return -2;
      left_cost.first += unary_primary_cost_increment;
      left_cost.second += unary_secondary_cost_increment;
      if ( (backend_opcode_class_flags[(char)node->opcode] & EXPR_CLASS_UNARY) == 0 )
      {
        if ( payload_output && *payload_output )
          right_class = operand_cost((SdsExpression *)node->high_word_or_right, 0, &right_cost);
        else
          right_class = operand_cost((SdsExpression *)node->high_word_or_right, payload_output, &right_cost);
        if ( right_class == -2 )
          return -2;
        left_cost.first += right_cost.first;
        left_cost.second += right_cost.second;
      }
      second = left_cost.second;
      cost_output->first = left_cost.first;
      cost_output->second = second;
      return 16;
    }
    else
    {
      return -2;
    }
  }
  else
  {
    if ( leaf_class == -1 )
    {
      cost_output->first = 0;
      cost_output->second = 0;
    }
    else
    {
      table_pair = &operand_cost_by_class[2 * leaf_class];
      table_first = *table_pair;
      table_second = table_pair[1];
      cost_output->first = table_first;
      cost_output->second = table_second;
    }
    return leaf_class;
  }
}
