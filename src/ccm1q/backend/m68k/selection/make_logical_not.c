#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl cxx_lower_member_pointer_condition(SdsExpression **);
extern int __cdecl derivation_has_kind16(int);
extern unsigned int __cdecl make_unary_node(char, unsigned char *, void *);
extern unsigned int int_type_header[2];
extern unsigned int __cdecl constant_is_nonzero(unsigned char *);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_test_non_scalar_type[];
extern int __cdecl make_int_constant(int);
extern unsigned int __cdecl header_is_scalar(unsigned char *);
int __cdecl make_logical_not(unsigned char *operand);

int __cdecl make_logical_not(unsigned char *operand)
{
  int constant_nonzero;
  unsigned int *negated_comma_right;
  int negated_false_arm;
  unsigned int *negated_true_arm;
  int decayed_node;
  unsigned char *folded_constant;
  unsigned int *conditional_node;

  operand = decay_operand(operand);
  decayed_node = (int)operand;
  if ( header_is_scalar(operand) )
  {
    if ( *(unsigned char *)(decayed_node + 10) != 8 || (*(unsigned short *)(decayed_node + 8) & 8) != 0 )
    {
      switch ( *(unsigned char *)(decayed_node + 10) )
      {
        case 0x12:
          *((unsigned int *)operand + 9) ^= 1u;
          break;
        case 0x31:
          negated_comma_right = (unsigned int *)make_logical_not(*(unsigned int *)(decayed_node + 32));
          *((unsigned int *)operand + 8) = negated_comma_right;
          copy_words8(operand, negated_comma_right);
          break;
        case 0x60:
        case 0x61:
          negated_true_arm = (unsigned int *)make_logical_not(*((unsigned int *)operand + 8));
          negated_false_arm = make_logical_not(*((unsigned int *)operand + 9));
          conditional_node = operand;
          *((unsigned int *)operand + 8) = negated_true_arm;
          conditional_node[9] = negated_false_arm;
          copy_words8(conditional_node, negated_true_arm);
          break;
        default:
          if ( derivation_has_kind16(decayed_node) )
            cxx_lower_member_pointer_condition((SdsExpression **)&operand);
          operand = (unsigned char *)make_unary_node(EXPR_LOGICAL_NOT, operand, &int_type_header);
          *((unsigned int *)operand + 9) = 1;
          break;
      }
    }
    else
    {
      constant_nonzero = constant_is_nonzero(operand);
      folded_constant = operand;
      *operand = 4;
      folded_constant[1] = 0;
      if ( constant_nonzero )
        *((unsigned int *)folded_constant + 7) = 0;
      else
        *((unsigned int *)folded_constant + 7) = 1;
    }
    return (int)operand;
  }
  else
  {
    ccm_raw_template_message(str_cannot_test_non_scalar_type);
    return make_int_constant(0);
  }
}
