#include "compiler_abi.h"
#include "compiler_operators.h"
#include "register_reuse.h"

int poll_break(void);
extern int poll_break_counter;
int header_is_pointer(SdsTypeHeader *type_header);
int ispvol(int type_header_address);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);

int reads_volatile(SdsExpression *tree)
{
  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( !tree )
    return 0;

  unsigned char opcode = tree->opcode;
  if ( opcode == EXPR_INDIRECTION )
  {
    const SdsExpression *address = (const SdsExpression *)tree->value_or_left;
    SdsTypeHeader pointed_type = address->type_header;
    if ( header_is_pointer(&pointed_type) ? ispvol((int)&pointed_type)
      : ccm_qualifier_test(&tree->type_header, CCM1Q_TYPE_VOLATILE, 2) )
      return 1;
  }

  unsigned int opcode_class = backend_opcode_class_flags[opcode];
  if ( opcode_class & EXPR_CLASS_LEAF )
    return ccm_qualifier_test(&tree->type_header, CCM1Q_TYPE_VOLATILE, 2);
  if ( reads_volatile((SdsExpression *)tree->value_or_left) )
    return 1;
  if ( !(opcode_class & EXPR_CLASS_UNARY) && reads_volatile((SdsExpression *)tree->high_word_or_right) )
    return 1;
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    return reads_volatile((SdsExpression *)tree->flags_or_third);
  return ccm_qualifier_test(&tree->type_header, CCM1Q_TYPE_VOLATILE, 2);
}
