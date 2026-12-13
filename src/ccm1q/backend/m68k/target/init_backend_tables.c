#include "compiler_abi.h"
#include "options_file.h"
#include "driver_regions.h"
#include "instruction_rules.h"
extern int init_opcode_classes();
extern int init_integer_kinds(void);
extern char backend_normalized_opcodes[EXPRESSION_OPCODE_COUNT];
extern short ccm_type_widths[CCM1Q_TYPE_KIND_COUNT];
extern short char_type_width;
extern short short_type_width;
extern short int_type_width;
extern short long_type_width;
extern short float_type_width;
extern short double_type_width;
extern short long_double_type_width;
extern short data_pointer_width;
extern short function_pointer_width;
extern short object_size_type_width;
extern short far_call_mode;
extern SdsTypeHeader *sizeof_result_type;
extern char unsigned_long_type_header;
extern SdsTypeHeader *pointer_difference_type;
extern unsigned int long_type_header[2];
extern char unsigned_int_type_header;
extern unsigned int int_type_header[2];
extern int size_type;
extern SdsTypeHeader *__cdecl integer_type_of_size(int object_size, int signed_requested);
extern char size_type_signed;
extern char byte_order_flag;
extern int byte_order_word;
extern int init_target_description();
extern int __cdecl set_rule_mode(int);
extern int char_kind_code;
extern int __cdecl report_fatal_error(char *Source);
extern char str_invalid_global_register_request[];
extern int reserved_registers;
extern unsigned int scratch_registers;
extern int reserved_register_mask;
extern unsigned int shift_count_type_class;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsTypeHeader shift_count_type;
extern SdsTypeHeader signed_char_type_header;
extern unsigned int char_type_class;
unsigned int init_backend_tables();

unsigned int init_backend_tables()
{
  unsigned int result;
  int opcode_slot;

  copy_section_names(saved_section_names, section_names);
  init_opcode_classes();
  init_integer_kinds();
  for ( opcode_slot = 0; opcode_slot < EXPRESSION_OPCODE_COUNT; ++opcode_slot )
    backend_normalized_opcodes[opcode_slot] = 0;
  backend_normalized_opcodes[EXPR_NEGATE] = EXPR_NEGATE_IN_PLACE;
  backend_normalized_opcodes[EXPR_COMPLEMENT] = EXPR_COMPLEMENT_IN_PLACE;
  backend_normalized_opcodes[EXPR_BIT_FIELD_EXTRACT] = EXPR_BIT_FIELD_TEST;
  backend_normalized_opcodes[EXPR_CONVERT] = EXPR_EXTEND_IN_PLACE;
  backend_normalized_opcodes[EXPR_ADD] = EXPR_ADD_ASSIGN;
  backend_normalized_opcodes[EXPR_SUBTRACT] = EXPR_SUBTRACT_ASSIGN;
  backend_normalized_opcodes[EXPR_MULTIPLY] = EXPR_MULTIPLY_ASSIGN;
  backend_normalized_opcodes[EXPR_MULTIPLY_BYTES] = EXPR_MULTIPLY_ASSIGN;
  backend_normalized_opcodes[EXPR_MULTIPLY_WORDS] = EXPR_MULTIPLY_ASSIGN;
  backend_normalized_opcodes[EXPR_DIVIDE] = EXPR_DIVIDE_ASSIGN;
  backend_normalized_opcodes[EXPR_REMAINDER] = EXPR_REMAINDER_ASSIGN;
  backend_normalized_opcodes[EXPR_BITWISE_OR] = EXPR_OR_ASSIGN;
  backend_normalized_opcodes[EXPR_BITWISE_XOR] = EXPR_XOR_ASSIGN;
  backend_normalized_opcodes[EXPR_BITWISE_AND] = EXPR_AND_ASSIGN;
  backend_normalized_opcodes[EXPR_SHIFT_LEFT] = EXPR_SHIFT_LEFT_ASSIGN;
  backend_normalized_opcodes[EXPR_SHIFT_RIGHT] = EXPR_SHIFT_RIGHT_ASSIGN;
  init_parent_rule_tables();
  ccm_type_widths[CCM1Q_TYPE_KIND_VOID] = 0;
  char_type_width = compiler_options.char_width;
  short_type_width = compiler_options.short_width;
  int_type_width = compiler_options.int_width;
  long_type_width = compiler_options.long_width;
  float_type_width = compiler_options.float_width;
  double_type_width = compiler_options.double_width;
  long_double_type_width = compiler_options.long_double_width;
  ccm_type_widths[CCM1Q_TYPE_KIND_ENUM] = -1;
  ccm_type_widths[CCM1Q_TYPE_KIND_STRUCT] = -1;
  ccm_type_widths[CCM1Q_TYPE_KIND_UNION] = -1;
  ccm_type_widths[CCM1Q_TYPE_KIND_BIT_FIELD] = -1;
  ccm_type_widths[CCM1Q_TYPE_KIND_ALTERNATE_CHAR] = compiler_options.char_width;
  data_pointer_width = compiler_options.data_pointer_width;
  function_pointer_width = compiler_options.function_pointer_width;
  object_size_type_width = compiler_options.object_size_type_width;
  far_call_mode = compiler_options.far_call_mode;
  if ( compiler_options.size_result_width > (int)compiler_options.int_width )
  {
    sizeof_result_type = (SdsTypeHeader *)&unsigned_long_type_header;
    pointer_difference_type = (SdsTypeHeader *)long_type_header;
  }
  else
  {
    sizeof_result_type = (SdsTypeHeader *)&unsigned_int_type_header;
    pointer_difference_type = (SdsTypeHeader *)int_type_header;
  }
  size_type = (int)integer_type_of_size(object_size_type_width, size_type_signed);
  byte_order_flag = byte_order_word == 1985229328;
  init_target_description();
  set_rule_mode(compiler_options.initial_instruction_rule_mode);
  if ( compiler_options.plain_char_unsigned )
    char_kind_code ^= CCM1Q_TYPE_UNSIGNED;
  if ( ((reserved_registers | scratch_registers) & reserved_register_mask) != 0 )
    report_fatal_error(str_invalid_global_register_request);
  reserved_registers |= reserved_register_mask;
  shift_count_type_class = backend_type_class(&shift_count_type);
  result = backend_type_class(&signed_char_type_header);
  char_type_class = result;
  return result;
}
