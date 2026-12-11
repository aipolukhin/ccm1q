/* 00475e0f. Weigh expressions that can be shared within the current block. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionOccurrence *__cdecl note_subexpression(SdsNodeCandidate *expression, int weight) __asm__("FUN_0047612e");
extern int __cdecl scan_exp(SdsNodeCandidate *expression) __asm__("FUN_00475e0f");

extern int __cdecl ispvol(int type_header_address) __asm__("FUN_00485f64");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_scan_exp[] __asm__("s_scan_exp_004ae174");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");

int __cdecl scan_exp(SdsNodeCandidate *expression)
{
  if (!expression)
    return 0;

  int opcode = (signed char)expression->opcode;
  int flags = backend_opcode_class_flags[opcode];
  int left_weight = 0;
  int right_weight = 0;

  if (flags & 0x10)
  {
    switch (expression->opcode)
    {
      case 9:
        if (((SdsNominalRecordCandidate *)expression->value_or_left_1c)->flags_08 & 0x400)
          left_weight = -1;
        break;
      case 10:
      case 12:
      case 13:
        left_weight = -1;
        break;
    }
  }
  else if (flags & 0x20)
  {
    SdsNodeCandidate *operand = (SdsNodeCandidate *)expression->value_or_left_1c;
    left_weight = opcode == 19 && ispvol((int)operand) ? -1 : scan_exp(operand);
    if (opcode == 19 && left_weight == 3 && operand->opcode == 72)
    {
      SdsNodeCandidate *offset = (SdsNodeCandidate *)operand->value_or_left_1c;
      SdsNodeCandidate *variable = (SdsNodeCandidate *)operand->value_hi_or_right_20;
      if (offset->opcode != 8)
      {
        variable = offset;
        offset = (SdsNodeCandidate *)operand->value_hi_or_right_20;
      }
      if (offset->opcode == 8 && variable->opcode == 9)
      {
        SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)variable->value_or_left_1c;
        int symbol_type_class = backend_type_class(&symbol->type_header_18);
        if (symbol_type_class != backend_type_class(&expression->type_header))
          left_weight = 1;
      }
    }
  }
  else if (flags & 0x40)
  {
    right_weight = scan_exp((SdsNodeCandidate *)expression->value_hi_or_right_20);
    SdsNodeCandidate *left = (SdsNodeCandidate *)expression->value_or_left_1c;
    if (flags & 0x84)
    {
      if (left->opcode == 19)
        scan_exp((SdsNodeCandidate *)left->value_or_left_1c);
      left_weight = -1;
    }
    else
    {
      left_weight = scan_exp(left);
    }
  }
  else if (opcode == 96 || opcode == 97)
  {
    left_weight = -1;
  }
  else
  {
    ccm_template_error(str_scan_exp);
    __builtin_unreachable();
  }

  if (left_weight == -1 || right_weight == -1 ||
      ccm_qualifier_test(&expression->type_header, 0x80u, 2u) ||
      header_is_function(&expression->type_header) ||
      (backend_opcode_class_flags[opcode] & 2) || opcode == 33 || opcode == 50)
    return -1;

  int expression_weight = (int)((unsigned int)right_weight + (unsigned int)left_weight + 1u);
  if (expression_weight > 3)
    note_subexpression(expression, expression_weight);
  return expression_weight;
}
