#include "compiler_abi.h"
#include "instruction_rules.h"
#include "expression_splitting.h"

extern char float_rules_flag;

int float_classes_allowed(int left_type_class, int right_type_class)
{
  return float_rules_flag || (left_type_class != M68K_TYPE_CLASS_SINGLE_FLOAT &&
                             left_type_class != M68K_TYPE_CLASS_WIDE_FLOAT &&
                             right_type_class != M68K_TYPE_CLASS_SINGLE_FLOAT &&
                             right_type_class != M68K_TYPE_CLASS_WIDE_FLOAT);
}
