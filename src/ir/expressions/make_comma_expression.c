/* Build the comma expression and preserve pending effects from both operands. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *decay_operand(unsigned char *);
extern int effects_of(int);
extern int copy_words8(unsigned int *, unsigned int *);
extern int make_node(char, int, int, int);
int make_comma_expression(int comma_opcode, unsigned char *left_operand, unsigned char *right_operand)
{
  int comma_node;
  int left_pending;
  int right_pending;
  unsigned int right_type[2];
  unsigned char *decayed_left;
  unsigned int *decayed_right;

  decayed_left = decay_operand(left_operand);
  decayed_right = decay_operand(right_operand);
  if ( comma_opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    right_pending = 0;
  }
  else
  {
    decayed_left = (unsigned char *)effects_of((int)decayed_left);
    if ( !decayed_left )
      return (int)decayed_right;
    left_pending = *((unsigned int *)decayed_left + 4);
    if ( left_pending )
    {
      *((unsigned int *)decayed_left + 4) = 0;
      decayed_left = (unsigned char *)make_comma_expression(EXPR_COMMA, decayed_left, left_pending);
    }
    right_pending = decayed_right[4];
    decayed_right[4] = 0;
  }
  copy_words8(right_type, decayed_right);
  comma_node = make_node(comma_opcode, (int)decayed_left, (int)decayed_right, (int)right_type);
  *(unsigned int *)(comma_node + 16) = right_pending;
  return comma_node;
}
