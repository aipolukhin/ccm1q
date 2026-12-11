/* The inst layer's inverses on the real calls: the call records of the 12 C1 TUs
   (make_recorder.py, record_inst1.c).  Each recorded call is run again from its record
   (its value the same); then the inverse of its value must hold the call's inputs
   (found), the inverse of another value must not (mutation), and sampled members of
   the inverse must give the same value again (members).  Mode S: the functions over
   their whole small domains (header classes, type classes, sizes, widths).
   Usage: inverse_test.py test_layer_inst.c Z:options FILE...  |  ... Z:options S */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
#include "records.h"
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int __cdecl ccm_is_address_register_id(int register_id) __asm__("FUN_00471155");
extern int __cdecl ccm_frame_offset_fit_allowed(int operand_mode) __asm__("FUN_00470ccd");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
extern int __cdecl integer_class_of_size(int object_size) __asm__("FUN_00486c62");
extern void *__cdecl integer_type_of_size(int object_size, int signed_requested) __asm__("FUN_00486cdc");
extern int __cdecl unset_or_equal(int left_value, int right_value) __asm__("FUN_004876c8");
extern int __cdecl fits_unsigned(int number, int width) __asm__("FUN_0048f5b0");
extern int __cdecl constant_fits_width(int number, int width) __asm__("FUN_0048f644");
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
extern unsigned int __cdecl descriptor_argument_count(const void *descriptor) __asm__("FUN_004884b0");
extern int __cdecl descriptor_count_applies(unsigned int flags_04) __asm__("FUN_004885c1");
extern int __cdecl nonzero(const unsigned int *words) __asm__("FUN_0048f850");
extern unsigned int __cdecl negate_fp(unsigned int *negated, const unsigned int *operand) __asm__("FUN_0048f954");
extern int __cdecl header_is_void(const unsigned char *header_bytes) __asm__("FUN_00485a2e");
extern int __cdecl header_is_bit_field(const unsigned char *header_bytes) __asm__("FUN_00485acf");
extern int __cdecl ccm_header_is_floating(const unsigned char *header_bytes) __asm__("FUN_00485b0e");
extern int __cdecl ccm_header_is_integer(const void *type_header) __asm__("FUN_00485a6d");
extern void __cdecl ccm_header_base_step(const void *source, void *destination) __asm__("FUN_00486a80");
extern int __cdecl derivation_entry_count(const void *type_header) __asm__("FUN_00487afe");
extern void __cdecl rule_mode_tables_a(int mode) __asm__("FUN_00480f12");
extern void __cdecl rule_mode_tables_b(int mode) __asm__("FUN_00480f40");
extern void __cdecl rule_mode_tables_c(int mode) __asm__("FUN_00481040");
extern void __cdecl rule_mode_tables_d(int mode) __asm__("FUN_00481140");
extern void __cdecl rule_mode_tables_e(int mode) __asm__("FUN_004813d7");
extern void *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
extern void *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_004705b7");
extern void *__cdecl tmpneeds(int selector) __asm__("FUN_00470e45");
extern int __cdecl spill_record_set(InvSpillRecord *record, int before_position, int after_position, int stack_offset, int stack_delta) __asm__("FUN_00481483");
extern InvSpillRecord *__cdecl spill_list_push(InvSpillRecord *record, InvSpillRecord **head) __asm__("FUN_0048151a");
extern InvSpillRecord *__cdecl spill_list_unlink(InvSpillRecord *record, InvSpillRecord **head) __asm__("FUN_00481634");
extern void *__cdecl reuse_entry_free(void *entry) __asm__("FUN_004837c5");
extern void __cdecl release_counted_block(int unused, void *block, int block_size) __asm__("FUN_0048eced");
extern char *__cdecl hex_byte_text(char *text, int number) __asm__("FUN_00471825");
extern int __cdecl print_hex_word(FILE *stream, int number) __asm__("FUN_0048f251");
extern int __cdecl put_number(unsigned int number) __asm__("FUN_004546b6");
extern int __cdecl put_internal_label(unsigned int number) __asm__("FUN_00454c89");
extern int __cdecl put_data_directive(int size_bytes) __asm__("FUN_0043e2d0");
extern void __cdecl emit_branch(int condition, char *label) __asm__("FUN_0041fdbc");
extern void *reuse_free_entries_test __asm__("DAT_004bb8a4");
extern int allocated_bytes_test __asm__("DAT_004bb910");
extern char special_table_mode_test __asm__("DAT_004bcd10");
extern char float_rules_flag_test __asm__("DAT_004ac044");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fseek(FILE *stream, long offset, int whence) __asm__("_fseek");
extern long __cdecl lib_ftell(FILE *stream) __asm__("_ftell");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
int pread(int fd, void *buffer, unsigned int count, long offset);
int snprintf(char *out, unsigned int size, const char *format, ...);
char *getenv(const char *name);
int fflush(void *stream);
extern int __cdecl is_single_bit_in(int candidate, int low_width, int high_width) __asm__("FUN_0040cfb8");
extern unsigned int __cdecl ccm_release_register(int released_register) __asm__("FUN_00421000");
extern int __cdecl ccm_any_register_rule_free(void **records) __asm__("FUN_00421354");
extern int __cdecl ccm_is_temporary_register_node(void *node) __asm__("FUN_0042157d");
extern void __cdecl copy_words48(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291a0");
extern void *__cdecl copy_derivations(void *destination, const void *source, int entry_count) __asm__("FUN_004291b8");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl allocate_rule_register(char type_class, int wanted_register, char *home_name) __asm__("FUN_004340d0");
extern int __cdecl rule_register_supports(int wanted_register, char type_class) __asm__("FUN_0043422a");
extern int __cdecl descriptor_class_code(int descriptor_flags) __asm__("FUN_00434d44");
extern int get_state(void) __asm__("FUN_00439914");
extern int __cdecl is_direct_operand_opcode(int operand_opcode) __asm__("FUN_0044f8a6");
extern int __cdecl jump_pair_first_label(int *jump_pair) __asm__("FUN_004501b6");
extern int __cdecl jump_pair_second_label(int *jump_pair) __asm__("FUN_004501e1");
extern int begin_drop_region(void) __asm__("FUN_00466670");
extern int end_drop_region(void) __asm__("FUN_004666c1");
extern int __cdecl keep_drop_region(int before_position, int after_position) __asm__("FUN_00466712");
extern unsigned int busy_registers_test __asm__("DAT_004bdc48");
extern int registers_taken_test __asm__("DAT_004bdc24");
extern int rule_mode_test __asm__("DAT_004b81c4");
extern int internal_label_counter_test __asm__("DAT_004b70b0");
extern int __cdecl register_class_conversion(int first_type_class, int second_type_class, int ignored_register_id) __asm__("FUN_00470029");
extern int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class) __asm__("FUN_004701fa");
extern int __cdecl unary_float_conversion(int opcode, int type_class) __asm__("FUN_004702cc");
extern void *__cdecl condition_rule_list(int type_class) __asm__("FUN_004704e2");
extern int __cdecl backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output) __asm__("FUN_00470323");
extern int __cdecl chkalias(int first_class, int second_class) __asm__("FUN_00483ea9");
extern int __cdecl identifier_hash(const char *name) __asm__("FUN_0047b5b9");
extern unsigned int alias_class_a_test __asm__("DAT_004bc458");
extern unsigned short significant_name_length_test __asm__("DAT_004a2764");
extern unsigned int alias_class_b_test __asm__("DAT_004bc454");
extern int *__cdecl power_of_two(int number) __asm__("FUN_0048ff80");
extern int __cdecl warning_class_enabled(const unsigned char *message) __asm__("FUN_00493740");
extern int __cdecl ccm_decode_fp(InvRecord16 *record, const unsigned int *words) __asm__("FUN_00494d60");
extern int __cdecl ccm1q_decode_scalar(InvRecord16 *record, const unsigned int *words) __asm__("FUN_00495f50");
extern int __cdecl ccm1q_encode_pair(unsigned int *words, const InvRecord16 *record) __asm__("FUN_00494eb3");
extern unsigned int __cdecl ccm1q_encode_scalar(unsigned int *words, const InvRecord16 *record) __asm__("FUN_00496067");
extern int __cdecl sds_shift(unsigned int *high_part, unsigned int *low_part, int shift_count, int fill) __asm__("FUN_00494950");
extern int __cdecl sds_shift_left(unsigned int *high_word, unsigned int *low_part, int shift_count, unsigned int fill) __asm__("FUN_004949f6");
extern int __cdecl add64(unsigned int *high_part, unsigned int *low_part, unsigned int *addend_high, unsigned int *addend_low) __asm__("FUN_00494aa1");
extern int __cdecl add32_carry(unsigned int *sum, unsigned int *addend) __asm__("FUN_004964cb");
extern int __cdecl multiply32(unsigned int *product_high, unsigned int *product_low, unsigned int *factor, unsigned int *other_factor) __asm__("FUN_0049655a");
extern int __cdecl leading_zero_count(unsigned int scanned) __asm__("FUN_004966a0");
extern int __cdecl ccm_compare_fp(const unsigned int *a, const unsigned int *b) __asm__("FUN_0048fbc8");
extern int power_state_test[4] __asm__("DAT_004bb918");
extern int enabled_warning_classes_test __asm__("DAT_004b58c0");
extern unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size) __asm__("FUN_0041fe83");
extern unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class) __asm__("FUN_0041feeb");
extern void __cdecl emit_jump_to_label(int condition, unsigned int label_number, char *suffix) __asm__("FUN_00450010");
extern int warning_enabled(int forced, const char *message, ...) __asm__("FUN_0045584f");
extern char *__cdecl hex_text_slot_a(int number) __asm__("FUN_00472011");
extern char *__cdecl hex_text_slot_b(int number) __asm__("FUN_00472050");
extern char *__cdecl hex_text_slot_c(int number) __asm__("FUN_0047208f");
extern int __cdecl set_rule_mode(int mode) __asm__("FUN_004398e0");
extern void __cdecl rule_mode_tables_front(int mode) __asm__("FUN_00480ed7");
extern void __cdecl rule_mode_tables_back(int mode) __asm__("FUN_004813c0");
extern void __cdecl select_rule_mode_tables(int mode) __asm__("FUN_0046770c");
extern void backend_end_saved_codegen_context(void) __asm__("FUN_00474a6b");
extern int stack_pop_state_test[3] __asm__("DAT_004bcce0");   /* pending, begin, end */
extern int emitted_stack_pop_bytes_test __asm__("DAT_004bccd4");
extern int current_section_inst __asm__("DAT_004bd604");
extern int __cdecl alias_class_merge(int first_class, int second_class) __asm__("FUN_004840bc");
extern int __cdecl fits_kind(int number, int width, int kind) __asm__("FUN_0048f683");
extern int __cdecl leading_zeros64(unsigned int high_word, unsigned int low_word) __asm__("FUN_0049670d");
extern int __cdecl normalize64(unsigned int *high_part, unsigned int *low_part) __asm__("FUN_00494b35");
extern unsigned char __cdecl bit_field_kind_code(InvType *header) __asm__("FUN_00486dfd");
extern int __cdecl ccm_derivation_kind_s(InvType *header) __asm__("FUN_004856d0");
extern int __cdecl isfcncd(InvType *header) __asm__("FUN_00485c6a");
extern int __cdecl header_is_pointer_s(InvType *header) __asm__("FUN_00485bb3");
extern int __cdecl header_is_scalar_s(InvType *header) __asm__("FUN_00485cd7");
extern int __cdecl header_is_byte_pointer_s(InvType *header) __asm__("FUN_00485be3");
extern int __cdecl type_base_code_s(InvType *header) __asm__("FUN_0048593d");
extern int __cdecl integer_promotion_code_s(InvType *header, int raw_base_code) __asm__("FUN_00487d9a");
extern int __cdecl ccm_lowest_set_bit(int word) __asm__("FUN_0046f210");
extern unsigned char *__cdecl ccm_skip_fragment(unsigned char *start, int wanted) __asm__("FUN_0046f2ab");
extern char *__cdecl gensym_stmt(unsigned int number) __asm__("FUN_00405879");
extern int __cdecl put_stmt_label(unsigned int number) __asm__("FUN_00454ca9");
extern int __cdecl put_stmt_label_line(unsigned int number) __asm__("FUN_00454ce9");
extern char *__cdecl ccm_edit_displacement(int displacement, char *fragment, char **cursor, unsigned int limit) __asm__("FUN_0041ff4c");
extern void __cdecl ccm_edit_address_fragment(char *source, int count, char *fragment, unsigned int *cursor, unsigned int limit) __asm__("FUN_0046f4f9");
extern unsigned char *__cdecl ccm_symbol_text(int entry) __asm__("FUN_00454d09");
extern unsigned int __cdecl convert_scalar_to_pair_s(unsigned int *destination, const unsigned int *source) __asm__("FUN_004936d0");
extern int __cdecl chkcon_s(int constant, int kind, void *header) __asm__("FUN_00470647");
extern int __cdecl backend_type_class_s(void *header) __asm__("FUN_00486135");
extern int __cdecl ccm_narrow_float_encoding_s(unsigned int *out, const unsigned int *words) __asm__("FUN_00493705");
extern void *__cdecl emit_float_constant_s(int section, unsigned int *words, int size) __asm__("FUN_00449c4e");
extern char low_word_first_s __asm__("DAT_004bdb03");
extern int __cdecl put_data_line_s(char *text, int size) __asm__("FUN_0041f1b0");
extern int __cdecl emit_bit_field_fill_s(int count) __asm__("FUN_004550e5");
extern void __cdecl copy_source_lines_s(unsigned int wanted) __asm__("FUN_00419464");
extern char *__cdecl operator_name_s(int opcode, int unused, int third) __asm__("FUN_00471a88");
extern FILE *source_stream_s __asm__("DAT_004a3a4c");
extern int source_line_counter_s __asm__("DAT_004a3a48");
extern void *__cdecl side_expression_s(InvNode *node, int indent, FILE *stream) __asm__("FUN_00471b9b");
extern char backend_opcode_class_flags_s22[98] __asm__("DAT_004bd5a0");
extern int __cdecl multiply_fp_s(unsigned int *out, const unsigned int *a, const unsigned int *b) __asm__("FUN_0048fdef");
extern int __cdecl divide_fp_s(unsigned int *out, const unsigned int *a, const unsigned int *b) __asm__("FUN_0048fe7b");
extern int __cdecl add_fp_s(unsigned int *out, const unsigned int *a, const unsigned int *b) __asm__("FUN_0048f97a");
extern void __cdecl divide64_s(unsigned int *r_hi, unsigned int *r_lo, unsigned int *q_hi, unsigned int *q_lo, unsigned int *d_hi, unsigned int *d_lo) __asm__("FUN_00494c81");
extern int __cdecl rputs_s(const char *text, FILE *stream) __asm__("FUN_0046f698");
extern int __cdecl ccm_encode_fp_s(unsigned int *words, InvRecord16 *record) __asm__("FUN_004945a0");
#define TOP_S 0x8000000000000000ull
extern int __cdecl conversion_check_s(InvType *target, InvType *source, unsigned int *warning) __asm__("FUN_004881c7");
extern void __cdecl fcnargmrg_s(InvType *first, InvType *second) __asm__("FUN_00434985");
extern void __cdecl invalidate_reuse_of_s(InvNode *expression) __asm__("FUN_00483bfc");
extern unsigned int *reuse_entries_s __asm__("DAT_004bb8a8");
extern unsigned int *reuse_free_s __asm__("DAT_004bb8a4");
extern InvType int_type_s19 __asm__("DAT_004b4b68");
extern char opt_64_s __asm__("DAT_004be6a4");
extern int __cdecl multiply_mantissas_p(unsigned int *high_hi, unsigned int *high_lo, const unsigned int *x_hi, const unsigned int *x_lo, const unsigned int *y_hi,
                                        const unsigned int *y_lo) __asm__("FUN_00494ba4");
static int multiply_mantissas_s(unsigned int *high_hi, unsigned int *high_lo, unsigned int x_hi, unsigned int x_lo, unsigned int y_hi, unsigned int y_lo)
{
  return multiply_mantissas_p(high_hi, high_lo, &x_hi, &x_lo, &y_hi, &y_lo);
}
extern int __cdecl dump_type_line_s(void *header, int indent, FILE *stream, const char *name) __asm__("FUN_00471eaf");
extern int __cdecl qualifier_test_s(void *header, unsigned int qualifier_mask, unsigned int kind_mask) __asm__("FUN_00485dc3");
extern unsigned int __cdecl round_to_float_s(unsigned int *out, InvRecord16 *record) __asm__("FUN_00496180");
extern char frame_pointer_mode_test __asm__("DAT_004bd6a1");
extern int low_bit_masks_test[34] __asm__("DAT_004b5550");
extern int sign_bit_masks_test[34] __asm__("DAT_004b54c8");
extern char integer_headers_test[64] __asm__("DAT_004b4b48");

typedef struct
{
  unsigned int function;
  const char *name;
  int calls, forward, found, mutation, members, members_same;
} Count;
static Count counts[] = {
  {0x00471155, "ccm_is_address_register_id"}, {0x00470ccd, "ccm_frame_offset_fit_allowed"}, {0x004863f0, "class_size_bytes"},
  {0x00486c62, "integer_class_of_size"}, {0x00486cdc, "integer_type_of_size"}, {0x004876c8, "unset_or_equal"},
  {0x0048f5b0, "fits_unsigned"}, {0x0048f644, "constant_fits_width"}, {0x0048f6e1, "fold_to_width"},
  {0x004884b0, "descriptor_argument_count"}, {0x004885c1, "descriptor_count_applies"}, {0x0048f850, "nonzero"},
  {0x0048f954, "negate_fp"}, {0x00485a2e, "header_is_void"}, {0x00485acf, "header_is_bit_field"},
  {0x00485b0e, "ccm_header_is_floating"}, {0x00485a6d, "ccm_header_is_integer"}, {0x00486a80, "ccm_header_base_step"},
  {0x00487afe, "derivation_entry_count"},
  {0x00480f12, "rule_mode_tables_a"}, {0x00480f40, "rule_mode_tables_b"}, {0x00481040, "rule_mode_tables_c"},
  {0x00481140, "rule_mode_tables_d"}, {0x004813d7, "rule_mode_tables_e"}, {0x0047054a, "backend_select_result_rule"},
  {0x004705b7, "backend_select_arm_result_rule"}, {0x00470e45, "tmpneeds"}, {0x00481483, "spill_record_set"},
  {0x0048151a, "spill_list_push"}, {0x004837c5, "reuse_entry_free"}, {0x0048eced, "release_counted_block"},
  {0x00471825, "hex_byte_text"}, {0x0048f251, "print_hex_word"}, {0x004546b6, "put_number"},
  {0x00454c89, "put_internal_label"}, {0x0043e2d0, "put_data_directive"}, {0x0041fdbc, "emit_branch"},
  {0x0040cfb8, "is_single_bit_in"}, {0x00421000, "ccm_release_register"}, {0x00421354, "ccm_any_register_rule_free"},
  {0x0042157d, "ccm_is_temporary_register_node"}, {0x004291a0, "copy_words48"}, {0x004291b8, "copy_derivations"},
  {0x004291da, "copy_words8"}, {0x004340d0, "allocate_rule_register"}, {0x0043422a, "rule_register_supports"},
  {0x00434d44, "descriptor_class_code"}, {0x0044f8a6, "is_direct_operand_opcode"},
  {0x00470029, "register_class_conversion"}, {0x004701fa, "binary_float_conversion"}, {0x004702cc, "unary_float_conversion"},
  {0x004704e2, "condition_rule_list"}, {0x00470323, "backend_lower_condition_selector"}, {0x00483ea9, "chkalias"},
  {0x0047b5b9, "identifier_hash"},
  {0x0048ff80, "power_of_two"}, {0x00493740, "warning_class_enabled"}, {0x00494d60, "ccm_decode_fp"}, {0x00495f50, "ccm1q_decode_scalar"},
  {0x00494eb3, "ccm1q_encode_pair"}, {0x00496067, "ccm1q_encode_scalar"}, {0x00494950, "sds_shift"}, {0x004949f6, "sds_shift_left"},
  {0x00494aa1, "add64"}, {0x004964cb, "add32_carry"}, {0x0049655a, "multiply32"}, {0x004966a0, "leading_zero_count"},
  {0x0048fbc8, "ccm_compare_fp"},
  {0x0041fe83, "fold_pointer_constant"}, {0x0041feeb, "fold_constant_to_pointer_class"}, {0x00450010, "emit_jump_to_label"},
  {0x004398e0, "set_rule_mode"}, {0x00480ed7, "rule_mode_tables_front"}, {0x004813c0, "rule_mode_tables_back"}, {0x0046770c, "select_rule_mode_tables"},
  {0x004840bc, "alias_class_merge"}, {0x0048f683, "fits_kind"}, {0x0049670d, "leading_zeros64"}, {0x00494b35, "normalize64"},
};
#define COUNTS ((int)(sizeof(counts) / sizeof(counts[0])))

static unsigned int seed = 4711;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8 ^ seed << 13;
}

/* a member of a value set: a listed value, or for `except` sets a value outside the list */
static int set_member(const InvValueSet *s, int *member)
{
  int k;
  if ( !s->except )
  {
    if ( !s->count )
      return 0;
    *member = s->value[next() % (unsigned int)s->count];
    return 1;
  }
  for ( k = 0; k < 64; ++k )
  {
    int v = k < 32 ? (int)(next() % 64) - 8 : (int)next();
    if ( inv_ccm_is_address_register_id_value_set_has(s, v) )
      return *member = v, 1;
  }
  return 0;
}

static int header_class(const unsigned char *h)
{
  return (h[0] & 15) | (h[1] != 0) << 4;
}

static int header_predicate(unsigned int function, const unsigned char *h)
{
  switch ( function )
  {
    case 0x00485a2e: return header_is_void(h);
    case 0x00485acf: return header_is_bit_field(h);
    case 0x00485b0e: return ccm_header_is_floating(h);
    default: return ccm_header_is_integer(h);
  }
}

static unsigned int header_mask(unsigned int function)
{
  switch ( function )
  {
    case 0x00485a2e: return inv_header_is_void();
    case 0x00485acf: return inv_header_is_bit_field();
    case 0x00485b0e: return inv_ccm_header_is_floating();
    default: return inv_ccm_header_is_integer();
  }
}

/* one value function's value, for the members */
static int forward(unsigned int function, int x, int y)
{
  switch ( function )
  {
    case 0x00471155: return ccm_is_address_register_id(x);
    case 0x00470ccd: return ccm_frame_offset_fit_allowed(x);
    case 0x004863f0: return class_size_bytes((unsigned int)x);
    case 0x00486c62: return integer_class_of_size(x);
    case 0x004876c8: return unset_or_equal(y, x);
  }
  return -1;
}

static void inverse_set(unsigned int function, int value, int left, InvValueSet *s)
{
  switch ( function )
  {
    case 0x00471155: inv_ccm_is_address_register_id(value, s); break;
    case 0x00470ccd: inv_ccm_frame_offset_fit_allowed(value, s); break;
    case 0x004863f0: inv_class_size_bytes(value, s); break;
    case 0x00486c62: inv_integer_class_of_size(value, s); break;
    case 0x004876c8: inv_unset_or_equal(left, value, s); break;
  }
}

static FILE *capture;
static FILE *capture_begin(void)
{
  FILE *saved = asm_output;
  if ( !capture )
    capture = lib_fopen(inv_inst_scratch_path("inst.s"), "w+b");
  lib_fseek(capture, 0, 0);
  asm_output = capture;
  return saved;
}
static int capture_end(FILE *saved, char *out, int max)
{
  long n;
  lib_fflush(capture);
  n = lib_ftell(capture);
  if ( n > max - 1 )
    n = max - 1;
  n = pread(capture->_file, out, (unsigned int)n, 0);
  out[n < 0 ? 0 : n] = 0;
  asm_output = saved;
  return (int)n;
}

/* the globals as a record's after list has them (its changed regions) */
static int state_matches(const unsigned char *list, unsigned int count)
{
  unsigned int k, i;
  RecordBlock b;
  for ( k = 0; k < count; ++k )
  {
    record_block_at(list, k, &b);
    if ( b.kind )
      continue;
    if ( memcmp((void *)b.address, b.bytes, b.stored) )
      return 0;
    for ( i = b.stored; i < b.length; ++i )
      if ( ((unsigned char *)b.address)[i] )
        return 0;
  }
  return 1;
}

static void rule_mode_tables(unsigned int function, int mode)
{
  switch ( function )
  {
    case 0x00480f12: rule_mode_tables_a(mode); break;
    case 0x00480f40: rule_mode_tables_b(mode); break;
    case 0x00481040: rule_mode_tables_c(mode); break;
    case 0x00481140: rule_mode_tables_d(mode); break;
    default: rule_mode_tables_e(mode); break;
  }
}
static int inverse_rule_mode_tables(unsigned int function)
{
  switch ( function )
  {
    case 0x00480f12: return inv_rule_mode_tables_a();
    case 0x00480f40: return inv_rule_mode_tables_b();
    case 0x00481040: return inv_rule_mode_tables_c();
    case 0x00481140: return inv_rule_mode_tables_d();
    default: return inv_rule_mode_tables_e();
  }
}

/* batch 2: rule tables, lists, printed numbers, labels, directives, branches */
static void replay_batch2(const Record *r, Count *count)
{
  static unsigned char before[4][256], after[4][256];
  static char printed[4096], text[4096], label[2048];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, forward_same = 0;
  FILE *saved;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n), *c;
    a[k] = r->argument[k];
    memset(before[k], 0, sizeof(before[k])), memset(after[k], 0, sizeof(after[k]));
    if ( b )
    {
      memcpy(before[k], b, n);
      c = record_find(r->after, r->after_count, 1, k, &n);
      if ( c )
        memcpy(after[k], c, n);
      else
        memcpy(after[k], before[k], sizeof(after[k]));
    }
  }
  memcpy(text, r->text, r->text_length), text[r->text_length] = 0;
  switch ( r->function )
  {
    case 0x00480f12: case 0x00480f40: case 0x00481040: case 0x00481140: case 0x004813d7:
    {
      int mode = (int)a[0], c;
      rule_mode_tables(r->function, mode);
      forward_same = state_matches(r->after, r->after_count);
      c = inverse_rule_mode_tables(r->function);
      found = c == (mode != 0);
      rule_mode_tables(r->function, !mode);
      mutation = inverse_rule_mode_tables(r->function) == (mode == 0);
      for ( k = 0; k < 2; ++k )
      {
        rule_mode_tables(r->function, mode ? (int)(next() | 1) : 0);
        ++members, same += state_matches(r->after, r->after_count);
      }
      break;
    }
    case 0x0047054a: case 0x004705b7:
    {
      int requires = -1, again = -1, m;
      void *(__cdecl *select)(int, int *) = r->function == 0x0047054a ? backend_select_result_rule : backend_select_arm_result_rule;
      void (*inverse)(const void *, int, InvValueSet *) = r->function == 0x0047054a ? inv_backend_select_result_rule : inv_backend_select_arm_result_rule;
      InvValueSet s;
      value = (unsigned int)select((int)a[0], &requires);
      forward_same = value == r->value && (unsigned int)requires == *(unsigned int *)after[1];
      inverse((void *)value, requires, &s);
      found = inv_ccm_is_address_register_id_value_set_has(&s, (int)a[0]);
      {
        InvValueSet other;
        inverse((void *)value, !requires, &other);
        mutation = !inv_ccm_is_address_register_id_value_set_has(&other, (int)a[0]);
      }
      for ( k = 0; k < 4; ++k )
        if ( set_member(&s, &m) )
          ++members, same += select(m, &again) == (void *)value && again == requires;
      break;
    }
    case 0x00470e45:
    {
      int selectors[2], c, mode_before = special_table_mode_test, mode_after, q;
      value = (unsigned int)tmpneeds((int)a[0]);
      mode_after = special_table_mode_test;
      forward_same = value == r->value && state_matches(r->after, r->after_count);
      c = inv_tmpneeds((void *)value, selectors);
      found = (c > 0 && selectors[0] == (int)a[0]) || (c > 1 && selectors[1] == (int)a[0]);
      {
        int wrong[2], w = inv_tmpneeds((char *)value + 4, wrong);
        mutation = !((w > 0 && wrong[0] == (int)a[0]) || (w > 1 && wrong[1] == (int)a[0]));
      }
      for ( q = 0; q < c; ++q )
      {
        special_table_mode_test = (char)(selectors[q] == 9 ? (int)(next() % 2) : mode_after);
        ++members, same += tmpneeds(selectors[q]) == (void *)value && special_table_mode_test == mode_after;
      }
      special_table_mode_test = (char)mode_before;
      break;
    }
    case 0x00481483:
    {
      InvSpillRecord work, got;
      int b, f, o, d, v;
      memcpy(&work, before[0], sizeof(work));
      value = (unsigned int)spill_record_set(&work, (int)a[1], (int)a[2], (int)a[3], (int)r->argument[4]);
      forward_same = value == r->value && !memcmp(&work, after[0], sizeof(work));
      memcpy(&got, after[0], sizeof(got));
      v = inv_spill_record_set(&got, &b, &f, &o, &d);
      found = b == (int)a[1] && f == (int)a[2] && o == (int)a[3] && d == (int)r->argument[4] && v == (int)r->value;
      got.stack_offset ^= 1;
      inv_spill_record_set(&got, &b, &f, &o, &d);
      mutation = o != (int)a[3];
      memset(&work, 0x5a, sizeof(work));
      memcpy(&got, after[0], sizeof(got));
      inv_spill_record_set(&got, &b, &f, &o, &d);
      spill_record_set(&work, b, f, o, d);
      ++members, same += !memcmp((char *)&work + 8, (char *)&got + 8, 16);
      break;
    }
    case 0x0048151a:
    {
      /* the list in copies: the record, the old head (when there was one) */
      InvSpillRecord record, old_head, *head;
      unsigned int head_before = *(unsigned int *)before[1], head_after = *(unsigned int *)after[1];
      memcpy(&record, after[0], sizeof(record));
      forward_same = head_after == a[0] && !record.previous && (unsigned int)record.next == head_before;
      memset(&old_head, 0, sizeof(old_head));
      record.next = head_before ? &old_head : 0, old_head.previous = &record;
      head = &record;
      found = inv_spill_list_push(&record, &head) && head == (head_before ? &old_head : 0);
      head = &record, record.previous = &old_head;
      mutation = !inv_spill_list_push(&record, &head);
      break;
    }
    case 0x004837c5:
    {
      void *entry[1], *head_before = reuse_free_entries_test;
      value = (unsigned int)reuse_entry_free(entry);
      forward_same = entry[0] == head_before && *(unsigned int *)after[0] == (unsigned int)head_before && reuse_free_entries_test == entry;
      found = inv_reuse_entry_free(entry) && reuse_free_entries_test == head_before;
      reuse_free_entries_test = entry + 1;
      mutation = !inv_reuse_entry_free(entry);
      reuse_free_entries_test = head_before;
      break;
    }
    case 0x0048eced:
    {
      int count_before = allocated_bytes_test, count_after;
      release_counted_block((int)a[0], malloc(16), (int)a[2]);
      count_after = allocated_bytes_test;
      forward_same = state_matches(r->after, r->after_count);
      found = inv_release_counted_block((int)a[2]) == count_before;
      allocated_bytes_test = count_after;
      mutation = inv_release_counted_block((int)a[2] + 1) != count_before;
      break;
    }
    case 0x004546b6: case 0x00454c89:
    {
      unsigned int number = 0;
      int got;
      saved = capture_begin();
      if ( r->function == 0x004546b6 )
        put_number(a[0]);
      else
        put_internal_label(a[0]);
      capture_end(saved, printed, sizeof(printed));
      forward_same = !strcmp(printed, text);
      got = r->function == 0x004546b6 ? inv_put_number(text, &number) : inv_put_internal_label(text, &number);
      found = got == (int)strlen(text) && number == a[0];
      text[0] ^= 1;
      got = r->function == 0x004546b6 ? inv_put_number(text, &number) : inv_put_internal_label(text, &number);
      mutation = got != (int)strlen(text) || number != a[0];
      break;
    }
    case 0x0043e2d0:
    {
      int size = -1, got, m;
      saved = capture_begin();
      put_data_directive((int)a[0]);
      capture_end(saved, printed, sizeof(printed));
      forward_same = !strcmp(printed, text);
      got = inv_put_data_directive(text, &size);
      found = got == (int)strlen(text) && (size ? size == (int)a[0] : (a[0] != 1 && a[0] != 2 && a[0] != 4));
      mutation = inv_put_data_directive("\tDQ\t", &size) == 0 && size == 0;
      if ( !size )
        for ( k = 0; k < 3; ++k )
        {
          m = (int)(next() % 64) - 8;
          if ( m == 1 || m == 2 || m == 4 )
            continue;
          saved = capture_begin(), put_data_directive(m), capture_end(saved, printed, sizeof(printed));
          ++members, same += !printed[0];
        }
      break;
    }
    case 0x0041fdbc:
    {
      int condition = -1, got;
      saved = capture_begin();
      emit_branch((int)a[0], (char *)before[1]);
      capture_end(saved, printed, sizeof(printed));
      forward_same = !strcmp(printed, text);
      got = inv_emit_branch(text, &condition, label);
      found = got == (int)strlen(text) && condition == (int)a[0] && (condition == 12 || !strcmp(label, (char *)before[1]));
      if ( text[0] )
      {
        text[1] = 'X';
        got = inv_emit_branch(text, &condition, label);
        mutation = got != (int)strlen(text) || condition != (int)a[0];
      }
      else
        mutation = 1;
      break;
    }
  }
  count->forward += forward_same, count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || !forward_same || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x text [%s]: forward %d found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, r->value, text, forward_same, found, members, same);
}

/* batch 3: registers, rule lists, copies */
static void replay_batch3(const Record *r, Count *count)
{
  static unsigned char before[4][256], after[4][256], work[4][256];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, forward_same = 0;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n), *c;
    a[k] = r->argument[k];
    memset(before[k], 0, sizeof(before[k])), memset(after[k], 0, sizeof(after[k]));
    if ( b )
    {
      memcpy(before[k], b, n);
      c = record_find(r->after, r->after_count, 1, k, &n);
      memcpy(after[k], c ? c : before[k], c ? n : sizeof(after[k]));
    }
    memcpy(work[k], before[k], sizeof(work[k]));
  }
  switch ( r->function )
  {
    case 0x0040cfb8: case 0x0044f8a6:
    {
      InvValueSet s, other;
      int m, x = (int)a[0];
      value = (unsigned int)(r->function == 0x0040cfb8 ? is_single_bit_in(x, (int)a[1], (int)a[2]) : is_direct_operand_opcode(x));
      forward_same = value == r->value;
      if ( r->function == 0x0040cfb8 )
        inv_is_single_bit_in((int)a[1], (int)a[2], (int)value, &s), inv_is_single_bit_in((int)a[1], (int)a[2], !value, &other);
      else
        inv_is_direct_operand_opcode((int)value, &s), inv_is_direct_operand_opcode(!value, &other);
      found = inv_ccm_is_address_register_id_value_set_has(&s, x), mutation = !inv_ccm_is_address_register_id_value_set_has(&other, x);
      for ( k = 0; k < 4; ++k )
        if ( set_member(&s, &m) )
          ++members, same += (r->function == 0x0040cfb8 ? is_single_bit_in(m, (int)a[1], (int)a[2]) : is_direct_operand_opcode(m)) == (int)value;
      break;
    }
    case 0x00421000:
    {
      unsigned int busy_before = busy_registers_test, busy_after, free_bits;
      InvValueSet s, other;
      int q;
      value = ccm_release_register((int)a[0]);
      busy_after = busy_registers_test;
      forward_same = value == r->value && state_matches(r->after, r->after_count);
      inv_ccm_release_register(value, &free_bits, &s);
      found = inv_ccm_is_address_register_id_value_set_has(&s, (int)a[0]) && (busy_before & ~free_bits) == busy_after;
      inv_ccm_release_register(value ^ 1u, &free_bits, &other);
      mutation = !inv_ccm_is_address_register_id_value_set_has(&other, (int)a[0]);
      for ( q = 0; q < s.count; ++q )
      {
        busy_registers_test = busy_before;
        ++members, same += ccm_release_register(s.value[q]) == value && busy_registers_test == busy_after;
      }
      break;
    }
    case 0x00421354:
    {
      unsigned int masks[64], used = busy_registers_test | (unsigned int)registers_taken_test, u;
      int m = inv_ccm_any_register_rule_free((void **)a[0], masks, 64), taken = registers_taken_test;
      unsigned int busy = busy_registers_test;
      value = (unsigned int)ccm_any_register_rule_free((void **)a[0]);
      forward_same = value == r->value;
      found = inv_ccm_any_register_rule_free_holds(masks, m, used) == (int)value;
      mutation = inv_ccm_any_register_rule_free_holds(masks, m, used) != !value;
      for ( k = 0; k < 8; ++k )
      {
        u = next() & next();
        if ( inv_ccm_any_register_rule_free_holds(masks, m, u) != (int)value )
          continue;
        busy_registers_test = u, registers_taken_test = 0;
        ++members, same += ccm_any_register_rule_free((void **)a[0]) == (int)value;
      }
      busy_registers_test = busy, registers_taken_test = taken;
      break;
    }
    case 0x0042157d:
    {
      InvValueSet s;
      int is_register = work[0][10] == 10, reg, m;
      memcpy(&reg, work[0] + 28, 4);
      value = (unsigned int)ccm_is_temporary_register_node(work[0]);
      forward_same = value == r->value;
      inv_ccm_is_temporary_register_node(&s);
      found = (is_register && inv_ccm_is_address_register_id_value_set_has(&s, reg)) == (int)value;
      mutation = (is_register && inv_ccm_is_address_register_id_value_set_has(&s, reg)) != !value;
      for ( k = 0; k < 4 && value; ++k )
        if ( set_member(&s, &m) )
          memcpy(work[1], work[0], 48), memcpy(work[1] + 28, &m, 4), ++members, same += ccm_is_temporary_register_node(work[1]) == 1;
      break;
    }
    case 0x004291a0: case 0x004291da: case 0x004291b8:
    {
      unsigned int read[64], length = r->function == 0x004291a0 ? 48 : r->function == 0x004291da ? 8 : 8 * a[2];
      int overlap = (a[0] > a[1] ? a[0] - a[1] : a[1] - a[0]) < length;
      if ( length > 256 )
        break;
      if ( r->function == 0x004291a0 )
        copy_words48((unsigned int *)work[0], (unsigned int *)work[1]), inv_copy_words48((unsigned int *)after[0], read);
      else if ( r->function == 0x004291da )
        value = copy_words8((unsigned int *)work[0], (unsigned int *)work[1]), inv_copy_words8((unsigned int *)after[0], read);
      else
        copy_derivations(work[0], work[1], (int)a[2]), inv_copy_derivations(after[0], (int)a[2], read);
      forward_same = !memcmp(work[0], after[0], length) && (r->function != 0x004291da || value == r->value);
      found = overlap ? !memcmp(read, after[0], length) : !memcmp(read, before[1], length);
      ((unsigned char *)after[0])[0] ^= 1;
      if ( r->function == 0x004291a0 )
        inv_copy_words48((unsigned int *)after[0], read);
      else if ( r->function == 0x004291da )
        inv_copy_words8((unsigned int *)after[0], read);
      else
        inv_copy_derivations(after[0], (int)a[2], read);
      mutation = length == 0 || memcmp(read, before[1], length) != 0 || overlap;
      break;
    }
    case 0x004340d0:
    {
      int taken_before = registers_taken_test, got_before, alternative, wanted = (int)a[1] < 0 ? -1 : (int)a[1], type_class = (char)a[0], q;
      unsigned int classes, other;
      value = (unsigned int)allocate_rule_register((char)a[0], (int)a[1], 0);
      forward_same = value == r->value && state_matches(r->after, r->after_count);
      classes = inv_allocate_rule_register((int)value, wanted, &got_before);
      found = got_before == taken_before && type_class >= 0 && type_class < 32 && (classes >> type_class & 1);
      alternative = (int)value == -1 ? 0 : (int)value + 1;
      other = inv_allocate_rule_register(alternative, wanted, &got_before);
      mutation = !((other >> type_class & 1) && got_before == taken_before);   /* (the input: the class and the taken mask before) */
      for ( k = 0; k < 4; ++k )
      {
        q = (int)(next() % 32);
        if ( !(classes >> q & 1) )
          continue;
        registers_taken_test = taken_before;
        ++members, same += allocate_rule_register((char)q, (int)a[1], 0) == (int)value;
      }
      break;
    }
    case 0x0043422a:
    {
      unsigned int classes = inv_rule_register_supports((int)a[0] < 0 ? -1 : (int)a[0]);
      int type_class = (char)a[1], q;
      value = (unsigned int)rule_register_supports((int)a[0], (char)a[1]);
      forward_same = value == r->value;
      found = (int)(classes >> type_class & 1) == (int)value;
      mutation = (int)(classes >> type_class & 1) != (int)!value;
      for ( q = 0; q < 32; ++q )
        if ( (int)(classes >> q & 1) == (int)value )
          ++members, same += rule_register_supports((int)a[0], (char)q) == (int)value;
      break;
    }
    case 0x00434d44:
    {
      int b0, b1, z, f = (int)a[0], m;
      value = (unsigned int)descriptor_class_code(f);
      forward_same = value == r->value;
      found = inv_descriptor_class_code((int)value, &b0, &b1, &z) && (f & 1) == b0 && (f >> 1 & 1) == b1 && ((f & 0x1fffc) == 0) == z;
      mutation = !(inv_descriptor_class_code((int)value ^ 1, &b0, &b1, &z) && (f & 1) == b0);
      inv_descriptor_class_code((int)value, &b0, &b1, &z);
      for ( k = 0; k < 4; ++k )
      {
        m = (int)(next() & ~3u) | b0 | b1 << 1;
        m = z ? m & ~0x1fffc : (m & 0x1fffc ? m : m | 4);
        ++members, same += descriptor_class_code(m) == (int)value;
      }
      break;
    }
  }
  count->forward += forward_same, count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || !forward_same || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x: forward %d found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, r->value, forward_same, found, members, same);
}

/* batch 4: conversions, conditions, aliases, the identifier hash */
static int class_value(unsigned int function, int x, int y, int z)
{
  int aux;
  switch ( function )
  {
    case 0x00470029: return register_class_conversion(x, y, z);
    case 0x004701fa: return binary_float_conversion(x, y, z);
    case 0x004702cc: return unary_float_conversion(x, y);
    case 0x00483ea9: return chkalias(x, y);
    default: return backend_lower_condition_selector(x, (signed char)y, &aux);
  }
}
static int class_inverse(unsigned int function, int x, int y, int value, InvValueSet *s)
{
  switch ( function )
  {
    case 0x00470029: inv_register_class_conversion(x, value, s); return 1;
    case 0x004701fa: inv_binary_float_conversion(x, y, value, s); return 1;
    case 0x004702cc: inv_unary_float_conversion(x, value, s); return 1;
    default: return inv_chkalias(x, value, s);
  }
}
static void replay_batch4(const Record *r, Count *count)
{
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, forward_same = 0, m;
  const unsigned char *b;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
    a[k] = r->argument[k];
  switch ( r->function )
  {
    case 0x00470029: case 0x004701fa: case 0x004702cc: case 0x00483ea9:
    {
      InvValueSet s, other;
      int x = (int)a[0], y = (int)a[1], target = r->function == 0x00470029 || r->function == 0x00483ea9 ? y : r->function == 0x004701fa ? (int)a[2] : y;
      value = (unsigned int)class_value(r->function, x, y, (int)a[2]);
      forward_same = value == r->value;
      class_inverse(r->function, x, y, (int)value, &s);
      found = inv_ccm_is_address_register_id_value_set_has(&s, target);
      class_inverse(r->function, x, y, (int)value == 1 ? 0 : 1, &other);
      mutation = !inv_ccm_is_address_register_id_value_set_has(&other, target);
      for ( k = 0; k < 4; ++k )
        if ( set_member(&s, &m) && (r->function != 0x00483ea9 || (m >= 1 && (m <= 21 || m == 31))) )
          ++members, same += class_value(r->function, x, r->function == 0x004701fa ? y : m, r->function == 0x004701fa ? m : (int)a[2]) == (int)value;
      break;
    }
    case 0x004704e2:
    {
      int low, high;
      value = (unsigned int)condition_rule_list((int)a[0]);
      forward_same = value == r->value;
      found = inv_condition_rule_list((void *)value, &low, &high) && low <= (int)a[0] && (int)a[0] <= high;
      mutation = !(inv_condition_rule_list((char *)value + 1, &low, &high) && low <= (int)a[0] && (int)a[0] <= high);
      inv_condition_rule_list((void *)value, &low, &high);
      ++members, same += condition_rule_list(low) == (void *)value, ++members, same += condition_rule_list(high) == (void *)value;
      break;
    }
    case 0x00470323:
    {
      int cc, aux = -1, q;
      unsigned int classes;
      value = (unsigned int)backend_lower_condition_selector((int)a[0], (signed char)a[1], &aux);
      forward_same = value == r->value && aux == 0;
      found = inv_backend_lower_condition_selector((int)value, &cc, &classes) && cc == (int)a[0] && (classes >> (signed char)a[1] & 1);
      mutation = !(inv_backend_lower_condition_selector((int)value + 100, &cc, &classes) && cc == (int)a[0]);
      inv_backend_lower_condition_selector((int)value, &cc, &classes);
      for ( q = 0; q < 32; ++q )
        if ( classes >> q & 1 )
          ++members, same += backend_lower_condition_selector(cc, (signed char)q, &aux) == (int)value;
      break;
    }
    case 0x0047b5b9:
    {
      static char name[520], member[8];
      unsigned short sums[300];
      unsigned int sum = 0;
      int c, q;
      b = record_find(r->before, r->before_count, 1, 0, &n);
      memset(name, 0, sizeof(name));
      if ( b )
        memcpy(name, b, n < 519 ? n : 519);
      value = (unsigned int)identifier_hash(name);
      forward_same = value == r->value;
      c = inv_identifier_hash((int)value, sums, 300);
      for ( q = 0; name[q] && q < (int)significant_name_length_test; ++q )
        sum = (sum * 8 + (unsigned int)(signed char)name[q]) & 0xffff;   /* (the test's own sum, to find it among them) */
      for ( q = 0; q < c && !found; ++q )
        found = sums[q] == sum;
      c = inv_identifier_hash((int)(value + 1) % 251, sums, 300);
      for ( q = 0, mutation = 1; q < c; ++q )
        mutation &= sums[q] != sum;
      c = inv_identifier_hash((int)value, sums, 300);
      for ( k = 0; k < 2; ++k )
        if ( inv_identifier_hash_member(sums[next() % (unsigned int)c], member) )
          ++members, same += identifier_hash(member) == (int)value;
      break;
    }
  }
  count->forward += forward_same, count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || !forward_same || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x: forward %d found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, r->value, forward_same, found, members, same);
}

/* batch 5: the soft float words */
static int pair_holds(const InvWordPair *p, unsigned int high, unsigned int low)
{
  return (high & ~p->high_free) == p->high && (low & ~p->low_free) == p->low;
}
static int families_hold(const InvEncodeFamily *f, int n, const InvRecord16 *record)
{
  int k;
  for ( k = 0; k < n; ++k )
    if ( inv_ccm1q_encode_pair_family_holds(&f[k], record) )
      return 1;
  return 0;
}
/* a record of a family: the care bits, random free bits, an exponent in its range */
static void family_member(const InvEncodeFamily *f, InvRecord16 *r)
{
  int span = f->exponent_high - f->exponent_low;
  do
  {
    r->hi = (next() & ~f->hi_care) | f->hi_bits, r->lo = (next() & ~f->lo_care) | f->lo_bits;
    r->flags = (next() & ~f->flags_care) | f->flags_bits, r->reserved = (unsigned short)next();
    r->exponent = (short)(f->exponent_low + (span ? (int)(next() % (unsigned int)(span + 1)) : 0));
  } while ( f->nonzero && !r->hi && (f->nonzero == 2 || !r->lo) );
}
static void key_words(long long key, unsigned int *w)
{
  unsigned long long m = key < 0 ? (unsigned long long)(-key - 1) : (unsigned long long)key;
  w[0] = (unsigned int)(m >> 32) | (key < 0 ? 0x80000000u : 0), w[1] = (unsigned int)m;
}
/* a double among the compare inverse's: its intervals, the NaNs, all */
static int compare_holds(int way, const long long *low, const long long *high, const unsigned int *a)
{
  int nan, q;
  long long key = inv_ccm_compare_fp_order_key(a, &nan);
  if ( way == -1 )
    return 1;
  if ( way == -2 )
    return nan;
  for ( q = 0; q < way; ++q )
    if ( !nan && low[q] <= key && key <= high[q] )
      return 1;
  return 0;
}
static long long compare_member(int way, const long long *low, const long long *high)
{
  int q = (int)(next() % (unsigned int)way);
  unsigned long long span = (unsigned long long)(high[q] - low[q]);
  return low[q] + (long long)(span ? ((unsigned long long)next() << 32 | next()) % (span + 1) : 0);
}

static void replay_batch5(const Record *r, Count *count)
{
  static unsigned char before[4][64], after[4][64];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, forward_same = 0;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n), *c;
    a[k] = r->argument[k];
    memset(before[k], 0, sizeof(before[k])), memset(after[k], 0, sizeof(after[k]));
    if ( b )
    {
      memcpy(before[k], b, n);
      c = record_find(r->after, r->after_count, 1, k, &n);
      memcpy(after[k], c ? c : before[k], c ? n : sizeof(after[k]));
    }
  }
  switch ( r->function )
  {
    case 0x0048ff80:
    {
      int low, high, way, state[4], m;
      power_of_two((int)a[0]);
      memcpy(state, power_state_test, sizeof(state));
      forward_same = state_matches(r->after, r->after_count);
      way = inv_power_of_two(&low, &high);
      found = way == 1 ? low <= (int)a[0] && (int)a[0] <= high : way == 2 && !((int)a[0] >= low && (int)a[0] <= high);
      {
        int l2, h2, w2;
        if ( way == 1 )
          power_state_test[1] ^= 1;
        else
          power_state_test[0] = 0;
        w2 = inv_power_of_two(&l2, &h2);
        mutation = !(w2 == 1 && l2 <= (int)a[0] && (int)a[0] <= h2) && !(w2 == 2 && !((int)a[0] >= l2 && (int)a[0] <= h2));
        memcpy(power_state_test, state, sizeof(state));
      }
      for ( k = 0; k < 3; ++k )
      {
        m = way == 1 ? low + (int)(next() % (unsigned int)(high - low + 1)) : (next() % 2 ? -(int)(next() % 1000) : 0x40000001 + (int)(next() % 1000));
        record_restore(r->before, r->before_count);
        power_of_two(m);
        ++members, same += !memcmp(state, power_state_test, sizeof(state));
      }
      break;
    }
    case 0x00493740:
    {
      unsigned int mask = inv_warning_class_enabled();
      value = (unsigned int)warning_class_enabled(before[0]);
      forward_same = value == r->value;
      found = inv_warning_class_enabled_first_byte(mask, (int)value, before[0][0]);
      mutation = !inv_warning_class_enabled_first_byte(mask, !value, before[0][0]);
      break;
    }
    case 0x00494d60: case 0x00495f50:
    {
      InvRecord16 record;
      unsigned int words[2] = {0, 0};
      memcpy(&record, before[0], 16);
      if ( r->function == 0x00494d60 )
        ccm_decode_fp(&record, (unsigned int *)before[1]);
      else
        ccm1q_decode_scalar(&record, (unsigned int *)before[1]);
      forward_same = !memcmp(&record, after[0], 16);
      memcpy(&record, after[0], 16);
      found = r->function == 0x00494d60 ? inv_ccm_decode_fp(&record, words) && !memcmp(words, before[1], 8)
                                        : inv_ccm1q_decode_scalar(&record, words) && words[0] == *(unsigned int *)before[1];
      record.exponent ^= 0x4000;
      mutation = !(r->function == 0x00494d60 ? inv_ccm_decode_fp(&record, words) : inv_ccm1q_decode_scalar(&record, words));
      break;
    }
    case 0x00494eb3: case 0x00496067:
    {
      InvEncodeFamily f[8];
      InvRecord16 record, member;
      unsigned int words[2] = {0, 0}, again[2];
      int c, q;
      memcpy(&record, before[1], 16);
      if ( r->function == 0x00494eb3 )
        ccm1q_encode_pair(words, &record);
      else
        ccm1q_encode_scalar(words, &record);
      forward_same = !memcmp(words, after[0], r->function == 0x00494eb3 ? 8 : 4);
      c = r->function == 0x00494eb3 ? inv_ccm1q_encode_pair(words, f) : inv_ccm1q_encode_scalar(words[0], f);
      found = families_hold(f, c, &record);
      words[1] ^= 1, words[0] ^= r->function == 0x00494eb3 ? 0 : 1;
      c = r->function == 0x00494eb3 ? inv_ccm1q_encode_pair(words, f) : inv_ccm1q_encode_scalar(words[0], f);
      mutation = !families_hold(f, c, &record);
      memcpy(words, after[0], 8);
      c = r->function == 0x00494eb3 ? inv_ccm1q_encode_pair(words, f) : inv_ccm1q_encode_scalar(words[0], f);
      for ( q = 0; q < c; ++q )
      {
        family_member(&f[q], &member);
        again[0] = again[1] = 0;
        if ( r->function == 0x00494eb3 )
          ccm1q_encode_pair(again, &member), ++members, same += !memcmp(again, words, 8);
        else
          ccm1q_encode_scalar(again, &member), ++members, same += again[0] == words[0];
      }
      break;
    }
    case 0x00494950: case 0x004949f6:
    {
      unsigned int high = *(unsigned int *)before[0], low = *(unsigned int *)before[1], h2, l2;
      InvWordPair p;
      int got;
      if ( r->function == 0x00494950 )
        value = (unsigned int)sds_shift(&high, &low, (int)a[2], (int)a[3]);
      else
        value = (unsigned int)sds_shift_left(&high, &low, (int)a[2], a[3]);
      forward_same = value == r->value && high == *(unsigned int *)after[0] && low == *(unsigned int *)after[1];
      got = r->function == 0x00494950 ? inv_sds_shift(high, low, (int)a[2], (int)a[3], (int)value, &p) : inv_sds_shift_left(high, low, (int)a[2], a[3], (int)value, &p);
      found = got && pair_holds(&p, *(unsigned int *)before[0], *(unsigned int *)before[1]);
      got = r->function == 0x00494950 ? inv_sds_shift(high, low, (int)a[2], (int)a[3], !value, &p) : inv_sds_shift_left(high, low, (int)a[2], a[3], !value, &p);
      mutation = !(got && pair_holds(&p, *(unsigned int *)before[0], *(unsigned int *)before[1]));
      got = r->function == 0x00494950 ? inv_sds_shift(high, low, (int)a[2], (int)a[3], (int)value, &p) : inv_sds_shift_left(high, low, (int)a[2], a[3], (int)value, &p);
      for ( k = 0; k < 4 && got; ++k )
      {
        int v;
        h2 = p.high | (next() & p.high_free), l2 = p.low | (next() & p.low_free);
        v = r->function == 0x00494950 ? sds_shift(&h2, &l2, (int)a[2], (int)a[3]) : sds_shift_left(&h2, &l2, (int)a[2], a[3]);
        ++members, same += v == (int)value && h2 == high && l2 == low;
      }
      break;
    }
    case 0x00494aa1: case 0x004964cb: case 0x0049655a:
    {
      unsigned int w[4], h, l, x;
      memcpy(&w[0], before[0], 4), memcpy(&w[1], before[1], 4), memcpy(&w[2], before[2], 4), memcpy(&w[3], before[3], 4);
      if ( r->function == 0x00494aa1 )
      {
        value = (unsigned int)add64(&w[0], &w[1], &w[2], &w[3]);
        forward_same = value == r->value && w[0] == *(unsigned int *)after[0] && w[1] == *(unsigned int *)after[1];
        found = inv_add64(w[0], w[1], w[2], w[3], (int)value, &h, &l) && h == *(unsigned int *)before[0] && l == *(unsigned int *)before[1];
        mutation = !(inv_add64(w[0], w[1] ^ 1, w[2], w[3], (int)value, &h, &l) && h == *(unsigned int *)before[0] && l == *(unsigned int *)before[1]);
      }
      else if ( r->function == 0x004964cb )
      {
        value = (unsigned int)add32_carry(&w[0], &w[1]);
        forward_same = value == r->value && w[0] == *(unsigned int *)after[0];
        found = inv_add32_carry(w[0], w[1], (int)value, &x) && x == *(unsigned int *)before[0];
        mutation = !(inv_add32_carry(w[0] ^ 1, w[1], (int)value, &x) && x == *(unsigned int *)before[0]);
      }
      else
      {
        int got;
        multiply32(&w[0], &w[1], &w[2], &w[3]);
        forward_same = w[0] == *(unsigned int *)after[0] && w[1] == *(unsigned int *)after[1];
        got = inv_multiply32(w[0], w[1], w[3], &x);
        found = got == 2 || (got == 1 && x == w[2]);
        got = inv_multiply32(w[0], w[1] ^ 1, w[3], &x);
        mutation = !(got == 2 || (got == 1 && x == w[2]));
      }
      break;
    }
    case 0x004966a0:
    {
      unsigned int low, high, m;
      int with_zero;
      value = (unsigned int)leading_zero_count(a[0]);
      forward_same = value == r->value;
      found = inv_leading_zero_count((int)value, &low, &high, &with_zero) && ((a[0] >= low && a[0] <= high) || (with_zero && !a[0]));
      mutation = !(inv_leading_zero_count((int)value ^ 1, &low, &high, &with_zero) && ((a[0] >= low && a[0] <= high) || (with_zero && !a[0])));
      inv_leading_zero_count((int)value, &low, &high, &with_zero);
      for ( k = 0; k < 4; ++k )
        m = low + next() % (high - low + 1u), ++members, same += leading_zero_count(m) == (int)value;
      break;
    }
    case 0x0048fbc8:
    {
      long long low[4], high[4];
      int way;
      unsigned int w[2];
      value = (unsigned int)ccm_compare_fp((unsigned int *)before[0], (unsigned int *)before[1]);
      forward_same = value == r->value;
      way = inv_ccm_compare_fp((unsigned int *)before[1], (int)value, low, high);
      found = compare_holds(way, low, high, (unsigned int *)before[0]);
      way = inv_ccm_compare_fp((unsigned int *)before[1], (int)value == 1 ? -1 : 1, low, high);
      mutation = !compare_holds(way, low, high, (unsigned int *)before[0]);
      way = inv_ccm_compare_fp((unsigned int *)before[1], (int)value, low, high);
      for ( k = 0; k < 4 && way > 0; ++k )
        key_words(compare_member(way, low, high), w), ++members, same += ccm_compare_fp(w, (unsigned int *)before[1]) == (int)value;
      break;
    }
  }
  count->forward += forward_same, count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || !forward_same || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x: forward %d found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, r->value, forward_same, found, members, same);
}

/* batch 6: compositions */
static void replay_batch6(const Record *r, Count *count)
{
  static unsigned char before[4][256];
  static char printed[4096], text[4096], label[2048], suffix[256];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, forward_same = 0;
  FILE *saved;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n);
    a[k] = r->argument[k];
    memset(before[k], 0, sizeof(before[k]));
    if ( b )
      memcpy(before[k], b, n < 255 ? n : 255);
  }
  memcpy(text, r->text, r->text_length), text[r->text_length] = 0;
  switch ( r->function )
  {
    case 0x0041fe83: case 0x0041feeb:
    {
      unsigned int word = *(unsigned int *)before[0], low, care = 0xffffffffu, m;
      int ok;
      value = r->function == 0x0041fe83 ? fold_pointer_constant(&word, (int)a[1], (int)a[2]) : fold_constant_to_pointer_class(&word, (int)a[1]);
      forward_same = value == r->value;
      ok = r->function == 0x0041fe83 ? inv_fold_pointer_constant(value, (int)a[1], (int)a[2], &low, &care)
                                     : inv_fold_constant_to_pointer_class(value, (int)a[1], &low);
      if ( r->function == 0x0041feeb )
        care = (unsigned int)low_bit_masks_test[a[1] == 10 || a[1] == 20 ? 16 : 32], low = value;
      found = ok && (*(unsigned int *)before[0] & care) == low;
      mutation = !(ok && (*(unsigned int *)before[0] & care) == (low ^ 1));
      for ( k = 0; k < 4 && ok; ++k )
      {
        m = (next() & ~care) | low;
        ++members, same += (r->function == 0x0041fe83 ? fold_pointer_constant(&m, (int)a[1], (int)a[2]) : fold_constant_to_pointer_class(&m, (int)a[1])) == value;
      }
      break;
    }
    case 0x00450010:
    {
      int condition = -1, splits[16], c, q, section_before = current_section_inst;
      memcpy(suffix, before[2], 255), suffix[255] = 0;
      saved = capture_begin();
      emit_jump_to_label((int)a[0], a[1], suffix);
      capture_end(saved, printed, sizeof(printed));
      forward_same = !strcmp(printed, text);
      current_section_inst = section_before;
      c = inv_emit_jump_to_label(text, section_before, &condition, label, splits, 16);
      if ( c == -2 )
        found = (int)a[0] == 12;
      for ( q = 0; q < c && !found; ++q )
      {
        unsigned int number;
        char digits[64];
        memcpy(digits, label, (unsigned int)splits[q]), digits[splits[q]] = 0;
        found = condition == (int)a[0] && inv_gensym(digits, &number) == 0 && number == a[1] && !strncmp(label + splits[q], suffix, 65)
                && strlen(label + splits[q]) == (strlen(suffix) < 65 ? strlen(suffix) : 65);
      }
      {
        static char cut[4096];
        int length = (int)strlen(text), d2;
        memcpy(cut, text, (unsigned int)length + 1);
        if ( length )
          cut[length - 1] = 0;   /* (no newline after the label: never printed) */
        d2 = inv_emit_jump_to_label(cut, section_before, &condition, label, splits, 16);
        mutation = length ? d2 == -1 : 1;
        c = inv_emit_jump_to_label(text, section_before, &condition, label, splits, 16);
      }
      for ( q = 0; q < c; ++q )
      {
        unsigned int number;
        char digits[64];
        memcpy(digits, label, (unsigned int)splits[q]), digits[splits[q]] = 0;
        inv_gensym(digits, &number);
        current_section_inst = section_before;
        saved = capture_begin(), emit_jump_to_label(condition, number, label + splits[q]), capture_end(saved, printed, sizeof(printed));
        ++members, same += !strcmp(printed, text);
      }
      current_section_inst = section_before;
      break;
    }
    case 0x004398e0:
    {
      int mode, mode_before, before_mode = rule_mode_test;
      value = (unsigned int)set_rule_mode((int)a[0]);
      forward_same = value == r->value && state_matches(r->after, r->after_count);
      found = inv_set_rule_mode((int)value, &mode, &mode_before) && mode == (int)a[0] && mode_before == before_mode;
      rule_mode_test ^= 1;
      mutation = !(inv_set_rule_mode((int)value, &mode, &mode_before) && mode == (int)a[0]);
      rule_mode_test ^= 1;
      inv_set_rule_mode((int)value, &mode, &mode_before);
      record_restore(r->before, r->before_count);
      set_rule_mode(mode);
      ++members, same += state_matches(r->after, r->after_count);
      break;
    }
    case 0x00480ed7: case 0x004813c0: case 0x0046770c:
    {
      int c;
      if ( r->function == 0x00480ed7 )
        rule_mode_tables_front((int)a[0]), c = inv_rule_mode_tables_front();
      else if ( r->function == 0x004813c0 )
        rule_mode_tables_back((int)a[0]), c = inv_rule_mode_tables_back();
      else
        select_rule_mode_tables((int)a[0]), c = inv_select_rule_mode_tables();
      forward_same = state_matches(r->after, r->after_count);
      found = c == (a[0] != 0);
      mutation = c != (a[0] == 0);
      break;
    }
  }
  count->forward += forward_same, count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || !forward_same || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x text [%s]: forward %d found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, r->value, text, forward_same, found, members, same);
}

/* batch 7: alias merge, fits_kind, 64-bit leading zeros and normalization */
static void replay_batch7(const Record *r, Count *count)
{
  static unsigned char before[4][64], after[4][64];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, forward_same = 0;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n), *c;
    a[k] = r->argument[k];
    memset(before[k], 0, sizeof(before[k])), memset(after[k], 0, sizeof(after[k]));
    if ( b )
    {
      memcpy(before[k], b, n);
      c = record_find(r->after, r->after_count, 1, k, &n);
      memcpy(after[k], c ? c : before[k], c ? n : sizeof(after[k]));
    }
  }
  switch ( r->function )
  {
    case 0x004840bc:
    {
      InvValueSet s, other;
      int m;
      value = (unsigned int)alias_class_merge((int)a[0], (int)a[1]);
      forward_same = value == r->value;
      inv_alias_class_merge((int)a[0], (int)value, &s);
      found = inv_ccm_is_address_register_id_value_set_has(&s, (int)a[1]);
      inv_alias_class_merge((int)a[0], (int)value + 1, &other);
      mutation = !inv_ccm_is_address_register_id_value_set_has(&other, (int)a[1]);
      for ( k = 0; k < 4; ++k )
        if ( set_member(&s, &m) && (m >= 1 && (m <= 21 || m == 31)) )
          ++members, same += alias_class_merge((int)a[0], m) == (int)value;
      break;
    }
    case 0x0048f683:
    {
      unsigned int mask;
      int low, high, way, x = (int)a[0], in;
      value = (unsigned int)fits_kind(x, (int)a[1], (int)a[2]);
      forward_same = value == r->value;
      way = inv_fits_kind((int)a[1], (int)a[2], &mask, &low, &high);
      in = way == 0 ? !((unsigned int)x & ~mask) : way == 1 ? (!x || (x >= low && x <= high)) : x >= low && x <= high;
      found = in == (value != 0), mutation = in != (value == 0);
      break;
    }
    case 0x0049670d:
    {
      unsigned int hl, hh, ll, lh;
      int both;
      value = (unsigned int)leading_zeros64(a[0], a[1]);
      forward_same = value == r->value;
      found = inv_leading_zeros64((int)value, &hl, &hh, &ll, &lh, &both) && ((a[0] >= hl && a[0] <= hh && a[1] >= ll && a[1] <= lh) || (both && !a[0] && !a[1]));
      mutation = !(inv_leading_zeros64((int)value ^ 1, &hl, &hh, &ll, &lh, &both) && ((a[0] >= hl && a[0] <= hh && a[1] >= ll && a[1] <= lh) || (both && !a[0] && !a[1])));
      break;
    }
    case 0x00494b35:
    {
      unsigned int high = *(unsigned int *)before[0], low = *(unsigned int *)before[1], h, l;
      value = (unsigned int)normalize64(&high, &low);
      forward_same = value == r->value && high == *(unsigned int *)after[0] && low == *(unsigned int *)after[1];
      found = inv_normalize64(high, low, (int)value, &h, &l) && h == *(unsigned int *)before[0] && l == *(unsigned int *)before[1];
      mutation = !(inv_normalize64(high, low, (int)value + 1, &h, &l) && h == *(unsigned int *)before[0] && l == *(unsigned int *)before[1]);
      break;
    }
  }
  count->forward += forward_same, count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || !forward_same || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x: forward %d found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, r->value, forward_same, found, members, same);
}

static void replay_record(const Record *r)
{
  static unsigned char before[4][64], after[4][64];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int found = 0, mutation = 0, members = 0, same = 0, q;
  Count *count = 0;
  for ( q = 0; q < COUNTS; ++q )
    if ( counts[q].function == r->function )
      count = &counts[q];
  if ( !count )
    return;
  ++count->calls;
  if ( count - counts >= 75 )
  {
    replay_batch7(r, count);
    return;
  }
  if ( count - counts >= 68 )
  {
    replay_batch6(r, count);
    return;
  }
  if ( count - counts >= 55 )
  {
    replay_batch5(r, count);
    return;
  }
  if ( count - counts >= 48 )
  {
    replay_batch4(r, count);
    return;
  }
  if ( count - counts >= 37 )
  {
    replay_batch3(r, count);
    return;
  }
  if ( count - counts >= 19 )
  {
    replay_batch2(r, count);
    return;
  }
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n), *c;
    a[k] = r->argument[k];
    memset(before[k], 0, sizeof(before[k])), memset(after[k], 0, sizeof(after[k]));
    if ( b )
    {
      memcpy(before[k], b, n), a[k] = (unsigned int)before[k];
      c = record_find(r->after, r->after_count, 1, k, &n);
      if ( c )
        memcpy(after[k], c, n);
      else
        memcpy(after[k], before[k], sizeof(after[k]));
    }
  }
  /* the call again on copies of its buffers (negate_fp, base_step write theirs) */
  {
    static unsigned char work[4][64];
    unsigned int w[4];
    for ( k = 0; k < 4; ++k )
      memcpy(work[k], before[k], 64), w[k] = a[k] == (unsigned int)before[k] ? (unsigned int)work[k] : a[k];
    if ( r->function == 0x0048f954 && r->argument[0] == r->argument[1] )
      w[0] = w[1];
    switch ( r->function )
    {
      case 0x00471155: case 0x00470ccd: case 0x004863f0: case 0x00486c62:
        value = (unsigned int)forward(r->function, (int)w[0], 0); break;
      case 0x004876c8: value = (unsigned int)unset_or_equal((int)w[0], (int)w[1]); break;
      case 0x00486cdc: value = (unsigned int)integer_type_of_size((int)w[0], (int)w[1]); break;
      case 0x0048f5b0: value = (unsigned int)fits_unsigned((int)w[0], (int)w[1]); break;
      case 0x0048f644: value = (unsigned int)constant_fits_width((int)w[0], (int)w[1]); break;
      case 0x0048f6e1: value = fold_to_width(w[0], (int)w[1], (int)w[2]); break;
      case 0x004884b0: value = descriptor_argument_count((void *)w[0]); break;
      case 0x004885c1: value = (unsigned int)descriptor_count_applies(w[0]); break;
      case 0x0048f850: value = (unsigned int)nonzero((unsigned int *)w[0]); break;
      case 0x0048f954: value = negate_fp((unsigned int *)w[0], (unsigned int *)w[1]); break;
      case 0x00485a2e: case 0x00485acf: case 0x00485b0e: case 0x00485a6d:
        value = (unsigned int)header_predicate(r->function, (unsigned char *)w[0]); break;
      case 0x00486a80: ccm_header_base_step((void *)w[0], (void *)w[1]); value = r->value; break;
      case 0x00487afe: value = (unsigned int)derivation_entry_count((void *)w[0]); break;
    }
    if ( value == r->value && (r->function != 0x00486a80 || !memcmp(work[1], after[1], 8))
         && (r->function != 0x0048f954 || !memcmp(work[r->argument[0] == r->argument[1] ? 1 : 0], after[0], 8)) )
      ++count->forward;
  }
  value = r->value;
  switch ( r->function )
  {
    case 0x00471155: case 0x00470ccd: case 0x004863f0: case 0x00486c62: case 0x004876c8:
    {
      InvValueSet s, other;
      int x = (int)a[r->function == 0x004876c8 ? 1 : 0], left = (int)a[0], m, alternative;
      inverse_set(r->function, (int)value, left, &s);
      found = inv_ccm_is_address_register_id_value_set_has(&s, x);
      alternative = r->function == 0x004863f0 ? (value == 4 ? 2 : 4) : r->function == 0x00486c62 ? (value == 2 ? 3 : 2) : !value;
      inverse_set(r->function, alternative, left, &other);
      mutation = !inv_ccm_is_address_register_id_value_set_has(&other, x);
      for ( k = 0; k < 4; ++k )
        if ( set_member(&s, &m) )
          ++members, same += forward(r->function, m, left) == (int)value;
      break;
    }
    case 0x00486cdc:
    {
      int is_signed = -1, low = 0, high = -1, size = (int)a[0], m;
      found = inv_integer_type_of_size((void *)value, &is_signed, &low, &high) && is_signed == (a[1] != 0) && low <= size && size <= high;
      mutation = !(inv_integer_type_of_size((char *)value == integer_headers_test + 56 ? integer_headers_test : (char *)value + 8, &is_signed, &low,
                                            &high) && is_signed == (a[1] != 0) && low <= size && size <= high);
      inv_integer_type_of_size((void *)value, &is_signed, &low, &high);
      for ( k = 0; k < 4 && low <= high; ++k )
      {
        unsigned int span = (unsigned int)high - (unsigned int)low;
        m = k == 0 ? low : k == 1 ? high : (int)((unsigned int)low + next() % ((span > 64 ? 64 : span) + 1));
        ++members, same += integer_type_of_size(m, is_signed) == (void *)value;
      }
      break;
    }
    case 0x0048f5b0:
    {
      unsigned int mask = inv_fits_unsigned((int)a[1]), m;
      found = ((a[0] & ~mask) == 0) == (value != 0);
      mutation = ((a[0] & ~mask) == 0) != (!value != 0);
      for ( k = 0; k < 4; ++k )
      {
        m = value ? next() & mask : (next() | (~mask & (1u << (next() % 32)))) ;
        if ( !value && !(m & ~mask) )
          continue;
        ++members, same += fits_unsigned((int)m, (int)a[1]) == (int)value;
      }
      break;
    }
    case 0x0048f644:
    {
      int low, high, m;
      inv_constant_fits_width((int)a[1], &low, &high);
      found = ((int)a[0] >= low && (int)a[0] <= high) == (value != 0);
      mutation = ((int)a[0] >= low && (int)a[0] <= high) != (!value != 0);
      for ( k = 0; k < 4; ++k )
      {
        m = (int)next();
        if ( value )
          m = (unsigned int)high - (unsigned int)low == 0xffffffffu ? m : (int)((unsigned int)low + (unsigned int)m % ((unsigned int)high - (unsigned int)low + 1u));
        else if ( m >= low && m <= high )
          continue;
        ++members, same += constant_fits_width(m, (int)a[1]) == (int)value;
      }
      break;
    }
    case 0x0048f6e1:
    {
      unsigned int low = 0, mask = (unsigned int)low_bit_masks_test[a[1]];
      found = inv_fold_to_width(value, (int)a[1], (int)a[2], &low) && (a[0] & mask) == low;
      mutation = !(inv_fold_to_width(value ^ 1u, (int)a[1], (int)a[2], &low) && (a[0] & mask) == low);
      if ( inv_fold_to_width(value, (int)a[1], (int)a[2], &low) )
        for ( k = 0; k < 4; ++k )
          ++members, same += fold_to_width(low | (next() & ~mask), (int)a[1], (int)a[2]) == value;
      break;
    }
    case 0x004884b0:
    {
      unsigned int care, bits, word, d[2];
      memcpy(&word, before[0] + 4, 4);
      found = inv_descriptor_argument_count(value, &care, &bits) && (word & care) == bits;
      mutation = !(inv_descriptor_argument_count(value + 1, &care, &bits) && (word & care) == bits);
      inv_descriptor_argument_count(value, &care, &bits);
      for ( k = 0; k < 4; ++k )
        d[0] = next(), d[1] = (next() & ~care) | bits, ++members, same += descriptor_argument_count(d) == value;
      break;
    }
    case 0x004885c1:
    {
      unsigned int care, bits, m;
      inv_descriptor_count_applies(&care, &bits);
      found = ((a[0] & care) == bits) == (value == 0);
      mutation = ((a[0] & care) == bits) != (value != 0);
      for ( k = 0; k < 4; ++k )
      {
        m = value ? next() : (next() & ~care) | bits;
        if ( value && (m & care) == bits )
          continue;
        ++members, same += descriptor_count_applies(m) == (int)value;
      }
      break;
    }
    case 0x0048f850:
    {
      unsigned int care[2], bits[2], w[2], m[2];
      int zero;
      memcpy(w, before[0], 8);
      inv_nonzero(care, bits);
      zero = (w[0] & care[0]) == bits[0] && (w[1] & care[1]) == bits[1];
      found = zero == (value == 0), mutation = zero != (value != 0);
      for ( k = 0; k < 4; ++k )
      {
        m[0] = value ? next() : (next() & ~care[0]) | bits[0], m[1] = value ? next() : bits[1];
        if ( value && (m[0] & care[0]) == bits[0] && (m[1] & care[1]) == bits[1] )
          continue;
        ++members, same += nonzero(m) == (int)value;
      }
      break;
    }
    case 0x0048f954:
    {
      unsigned int operand[2], m[2], back[2];
      inv_negate_fp((unsigned int *)after[0], operand);
      found = !memcmp(operand, before[1], 8) && value == operand[1];
      memcpy(m, after[0], 8), m[1] ^= 1;
      inv_negate_fp(m, operand);
      mutation = memcmp(operand, before[1], 8) != 0;
      inv_negate_fp((unsigned int *)after[0], operand);
      ++members, negate_fp(back, operand), same += !memcmp(back, after[0], 8);
      break;
    }
    case 0x00485a2e: case 0x00485acf: case 0x00485b0e: case 0x00485a6d:
    {
      unsigned int mask = header_mask(r->function);
      int c = header_class(before[0]);
      unsigned char h[8];
      found = (int)(mask >> c & 1) == (int)value;
      mutation = (int)(mask >> c & 1) != (int)!value;
      for ( k = 0; k < 4; ++k )
      {
        int member_class = (int)(next() % 32);
        if ( (int)(mask >> member_class & 1) != (int)value )
          continue;
        memset(h, 0, 8), h[0] = (unsigned char)((next() & 0xf0) | (unsigned int)(member_class & 15)), h[1] = member_class & 16 ? (unsigned char)(1 + next() % 255) : 0;
        ++members, same += header_predicate(r->function, h) == (int)value;
      }
      break;
    }
    case 0x00486a80:
    {
      InvType destination, source, wrong;
      int low, high;
      memcpy(&destination, after[1], 8);
      memcpy(&source, before[0], 8);
      {
        InvType got;
        found = inv_ccm_header_base_step(&destination, &got, &low, &high) && got.kind_qualifiers == source.kind_qualifiers
                && got.derivation_count == source.derivation_count && got.derivation_table == source.derivation_table && low <= source.derivation_index
                && source.derivation_index <= high;
        wrong = destination, wrong.derivation_count ^= 1;
        mutation = !(inv_ccm_header_base_step(&wrong, &got, &low, &high) && got.derivation_count == source.derivation_count);
        if ( inv_ccm_header_base_step(&destination, &got, &low, &high) )
          for ( k = 0; k < 4; ++k )
          {
            InvType again;
            got.derivation_index = (short)(low + (int)(next() % (unsigned int)(high - low + 1)));
            memset(&again, 0x55, 8);
            ccm_header_base_step(&got, &again);
            ++members, same += !memcmp(&again, &destination, 8);
          }
      }
      break;
    }
    case 0x00487afe:
    {
      InvType h;
      int list[2], c, negative;
      memcpy(&h, before[0], 8);
      negative = h.derivation_index < 0;
      c = inv_derivation_entry_count((int)value, h.kind_qualifiers, negative, list);
      found = (c > 0 && list[0] == h.derivation_count) || (c > 1 && list[1] == h.derivation_count);
      c = inv_derivation_entry_count((int)value + 1, h.kind_qualifiers, negative, list);
      mutation = !((c > 0 && list[0] == h.derivation_count) || (c > 1 && list[1] == h.derivation_count));
      c = inv_derivation_entry_count((int)value, h.kind_qualifiers, negative, list);
      for ( q = 0; q < c; ++q )
      {
        InvType m = h;
        m.derivation_count = (unsigned char)list[q];
        ++members, same += derivation_entry_count(&m) == (int)value;
      }
      break;
    }
  }
  count->found += found, count->mutation += mutation, count->members += members, count->members_same += same;
  if ( (!found || members != same) && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x value %x: found %d, members %d same %d\n", count->name, r->sequence, r->argument[0],
               r->arguments > 1 ? r->argument[1] : 0, r->arguments > 2 ? r->argument[2] : 0, value, found, members, same);
}

/* mode S: the whole small domains */
/* batch 27: a parsed dump node against the tree (names and leaves by their inverses) */
extern void __cdecl print_expression_tree_s(FILE *stream, InvNode *node) __asm__("FUN_00471413");
extern char *branch_condition_names_s27[23] __asm__("PTR_DAT_004abfe0");
static int dump_matches_s27(const InvDumpNode *tree, int index, const InvNode *node, int depth)
{
  char text[256];
  const InvDumpNode *t;
  int op, f, k, n, hits = 0;
  if ( !node )
    return index == -1;
  if ( index < 0 || depth > 4096 )
    return 0;
  t = &tree[index], op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_s22[op];
  if ( t->length >= (int)sizeof(text) )
    return 0;
  memcpy(text, t->text, (unsigned int)t->length), text[t->length] = 0;
  if ( f & 0x40 )
  {
    int kinds[16];
    for ( n = inv_rule_kind_name(text, kinds, 16), k = 0; k < n; ++k )
      hits |= kinds[k] == op;
    return t->shape == 2 && hits && dump_matches_s27(tree, t->left, (const InvNode *)node->left_1c, depth + 1)
           && dump_matches_s27(tree, t->right, (const InvNode *)node->right_20, depth + 1);
  }
  if ( op == 96 || op == 97 )
    return t->shape == 3 && dump_matches_s27(tree, t->left, (const InvNode *)node->left_1c, depth + 1) && dump_matches_s27(tree, t->right, (const InvNode *)node->right_20, depth + 1)
           && dump_matches_s27(tree, t->third, (const InvNode *)node->third_24, depth + 1);
  if ( f & 0x20 )
  {
    int opcodes[16], thirds[16];
    for ( n = inv_operator_name(text, opcodes, thirds, 16), k = 0; k < n; ++k )
      hits |= opcodes[k] == op && (thirds[k] < 0 || thirds[k] == (node->third_24 != 0));
    return t->shape == 1 && hits && dump_matches_s27(tree, t->left, (const InvNode *)node->left_1c, depth + 1);
  }
  if ( t->shape )
    return 0;
  switch ( op )
  {
    case 4: case 14:
      return t->form == op;
    case 5:
      return t->form == 5 && (t->value == (int)node->left_1c
                              || (node->left_1c && node->left_1c < 23 && t->value && !strcmp(branch_condition_names_s27[t->value], branch_condition_names_s27[node->left_1c])));
    case 8:
      {
        unsigned int words[2];
        int address, value, plain;
        return t->form == 0 && inv_constant_text(text, words, &address, &value, &plain) > 0;
      }
    case 9:
      return t->form == 9 && !strcmp(text, (const char *)node->left_1c + 48);
    case 10:
      if ( (int)node->left_1c == -1 )
        return t->form == 10;
      {
        InvValueSet registers;
        return t->form == 0 && inv_ccm_register_text(text, &registers) && inv_ccm_is_address_register_id_value_set_has(&registers, (int)node->left_1c);
      }
    case 12: case 13:
      return t->form == op && t->value == (int)node->right_20 && !strcmp(text, (const char *)node->left_1c + 0x30);
  }
  {
    unsigned int number;
    return t->form == 0 && inv_hex_byte_text(text, &number) == t->length && number == (unsigned int)(unsigned char)op;
  }
}

static void domains(void)
{
  int c, v, w, s, k, ok, total;
  unsigned char h[8];
  unsigned int functions[4] = {0x00485a2e, 0x00485acf, 0x00485b0e, 0x00485a6d};
  for ( k = 0, ok = 0, total = 0; k < 4; ++k )
    for ( c = 0; c < 32; ++c, ++total )
    {
      memset(h, 0, 8), h[0] = (unsigned char)c, h[1] = c & 16 ? 3 : 0;
      ok += header_predicate(functions[k], h) == (int)(header_mask(functions[k]) >> c & 1);
    }
  lib_printf("header predicates: %d classes, %d as their inverse\n", total, ok);
  {
    static const int sizes[] = {0, 1, 2, 3, 4, 5, 8, 16, -1};
    InvValueSet set;
    for ( ok = 0, total = 0, c = -40; c < 300; ++c )
      for ( k = 0; k < 9; ++k, ++total )
        inv_class_size_bytes(sizes[k], &set), ok += inv_ccm_is_address_register_id_value_set_has(&set, c) == (class_size_bytes((unsigned int)c) == sizes[k]);
    lib_printf("class_size_bytes: %d (class, size) pairs, %d as the inverse\n", total, ok);
    for ( ok = 0, total = 0, v = -40; v < 300; ++v )
      for ( k = 0; k < 7; ++k, ++total )
        inv_integer_class_of_size(k, &set), ok += inv_ccm_is_address_register_id_value_set_has(&set, v) == (integer_class_of_size(v) == k);
    lib_printf("integer_class_of_size: %d (size, class) pairs, %d as the inverse\n", total, ok);
    for ( ok = 0, total = 0, v = -40; v < 300; ++v )
      for ( s = 0; s < 2; ++s )
        for ( k = 0; k < 8; ++k, ++total )
        {
          int is_signed, low, high;
          inv_integer_type_of_size(integer_headers_test + 8 * k, &is_signed, &low, &high);
          ok += (is_signed == s && low <= v && v <= high) == (integer_type_of_size(v, s) == integer_headers_test + 8 * k);
        }
    lib_printf("integer_type_of_size: %d (size, signed, header) triples, %d as the inverse\n", total, ok);
    for ( ok = 0, total = 0, v = -40; v < 40; ++v )
      for ( w = -3; w < 40; ++w )
        for ( s = 0; s < 2; ++s, ++total )
          inv_unset_or_equal(v, s, &set), ok += inv_ccm_is_address_register_id_value_set_has(&set, w) == (unset_or_equal(v, w) == s);
    lib_printf("unset_or_equal: %d (left, right, value) triples, %d as the inverse\n", total, ok);
    for ( ok = 0, total = 0, v = -40; v < 300; ++v )
      for ( s = 0; s < 2; ++s, ++total )
        inv_ccm_is_address_register_id(s, &set), ok += inv_ccm_is_address_register_id_value_set_has(&set, v) == (ccm_is_address_register_id(v) == s);
    for ( k = 0; k < 2; ++k )
    {
      frame_pointer_mode_test = (char)k;
      for ( v = -40; v < 300; ++v )
        for ( s = 0; s < 2; ++s, ++total )
          inv_ccm_frame_offset_fit_allowed(s, &set), ok += inv_ccm_is_address_register_id_value_set_has(&set, v) == (ccm_frame_offset_fit_allowed(v) == s);
    }
    lib_printf("register ids, frame offset modes: %d (value, result) pairs, %d as the inverse\n", total, ok);
  }
  for ( ok = 0, total = 0, w = 0; w <= 32; ++w, ++total )
    ok += ((unsigned int)sign_bit_masks_test[w] & ~(unsigned int)low_bit_masks_test[w]) == 0;
  lib_printf("fold_to_width: %d widths, sign bit under the low mask at %d\n", total, ok);
  for ( ok = 0, total = 0, k = 0; k < 200000; ++k, ++total )
  {
    unsigned int x = next(), y = next(), low;
    w = (int)(next() % 33), s = (int)(next() % 2);
    c = inv_fold_to_width(fold_to_width(x, w, s), w, s, &low);
    ok += c && (x & (unsigned int)low_bit_masks_test[w]) == low
          && (inv_fold_to_width(y, w, s, &low) ? fold_to_width(y, w, s) == y : fold_to_width(y, w, s) != y);
  }
  lib_printf("fold_to_width: %d random values and words, %d as the inverse\n", total, ok);
  /* batch 2 */
  {
    InvValueSet set;
    int f, flag, requires, again;
    for ( ok = 0, total = 0, f = 0; f < 2; ++f )
      for ( flag = 0; flag < 2; ++flag )
      {
        float_rules_flag_test = (char)flag;
        for ( c = -5; c < 64; ++c )
        {
          void *rule = f ? backend_select_arm_result_rule(c, &requires) : backend_select_result_rule(c, &requires);
          for ( v = -5; v < 64; ++v, ++total )
          {
            void *other = f ? backend_select_arm_result_rule(v, &again) : backend_select_result_rule(v, &again);
            (f ? inv_backend_select_arm_result_rule : inv_backend_select_result_rule)(rule, requires, &set);
            ok += inv_ccm_is_address_register_id_value_set_has(&set, v) == (other == rule && again == requires);
          }
        }
      }
    lib_printf("backend_select_result_rule, _arm_: %d (class, class) pairs, %d as the inverse\n", total, ok);
  }
  {
    static const char *not_printed[] = {"0x5", "0x005", "0xAB", "5", "0x", "x05"};
    char text[64];
    unsigned int number, x;
    for ( ok = 0, total = 0, k = 0; k < 20000; ++k, ++total )
    {
      x = k < 300 ? (unsigned int)k : next() >> (next() % 32);
      hex_byte_text(text, (int)x);
      ok += inv_hex_byte_text(text, &number) == (int)strlen(text) && number == x;
    }
    for ( k = 0; k < 6; ++k, ++total )
      ok += inv_hex_byte_text(not_printed[k], &number) != (int)strlen(not_printed[k]);
    lib_printf("hex_byte_text: %d numbers and 6 texts never printed, %d as the inverse\n", total, ok);
  }
  {
    static const char *not_printed[] = {"1234567", "abcdef12", "0x123456", "-1234567"};
    static char printed[256];
    unsigned int number, x;
    FILE *saved;
    for ( ok = 0, total = 0, k = 0; k < 20000; ++k, ++total )
    {
      x = next() >> (next() % 32);
      saved = capture_begin(), print_hex_word(capture, (int)x), capture_end(saved, printed, sizeof(printed));
      ok += inv_print_hex_word(printed, &number) == (int)strlen(printed) && number == x;
    }
    for ( k = 0; k < 4; ++k, ++total )
      ok += inv_print_hex_word(not_printed[k], &number) < 0;
    lib_printf("print_hex_word: %d numbers and 4 texts never printed, %d as the inverse\n", total, ok);
  }
  {
    /* random lists: a push or an unlink by the compiler's own function, then the inverse
       must give the list before back (every link) */
    static InvSpillRecord pool[16];
    InvSpillRecord *head, *saved_links[16][2], *saved_head;
    int length, i, pushes = 0, pushed_back = 0, unlinks = 0, linked_back = 0;
    for ( k = 0; k < 20000; ++k )
    {
      length = (int)(next() % 9);
      head = 0;
      for ( i = length - 1; i >= 0; --i )
        pool[i].next = head, pool[i].previous = 0, head && (head->previous = &pool[i]), head = &pool[i];
      for ( i = 0; i < 16; ++i )
        saved_links[i][0] = pool[i].next, saved_links[i][1] = pool[i].previous;
      saved_head = head;
      if ( next() % 2 || !length )
      {
        spill_list_push(&pool[length], &head);
        ++pushes;
        if ( inv_spill_list_push(&pool[length], &head) && head == saved_head )
        {
          for ( i = 0; i < length && pool[i].next == saved_links[i][0] && (i == 0 || pool[i].previous == saved_links[i][1]); ++i )
            ;
          pushed_back += i == length;
        }
      }
      else
      {
        int at = (int)(next() % (unsigned int)length);
        spill_list_unlink(&pool[at], &head);
        ++unlinks;
        if ( inv_spill_list_unlink(&pool[at], &head) && head == saved_head )
        {
          for ( i = 0; i < length && pool[i].next == saved_links[i][0] && pool[i].previous == saved_links[i][1]; ++i )
            ;
          linked_back += i == length;
        }
      }
    }
    lib_printf("random spill lists: %d pushes popped back %d, %d unlinks linked back %d\n", pushes, pushed_back, unlinks, linked_back);
  }
  {
    /* every branch condition with random labels; internal labels of random numbers */
    static char printed[4096], name[64], got_label[2048];
    int condition, got, conditions_ok = 0, conditions = 0, labels_ok = 0, labels = 0;
    unsigned int number;
    FILE *saved;
    for ( k = 0; k < 23 * 200; ++k )
    {
      int c2 = k % 23;
      snprintf(name, sizeof(name), "%u", next() % 100000);
      saved = capture_begin(), emit_branch(c2, name), capture_end(saved, printed, sizeof(printed));
      got = inv_emit_branch(printed, &condition, got_label);
      ++conditions, conditions_ok += got == (int)strlen(printed) && condition == c2 && (c2 == 12 || !strcmp(got_label, name));
    }
    for ( k = 0; k < 20000; ++k )
    {
      unsigned int x = 1 + next() % 0x7ffffffe;
      saved = capture_begin(), put_internal_label(x), capture_end(saved, printed, sizeof(printed));
      ++labels, labels_ok += inv_put_internal_label(printed, &number) == (int)strlen(printed) && number == x;
    }
    lib_printf("emit_branch: %d (condition, label) pairs, %d given back; put_internal_label: %d numbers, %d given back\n", conditions, conditions_ok,
               labels, labels_ok);
  }
  {
    /* get_state, the jump pair labels, the drop region markers in a stream */
    static char stream[8192], kept[8192];
    int ok_state = 0, ok_labels = 0, labels = 0, ok_regions = 0, regions = 0, places_found = 0;
    for ( k = 0; k < 1000; ++k )
    {
      int mode = (int)next(), got;
      rule_mode_test = mode;
      got = get_state();
      rule_mode_test = 0, inv_get_state(got);
      ok_state += got == mode && rule_mode_test == mode;
    }
    for ( k = 0; k < 20000; ++k, ++labels )
    {
      int pair[2], had = (int)(next() % 2), id, ways, second = (int)(next() % 2);
      pair[0] = pair[1] = had ? (int)(1 + next() % 100000) : 0;
      internal_label_counter_test = (int)(1 + next() % 100000);
      id = second ? jump_pair_second_label(pair) : jump_pair_first_label(pair);
      ways = second ? inv_jump_pair_second_label(id) : inv_jump_pair_first_label(id);
      ok_labels += had ? (ways & 1) != 0 : (ways & 2) != 0;
    }
    for ( k = 0; k < 2000; ++k, ++regions )
    {
      int before_at, after_at, length, b[64], bn, e[64], en, q, ok;
      FILE *saved = capture_begin();
      lib_fputs("\tMOVE.L\tD0,D1\n", capture);
      before_at = begin_drop_region();
      for ( q = (int)(next() % 4); q > 0; --q )
        lib_fputs("\tADDQ.L\t#1,D0\n", capture);
      after_at = end_drop_region();
      lib_fputs("\tRTS\n", capture);
      length = capture_end(saved, stream, sizeof(stream));
      ok = inv_begin_drop_region(stream + before_at) == 4 && inv_end_drop_region(stream + after_at) == 4;
      saved = capture_begin();
      lib_fputs(stream, capture);
      keep_drop_region(before_at, after_at);
      lib_fseek(capture, 0, 2);
      capture_end(saved, kept, sizeof(kept));
      inv_keep_drop_region_places(kept, length, b, &bn, e, &en, 64);
      for ( q = 0; q < bn; ++q )
        places_found += b[q] == before_at;
      ok_regions += ok && inv_keep_drop_region(kept, length, before_at, after_at) && !memcmp(kept, stream, (unsigned int)length)
                    && !inv_keep_drop_region(kept, length, before_at, after_at);
    }
    lib_printf("get_state: %d of 1000 given back; jump pair labels: %d, the way found %d; drop regions: %d streams, markers and kept regions given back %d, places %d\n",
               ok_state, labels, ok_labels, regions, ok_regions, places_found);
  }
  {
    /* batch 4 domains: conversions, conditions, aliases (every class pair), names */
    InvValueSet set;
    int f, x, y, z, ok4 = 0, total4 = 0, aux, cc;
    unsigned int classes;
    for ( f = 0; f < 2; ++f )
    {
      float_rules_flag_test = (char)f;
      for ( x = -3; x < 40; ++x )
        for ( z = -1; z < 2; ++z )
          for ( y = -3; y < 40; ++y, ++total4 )
          {
            inv_register_class_conversion(x, z, &set);
            ok4 += inv_ccm_is_address_register_id_value_set_has(&set, y) == (register_class_conversion(x, y, 0) == z);
          }
      for ( x = 60; x < 90; ++x )
        for ( y = -3; y < 30; ++y )
          for ( z = -1; z < 2; ++z )
          {
            int w;
            inv_binary_float_conversion(x, y, z, &set);
            for ( w = -3; w < 30; ++w, ++total4 )
              ok4 += inv_ccm_is_address_register_id_value_set_has(&set, w) == (binary_float_conversion(x, y, w) == z);
          }
      for ( x = 0; x < 40; ++x )
        for ( z = 0; z < 2; ++z )
        {
          inv_unary_float_conversion(x, z, &set);
          for ( y = -3; y < 40; ++y, ++total4 )
            ok4 += inv_ccm_is_address_register_id_value_set_has(&set, y) == (unary_float_conversion(x, y) == z);
        }
      for ( cc = 'V'; cc <= '['; ++cc )
        for ( y = 0; y < 32; ++y, ++total4 )
        {
          int got_cc, result = backend_lower_condition_selector(cc, (signed char)y, &aux);
          ok4 += inv_backend_lower_condition_selector(result, &got_cc, &classes) && got_cc == cc && (classes >> y & 1);
        }
    }
    for ( x = -3; x < 40; ++x )
      for ( z = 0; z < 2; ++z )
        if ( inv_chkalias(x, z, &set) )
          for ( y = 1; y <= 31; y = y == 21 ? 31 : y + 1, ++total4 )
            ok4 += inv_ccm_is_address_register_id_value_set_has(&set, y) == (chkalias(x, y) == z);
    for ( x = -100; x < 100; ++x, ++total4 )
    {
      int low, high;
      ok4 += inv_condition_rule_list(condition_rule_list(x), &low, &high) && low <= x && x <= high;
    }
    lib_printf("conversions, conditions, aliases, rule lists: %d (argument, value) cases, %d as the inverse\n", total4, ok4);
  }
  {
    static char name[40], member[8];
    unsigned short sums[300];
    int c, q, hit, names_ok = 0, members_ok = 0, h;
    for ( k = 0; k < 20000; ++k )
    {
      unsigned int sum = 0, length = 1 + next() % 30;
      for ( q = 0; q < (int)length; ++q )
        name[q] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789"[next() % 63];
      name[length] = 0;
      for ( q = 0; q < (int)length; ++q )
        sum = (sum * 8 + (unsigned int)name[q]) & 0xffff;
      h = identifier_hash(name);
      c = inv_identifier_hash(h, sums, 300);
      for ( q = 0, hit = 0; q < c; ++q )
        hit |= sums[q] == sum;
      names_ok += hit;
      members_ok += inv_identifier_hash_member(sums[next() % (unsigned int)c], member) && identifier_hash(member) == h;
    }
    lib_printf("identifier_hash: 20000 random names, their sum among the inverse's %d, members of the same hash %d\n", names_ok, members_ok);
  }
  {
    /* batch 5: random doubles, floats, records, word pairs, products, keys */
    static const unsigned int specials[][2] = {{0, 0}, {0x80000000u, 0}, {0x7ff00000u, 0}, {0xfff00000u, 0}, {0x7ff80000u, 0}, {0x7ff00000u, 1},
                                               {0x000fffffu, 0xffffffffu}, {0x00000000u, 1}, {0x00100000u, 0}, {0x3ff00000u, 0}, {0x7fefffffu, 0xffffffffu}};
    int ok_decode = 0, ok_scalar = 0, ok_encode = 0, encode_out = 0, ok_encode_members = 0, encode_members = 0, ok_scalar_encode = 0, ok_scalar_members = 0;
    int ok_shift = 0, ok_shift_members = 0, shift_members = 0, ok_left = 0, ok_left_members = 0, left_members = 0, ok_add = 0, ok_mul = 0, ok_clz = 0;
    int ok_compare = 0, ok_compare_members = 0, compare_members = 0, ok_power = 0, ok_warning = 0, warnings = 0, q, c, scalar_records = 0, scalar_members = 0;
    InvEncodeFamily f[8];
    for ( k = 0; k < 40000; ++k )
    {
      unsigned int d[2], got[2], w;
      InvRecord16 record, member;
      if ( k < 11 )
        d[0] = specials[k][0], d[1] = specials[k][1];
      else
        d[0] = next() ^ next() << 7, d[1] = next() ^ next() << 9;
      if ( k % 7 == 1 )
        d[0] = (d[0] & 0x800fffffu) | (k % 3 ? 0x7ff00000u : 0);   /* NaN / infinity / denormal patterns */
      memset(&record, 0x5a, sizeof(record));
      ccm_decode_fp(&record, d);
      ok_decode += inv_ccm_decode_fp(&record, got) && got[0] == d[0] && got[1] == d[1];
      w = d[0];
      memset(&record, 0xa5, sizeof(record));
      ccm1q_decode_scalar(&record, &w);
      ok_scalar += inv_ccm1q_decode_scalar(&record, got) && got[0] == w;
      /* encode: a random record */
      record.hi = next() ^ next() << 5, record.lo = next() ^ next() << 3, record.exponent = (short)((int)(next() % 2300) - 1150);
      record.flags = next() & 0xf, record.reserved = 0;
      if ( k % 5 == 0 )
        record.hi &= 0xff, record.lo &= next() % 2 ? 0 : 0x7ff;
      if ( k % 11 == 0 )
        record.hi &= 0xc00007ffu, record.lo &= 0x7ff;   /* zero NaN mantissas */
      got[0] = got[1] = 0;
      ccm1q_encode_pair(got, &record);
      if ( !(record.flags & 0xe) && (record.hi || record.lo) && record.exponent != -1022 && (record.exponent < -1023 || record.exponent > 1024) )
        ++encode_out;   /* (outside the inverted exponents) */
      else
      {
        c = inv_ccm1q_encode_pair(got, f);
        ok_encode += families_hold(f, c, &record);
        for ( q = 0; q < c; ++q )
        {
          unsigned int again[2] = {0, 0};
          family_member(&f[q], &member);
          ccm1q_encode_pair(again, &member);
          ++encode_members, ok_encode_members += again[0] == got[0] && again[1] == got[1];
        }
      }
      if ( !(record.flags & 0xe) && record.hi && record.exponent != -126 && (record.exponent < -127 || record.exponent > 128) )
        ;
      else
      {
        unsigned int fw = 0, again = 0;
        ccm1q_encode_scalar(&fw, &record);
        c = inv_ccm1q_encode_scalar(fw, f);
        ++scalar_records, ok_scalar_encode += families_hold(f, c, &record);
        for ( q = 0; q < c; ++q )
          family_member(&f[q], &member), ccm1q_encode_scalar(&again, &member), ++scalar_members, ok_scalar_members += again == fw;
      }
    }
    lib_printf("decode_fp: 40000 doubles given back %d; decode_scalar: 40000 floats given back %d\n", ok_decode, ok_scalar);
    lib_printf("encode_pair: %d records in their families %d (%d outside the exponents), %d family members encode the same %d; encode_scalar: %d records in their families %d, %d members the same %d\n",
               40000 - encode_out, ok_encode, encode_out, encode_members, ok_encode_members, scalar_records, ok_scalar_encode, scalar_members, ok_scalar_members);
    for ( k = 0; k < 40000; ++k )
    {
      unsigned int high = next() ^ next() << 11, low = next() ^ next() << 13, h, l, fill = next() % 3 ? 0 : 1 + next() % 4;
      int count2 = (int)(next() % 74) - 3, v, v2;
      InvWordPair p;
      h = high, l = low, v = sds_shift(&h, &l, count2, (int)(fill & 1));
      if ( inv_sds_shift(h, l, count2, (int)(fill & 1), v, &p) && pair_holds(&p, high, low) )
        ++ok_shift;
      for ( q = 0; q < 2; ++q )
      {
        unsigned int h2 = p.high | (next() & p.high_free), l2 = p.low | (next() & p.low_free);
        v2 = sds_shift(&h2, &l2, count2, (int)(fill & 1));
        ++shift_members, ok_shift_members += v2 == v && h2 == h && l2 == l;
      }
      h = high, l = low, v = sds_shift_left(&h, &l, count2, fill);
      if ( inv_sds_shift_left(h, l, count2, fill, v, &p) && pair_holds(&p, high, low) )
        ++ok_left;
      for ( q = 0; q < 2; ++q )
      {
        unsigned int h2 = p.high | (next() & p.high_free), l2 = p.low | (next() & p.low_free);
        v2 = sds_shift_left(&h2, &l2, count2, fill);
        ++left_members, ok_left_members += v2 == v && h2 == h && l2 == l;
      }
      {
        unsigned int w[4], x, y;
        w[0] = high, w[1] = low, w[2] = next() ^ next() << 3, w[3] = next() ^ next() << 5;
        v = add64(&w[0], &w[1], &w[2], &w[3]);
        ok_add += inv_add64(w[0], w[1], w[2], w[3], v, &x, &y) && x == high && y == low;
        w[0] = high, v = add32_carry(&w[0], &w[3]);
        ok_add += inv_add32_carry(w[0], w[3], v, &x) && x == high;
        w[2] = high, w[3] = k % 9 ? low : 0;
        multiply32(&w[0], &w[1], &w[2], &w[3]);
        ok_mul += ((unsigned long long)w[0] << 32 | w[1]) == (unsigned long long)high * w[3]
                  && ((v = inv_multiply32(w[0], w[1], w[3], &x)) == 2 || (v == 1 && x == high));
        {
          unsigned int lo2, hi2;
          int z, word_zero;
          unsigned int word = k % 13 ? high >> (next() % 32) : 0;
          z = leading_zero_count(word);
          ok_clz += inv_leading_zero_count(z, &lo2, &hi2, &word_zero) && ((word >= lo2 && word <= hi2) || (word_zero && !word));
        }
      }
    }
    lib_printf("sds_shift: 40000 given back %d, members %d the same %d; sds_shift_left: given back %d, members %d the same %d\n", ok_shift, shift_members,
               ok_shift_members, ok_left, left_members, ok_left_members);
    lib_printf("add64 + add32_carry: 80000 given back %d; multiply32: 40000 products exact and given back %d; leading_zero_count: 40000 given back %d\n", ok_add,
               ok_mul, ok_clz);
    for ( k = 0; k < 40000; ++k )
    {
      unsigned int x[2], y[2], m[2];
      long long low[4], high[4];
      int r2, way;
      x[0] = k < 121 ? specials[k % 11][0] : next() ^ next() << 7, x[1] = k < 121 ? specials[k % 11][1] : next();
      y[0] = k < 121 ? specials[k / 11][0] : (k % 4 ? next() ^ next() << 7 : x[0]), y[1] = k < 121 ? specials[k / 11][1] : (k % 4 ? next() : x[1] ^ (next() & 3));
      r2 = ccm_compare_fp(x, y);
      way = inv_ccm_compare_fp(y, r2, low, high);
      ok_compare += compare_holds(way, low, high, x);
      if ( way > 0 )
        key_words(compare_member(way, low, high), m), ++compare_members, ok_compare_members += ccm_compare_fp(m, y) == r2;
    }
    lib_printf("compare_fp: 40000 pairs, a among the inverse's %d; %d sampled keys compare the same %d\n", ok_compare, compare_members, ok_compare_members);
    for ( k = 0; k < 20000; ++k )
    {
      int number = k < 64 ? k - 2 : k % 5 ? (int)(next() >> (next() % 31)) : (int)next(), low, high, way;
      power_state_test[0] = power_state_test[1] = power_state_test[2] = power_state_test[3] = (int)next();
      power_of_two(number);
      way = inv_power_of_two(&low, &high);
      ok_power += way == 1 ? low <= number && number <= high : way == 2 && !(number >= low && number <= high);
    }
    for ( k = 0; k < 64; ++k )
    {
      unsigned int mask = next() ^ next() << 16;
      int b;
      enabled_warning_classes_test = (int)mask;
      for ( b = 0; b < 256; ++b, ++warnings )
      {
        unsigned char message[2];
        message[0] = (unsigned char)b, message[1] = 0;
        ok_warning += inv_warning_class_enabled_first_byte(inv_warning_class_enabled(), warning_class_enabled(message), b);
      }
    }
    lib_printf("power_of_two: 20000 numbers among the inverse's %d; warning_class_enabled: %d (mask, first byte) as the inverse %d\n", ok_power, warnings,
               ok_warning);
  }
  {
    /* batch 6: hex slots, warning_enabled, the end of a saved context, jump labels */
    static char stream[8192], printed[4096], label[2048], suffix[128];
    unsigned int number;
    int ok_slots = 0, ok_warning2 = 0, warnings2 = 0, ok_end = 0, ends = 0, ok_jumps = 0, jumps = 0, b, q;
    for ( k = 0; k < 3000; ++k )
    {
      int x = (int)(next() >> (next() % 32));
      ok_slots += inv_hex_text_slot_a(hex_text_slot_a(x), &number) && number == (unsigned int)x;
      ok_slots += inv_hex_text_slot_b(hex_text_slot_b(x), &number) && number == (unsigned int)x;
      ok_slots += inv_hex_text_slot_c(hex_text_slot_c(x), &number) && number == (unsigned int)x;
    }
    for ( k = 0; k < 64; ++k )
    {
      enabled_warning_classes_test = (int)(next() ^ next() << 16);
      for ( b = 0; b < 256; ++b )
        for ( q = 0; q < 3; ++q, ++warnings2 )
        {
          unsigned char message[2];
          InvValueSet set;
          int forced = q == 0 ? 0 : q == 1 ? 1 : (int)next(), v;
          message[0] = (unsigned char)b, message[1] = 0;
          v = warning_enabled(forced, (const char *)message);
          inv_warning_enabled(message, v, &set);
          ok_warning2 += inv_ccm_is_address_register_id_value_set_has(&set, forced);
        }
    }
    for ( k = 0; k < 2000; ++k, ++ends )
    {
      int begin_at, end_at, length, bs[64], bn, es[64], en, pending = (int)(next() % 64), emitted = (int)(next() % 1000), ways, q2, hit = 0;
      FILE *saved = capture_begin();
      lib_fputs("\tMOVE.L\tD0,D1\n", capture);
      begin_at = begin_drop_region();
      lib_fputs("\tADDQ.L\t#4,A7\n", capture);
      end_at = end_drop_region();
      lib_fputs("\tRTS\n", capture);
      length = capture_end(saved, stream, sizeof(stream));
      stack_pop_state_test[0] = pending, stack_pop_state_test[1] = k % 3 ? begin_at : 0, stack_pop_state_test[2] = end_at, emitted_stack_pop_bytes_test = emitted;
      saved = capture_begin();
      lib_fputs(stream, capture);
      backend_end_saved_codegen_context();
      lib_fseek(capture, 0, 2);
      capture_end(saved, stream, sizeof(stream));
      ways = inv_backend_end_saved_codegen_context(stream, length, bs, &bn, es, &en, 64);
      if ( k % 3 )
      {
        for ( q2 = 0; q2 < bn; ++q2 )
          hit |= bs[q2] == begin_at;
        ok_end += (ways & 2) && hit && emitted_stack_pop_bytes_test == emitted + pending;
      }
      else
        ok_end += (ways & 1) && stack_pop_state_test[0] == pending && stack_pop_state_test[2] == end_at;
    }
    for ( k = 0; k < 4000; ++k, ++jumps )
    {
      int condition = k % 23, c, splits[16], hit = 0, section_before = (int)(next() % 2), q3;
      unsigned int x = 1 + next() % 5000;
      int length = (int)(next() % 8);
      for ( q3 = 0; q3 < length; ++q3 )
        suffix[q3] = "0123456789AB_xy"[next() % 15];
      suffix[length] = 0;
      current_section_inst = section_before;
      {
        FILE *saved = capture_begin();
        emit_jump_to_label(condition, x, suffix);
        capture_end(saved, printed, sizeof(printed));
      }
      c = inv_emit_jump_to_label(printed, section_before, &condition, label, splits, 16);
      if ( c == -2 )
        hit = k % 23 == 12;
      for ( q3 = 0; q3 < c; ++q3 )
      {
        char digits[64];
        memcpy(digits, label, (unsigned int)splits[q3]), digits[splits[q3]] = 0;
        hit |= inv_gensym(digits, &number) == 0 && number == x && !strcmp(label + splits[q3], suffix);
      }
      ok_jumps += hit;
    }
    lib_printf("hex slots: 9000 given back %d; warning_enabled: %d (mask, byte, forced) as the inverse %d; end of a saved context: %d given back %d; emit_jump_to_label: %d (condition, number, suffix) among the splits %d\n",
               ok_slots, warnings2, ok_warning2, ends, ok_end, jumps, ok_jumps);
  }
  {
    /* batch 7: synthetic headers (tables, descriptors) through the header predicates and
       codes; random words through leading_zeros64 and normalize64; class pairs */
    static int table[64];
    static unsigned char descriptor[64];
    InvHeaderShape shapes[4];
    int ok_shapes = 0, shapes_total = 0, ok_field = 0, fields = 0, ok_lz = 0, ok_norm = 0, ok_merge = 0, merges = 0, complement, n2, q;
    for ( k = 0; k < 40000; ++k )
    {
      InvType h;
      int kind = (int)(next() % 6), v;
      memset(table, 0, sizeof(table)), memset(descriptor, 0, sizeof(descriptor));
      h.kind_qualifiers = (unsigned char)next(), h.derivation_count = (unsigned char)(next() % 4), h.derivation_index = (short)(next() % 3), h.derivation_table = table;
      if ( next() % 4 == 0 )
        h.derivation_index = (short)-(int)(next() % 5);
      table[2 * h.derivation_index + (h.derivation_index < 0 ? 0 : 0)] = 0;
      if ( h.derivation_index >= 0 )
        table[2 * h.derivation_index] = kind == 5 ? (int)(next() & 0x1f) : (int)"\0\1\2\3\4"[kind], table[2 * h.derivation_index + 1] = (int)descriptor;
      table[2 * 1] = (int)(next() % 3), table[2 * 2] = 0;
      descriptor[4] = (unsigned char)next();
      v = header_is_pointer_s(&h), n2 = inv_header_is_pointer(v, shapes, &complement), ok_shapes += inv_header_is_pointer_shapes_hold(shapes, n2, complement, &h), ++shapes_total;
      v = header_is_scalar_s(&h), n2 = inv_header_is_scalar(v, shapes, &complement), ok_shapes += inv_header_is_pointer_shapes_hold(shapes, n2, complement, &h), ++shapes_total;
      v = header_is_byte_pointer_s(&h), n2 = inv_header_is_byte_pointer(v, shapes, &complement), ok_shapes += inv_header_is_pointer_shapes_hold(shapes, n2, complement, &h), ++shapes_total;
      if ( h.derivation_count && h.derivation_index >= 0 && table[2 * h.derivation_index] == 2 )
        v = isfcncd(&h), n2 = inv_isfcncd(v, shapes, &complement), ok_shapes += inv_header_is_pointer_shapes_hold(shapes, n2, complement, &h), ++shapes_total;
      v = type_base_code_s(&h), n2 = inv_type_base_code(v, shapes);
      ok_shapes += n2 == -1 ? inv_type_base_code_256(ccm_derivation_kind_s(&h)) : n2 > 0 && inv_header_is_pointer_shapes_hold(shapes, n2, 0, &h), ++shapes_total;
      /* a bit field: the mode word's low byte the width */
      if ( h.derivation_index >= 0 && h.derivation_count )
      {
        InvFieldWidths pairs[2];
        int code, width = (int)(next() % 40), hit = 0, bit = h.kind_qualifiers & 0x20, raw = (int)"\2\3\4\5\6\7\11\13"[next() % 8], promoted, ub;
        unsigned int field_codes;
        table[2 * h.derivation_index + 1] = width | (int)(next() & 0xffffff00u);
        code = bit_field_kind_code(&h);
        for ( n2 = inv_bit_field_kind_code(code, pairs), q = 0; q < n2; ++q )
          hit |= pairs[q].low <= width && width <= pairs[q].high && (pairs[q].unsigned_bit < 0 || pairs[q].unsigned_bit == bit);
        ++fields, ok_field += hit;
        promoted = integer_promotion_code_s(&h, raw);
        ++fields, ok_field += inv_integer_promotion_code(raw, promoted, &ub, &field_codes)
                              && (raw == 11 ? (field_codes >> ((code & 15) + (code & 0x20 ? 8 : 0)) & 1) != 0 : (ub < 0 || ub == bit));
      }
    }
    for ( k = 0; k < 40000; ++k )
    {
      unsigned int high = k % 5 ? next() >> (next() % 32) : 0, low = next() >> (next() % 32), hl, hh, ll, lh, h2, l2, h3, l3;
      int both, z;
      if ( k % 7 == 0 )
        high = 0, low = k % 14 ? low : 0;
      z = leading_zeros64(high, low);
      ok_lz += inv_leading_zeros64(z, &hl, &hh, &ll, &lh, &both) && ((high >= hl && high <= hh && low >= ll && low <= lh) || (both && !high && !low));
      h2 = high, l2 = low, z = normalize64(&h2, &l2);
      ok_norm += inv_normalize64(h2, l2, z, &h3, &l3) && h3 == high && l3 == low;
    }
    for ( k = 0; k < 40; ++k )
      for ( q = 1; q <= 31; q = q == 21 ? 31 : q + 1 )
      {
        InvValueSet set;
        int first = k < 23 ? k : (int)(next() % 32), v;
        if ( first && !(first == (int)alias_class_a_test || first == (int)alias_class_b_test || first == 19) && !inv_chkalias(first, 1, &set) )
          continue;   /* (chkalias's domain) */
        v = alias_class_merge(first, q);
        inv_alias_class_merge(first, v, &set);
        ++merges, ok_merge += inv_ccm_is_address_register_id_value_set_has(&set, q);
      }
    lib_printf("header shapes and codes: %d synthetic headers through the predicates %d; bit field / promotion codes %d given back %d; leading_zeros64 40000 %d; normalize64 40000 %d; alias_class_merge %d pairs %d\n",
               shapes_total, ok_shapes, fields, ok_field, ok_lz, ok_norm, merges, ok_merge);
  }
  {
    /* batch 8: the template expansion's helpers on synthetic inputs */
    static char text[256], edited[256], printed[512], name[64];
    static int entry[32];
    static const char *fragments[] = {"(A6)", "D0", "-4(A6)", "(&b&)", "_sym", "(A7)+", "8(A6,D0.L)", "_x+4", "%D1", "0x10(A5)", ")(", ""};
    static const char *sources[] = {"$m", "+4", "*$m+2", "", "$m$m"};
    int ok_lsb = 0, ok_skip = 0, skips = 0, ok_labels8 = 0, ok_disp = 0, disps = 0, ok_addr = 0, addrs = 0, refused_addr = 0, ok_sym = 0, q, n2;
    unsigned int number;
    for ( k = 0; k < 40000; ++k )
    {
      unsigned int care, bits, w = k % 33 ? next() << (next() % 32) : 0;
      int i2 = ccm_lowest_set_bit((int)w);
      ok_lsb += inv_ccm_lowest_set_bit(i2, &care, &bits) && (w & care) == bits;
    }
    for ( k = 0; k < 20000; ++k, ++skips )
    {
      const char *earliest, *latest;
      int length = (int)(next() % 30), wanted = k % 3 ? "ZNCI"[next() % 4] : 0, start;
      for ( q = 0; q < length; ++q )
        text[q] = "ab$ZN{}C1"[next() % 9];
      text[length] = 0;
      start = length ? (int)(next() % (unsigned int)(length + 1)) : 0;
      {
        unsigned char *r2 = ccm_skip_fragment((unsigned char *)text + start, wanted);
        ok_skip += inv_ccm_skip_fragment(text, (const char *)r2, wanted, &earliest, &latest) && earliest <= text + start && text + start <= latest
                   && (const char *)ccm_skip_fragment((unsigned char *)earliest, wanted) == (const char *)r2
                   && (const char *)ccm_skip_fragment((unsigned char *)latest, wanted) == (const char *)r2;
      }
    }
    for ( k = 0; k < 20000; ++k )
    {
      unsigned int x = 1 + next() % 0x7ffffffe;
      FILE *saved;
      ok_labels8 += inv_gensym_stmt(gensym_stmt(x), &number) == 0 && number == x;
      saved = capture_begin(), put_stmt_label(x), capture_end(saved, printed, sizeof(printed));
      ok_labels8 += inv_put_stmt_label(printed, &number) == (int)strlen(printed) && number == x;
      saved = capture_begin(), put_stmt_label_line(x), capture_end(saved, printed, sizeof(printed));
      ok_labels8 += inv_put_stmt_label_line(printed, &number) == 0 && number == x;
    }
    for ( k = 0; k < 20000; ++k )
    {
      const char *f = fragments[k % 12];
      int displacement = (int)(next() % 3 ? next() % 300 : next()), length;
      char *cursor;
      strcpy(text, f), strcpy(edited, f);
      cursor = edited + strlen(edited);
      ccm_edit_displacement(displacement, edited, &cursor, (unsigned int)(edited + sizeof(edited) - 1));
      length = (int)(cursor - edited), edited[length] = 0;
      ++disps, ok_disp += inv_ccm_edit_displacement(displacement, edited, length) >= 0 && !strcmp(edited, text);
      {
        const char *s = sources[k % 5];
        unsigned int c2;
        strcpy(edited, f);
        c2 = (unsigned int)(edited + strlen(edited));
        ccm_edit_address_fragment((char *)s, (int)strlen(s), edited, &c2, (unsigned int)(edited + sizeof(edited) - 1));
        length = (int)((char *)c2 - edited), edited[length] = 0;
        n2 = inv_ccm_edit_address_fragment(s, (int)strlen(s), edited, length);
        ++addrs, ok_addr += n2 >= 0 && !strcmp(edited, text);
        if ( strchr(f, '%') && strlen(s) )
          strcpy(edited, f), refused_addr += inv_ccm_edit_address_fragment("q", 1, edited, (int)strlen(edited)) < 0;
      }
    }
    for ( k = 0; k < 6000; ++k )
    {
      InvSymbolText ways;
      unsigned int x = 1 + next() % 100000;
      const char *got;
      memset(entry, 0, sizeof(entry));
      entry[3] = k % 3 ? (int)x : 0, entry[2] = k % 3 == 2 ? 4 : 0;
      snprintf(name, sizeof(name), "sym%u", x), strcpy((char *)entry + 48, name);
      got = (const char *)ccm_symbol_text((int)entry);
      inv_ccm_symbol_text(got, &ways);
      ok_sym += (entry[2] & 2) && (k % 3 == 0 ? ways.own && !strcmp(got, name) : k % 3 == 2 ? ways.stmt_numbered && ways.stmt_number == x : ways.numbered && ways.number == x);
    }
    lib_printf("lowest_set_bit 40000 %d; skip_fragment %d starts within %d (ends reached); stmt labels 60000 %d; edit_displacement %d given back %d; edit_address_fragment %d given back %d (texts missing after '%%' refused %d); symbol_text 6000 %d\n",
               ok_lsb, skips, ok_skip, ok_labels8, disps, ok_disp, addrs, ok_addr, refused_addr, ok_sym);
  }
  {
    /* batch 10: enum_kind_code's sizes (the descriptor size through integer_class_of_size) */
    int ok_enum = 0, enums = 0, size;
    for ( size = -4; size < 40; ++size, ++enums )
    {
      InvValueSet sizes;
      int code = integer_class_of_size(size);
      inv_enum_kind_code(code ? code : 4, &sizes);
      ok_enum += inv_ccm_is_address_register_id_value_set_has(&sizes, size);
    }
    lib_printf("enum_kind_code: %d sizes among their code's %d\n", enums, ok_enum);
  }
  {
    /* batch 12: random floats through convert_scalar_to_pair */
    int ok_convert = 0, k2, q;
    for ( k2 = 0; k2 < 40000; ++k2 )
    {
      unsigned int w = k2 < 8 ? (unsigned int[]){0, 0x80000000u, 0x7f800000u, 0xff800000u, 0x7fc00000u, 0xffc00000u, 0x00000001u, 0x7f800001u}[k2] : next() ^ next() << 9, d[2], f[2];
      int n2;
      if ( k2 % 9 == 1 )
        w = (w & 0x807fffffu) | (k2 % 2 ? 0x7f800000u : 0);
      convert_scalar_to_pair_s(d, &w);
      n2 = inv_ccm1q_convert_scalar_to_pair(d, f);
      for ( q = 0; q < n2 && f[q] != w; ++q )
        ;
      ok_convert += q < n2;
    }
    lib_printf("convert_scalar_to_pair: 40000 floats among the inverse's %d\n", ok_convert);
  }
  {
    /* batch 13: every chkcon kind over constants near its edges and random ones, the
       adjusted kinds for char/short/int headers */
    static const unsigned char kinds_of_header[3] = {2, 3, 4};
    int ok_chkcon = 0, total_chkcon = 0, kind, h, k2;
    for ( h = 0; h < 3; ++h )
    {
      InvType header;
      int size;
      memset(&header, 0, sizeof(header)), header.kind_qualifiers = kinds_of_header[h];
      size = class_size_bytes((unsigned int)backend_type_class_s(&header));
      for ( kind = 1; kind <= 51; ++kind )
      {
        InvConstantSet s;
        if ( kind > 26 && kind < 31 )
          continue;
        for ( k2 = 0; k2 < 400; ++k2, ++total_chkcon )
        {
          int c = k2 < 80 ? k2 - 40 : k2 < 120 ? (int)(0xffffff00u + (unsigned int)(k2 - 80) * 7) : k2 < 160 ? 1 << (k2 % 32) : k2 < 200 ? ~(1 << (k2 % 32)) : (int)next(), v;
          v = chkcon_s(c, kind, &header);
          ok_chkcon += inv_chkcon(kind, size, v, &s) >= 0 && inv_chkcon_constant_set_has(&s, c);
        }
      }
    }
    lib_printf("chkcon: %d (kind, header, constant) cases among the inverse's %d\n", total_chkcon, ok_chkcon);
  }
  {
    /* batch 15: doubles narrowed to floats (Phase 3: record exponents -157..-127, rounding
       carries and denormal doubles now in; NaNs outside), their records through
       round_to_float; members of the pieces narrowed again */
    static InvDoublePiece pieces[512];
    static InvEncodeFamily families[256];
    int ok_narrow = 0, narrows = 0, ok_round = 0, members2 = 0, members_same = 0, k2, q, n2;
    for ( k2 = 0; k2 < 30000; ++k2 )
    {
      unsigned int d[2], w = 0, hi;
      int e = k2 % 7 == 0 ? (int)(next() % 866) : k2 % 7 == 1 ? 1151 + (int)(next() % 896) : k2 % 7 == 2 ? 866 + (int)(next() % 31)
                                                                                                   : 897 + (int)(next() % 254);
      InvRecord16 record, saved;
      d[0] = (next() & 0x800fffffu) | (unsigned int)e << 20, d[1] = next();
      if ( k2 % 5 == 3 )
        d[0] |= 0xfffffu, d[1] |= 0xf0000000u;   /* (the hi word from 0xffffff80: the carries) */
      if ( k2 % 11 == 0 )
        d[0] &= 0x80000000u, d[1] = 0;   /* (zeros) */
      if ( k2 % 13 == 0 )
        d[0] = (d[0] & 0x80000000u) | 0x7ff00000u, d[1] = 0;   /* (infinities) */
      memset(&record, 0, sizeof(record));
      ccm_decode_fp(&record, d);
      hi = record.hi;   /* (Phase 3: the shifts below -126 and the carries in, shift_word_right restored) */
      (void)hi;
      ccm_narrow_float_encoding_s(&w, d);
      ++narrows;
      n2 = inv_ccm_narrow_float_encoding(w, pieces, 512);
      ok_narrow += inv_ccm_narrow_float_encoding_pieces_hold(pieces, n2, d);
      saved = record;
      round_to_float_s(&w, &record);
      ok_round += families_hold(families, inv_round_to_float(w, families, 256), &saved);
      for ( q = 0; q < 2 && n2; ++q )
      {
        const InvDoublePiece *pc = &pieces[next() % (unsigned int)n2];
        unsigned int m[2], w2 = 0;
        InvRecord16 r2;
        if ( pc->interval )
          key_words(pc->low + (long long)(((unsigned long long)next() << 32 | next()) % (unsigned long long)(pc->high - pc->low + 1)), m);
        else
          m[0] = (next() & ~pc->care[0]) | pc->bits[0], m[1] = (next() & ~pc->care[1]) | pc->bits[1];
        memset(&r2, 0, sizeof(r2)), ccm_decode_fp(&r2, m);
        if ( r2.flags & 0xc )
          continue;   /* (NaNs are not in the pieces: a member there would mean a wrong piece) */
        ccm_narrow_float_encoding_s(&w2, m);
        ++members2, members_same += w2 == w;
      }
    }
    lib_printf("narrow_float: %d doubles among the inverse's %d, their records among round_to_float's %d; %d piece members narrow the same %d\n", narrows,
               ok_narrow, ok_round, members2, members_same);
  }
  {
    /* batch 16: float constants printed (sections, sizes 4, 8 and others, both word orders);
       the text read back: the section, size and words (a float's narrowed word, its double
       among the pieces); a digit more refused or another constant */
    static InvDoublePiece pieces[512];
    static char printed[512];
    int ok = 0, cases = 0, refused = 0, k2, saved_order = low_word_first_s, misses_float = 0;
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      unsigned int d[2], w = 0, got[2] = {0, 0};
      int size = k2 % 4 == 0 ? 4 : k2 % 4 == 1 ? 8 : k2 % 4 == 2 ? 0 : 1 + (int)(next() % 16);
      int section = (int)(next() % 2), section_before = (int)(next() % 2), got_section, got_size, n2, length, good;
      InvRecord16 record;
      d[0] = (next() & 0x800fffffu) | (unsigned int)(897 + (int)(next() % 254)) << 20, d[1] = next();
      if ( size == 4 )
      {
        memset(&record, 0, sizeof(record)), ccm_decode_fp(&record, d);
        if ( record.hi >= 0xffffff80u && record.exponent <= 127 && !(record.hi == 0xffffff80u && record.exponent == 127) && !(record.flags & 0xe) )
          continue;   /* (a carry: the trap stub) */
        ccm_narrow_float_encoding_s(&w, d);
      }
      low_word_first_s = (char)(next() % 2);
      current_section_inst = section_before;
      {
        FILE *saved = capture_begin();
        emit_float_constant_s(section, d, size);
        length = capture_end(saved, printed, sizeof(printed) - 2);
      }
      ++cases;
      good = inv_emit_float_constant(printed, section_before, &got_section, &got_size, got) > 0 && got_section == section;
      if ( size == 4 )
      {
        n2 = inv_ccm_narrow_float_encoding(got[0], pieces, 512);
        good = good && got_size == 4 && got[0] == w && inv_ccm_narrow_float_encoding_pieces_hold(pieces, n2, d);
      }
      else if ( size == 8 )
        good = good && got_size == 8 && got[0] == d[0] && got[1] == d[1];
      else
        good = good && !got_size;
      ok += good;
      if ( !good && getenv("INV_FLOAT_MISS") && ++misses_float < 12 )
        lib_printf("miss size %d section %d before %d order %d: [%s] got %d section %d size %d words %08x %08x (w %08x d %08x %08x)\n", size, section, section_before,
                   low_word_first_s, printed, inv_emit_float_constant(printed, section_before, &got_section, &got_size, got), got_section, got_size, got[0], got[1], w, d[0], d[1]);
      if ( length > 0 )
      {
        printed[length - 1] = '7', printed[length] = '\n', printed[length + 1] = 0;
        refused += !(inv_emit_float_constant(printed, section_before, &got_section, &got_size, got) > 0 && got_section == section
                     && (size == 4 ? got_size == 4 && got[0] == w : size == 8 ? got_size == 8 && got[0] == d[0] && got[1] == d[1] : !got_size));
      }
    }
    low_word_first_s = (char)saved_order;
    lib_printf("emit_float_constant: %d constants printed, read back %d, a digit more refused %d\n", cases, ok, refused);
  }
  {
    fflush(0);
    /* batch 17: high halves of products (the y interval holds y, its ends give the same
       half, one past them not); type dump lines read back (header address, class, flag
       word, qualifiers, name and indent), an address digit changed refused */
    int ok_mul = 0, ends_same = 0, past_refused = 0, k2, misses = 0;
    for ( k2 = 0; k2 < 40000; ++k2 )
    {
      unsigned int x[2] = {next(), next()}, y[2] = {next(), next()}, h[2], g[2];
      unsigned long long low, high, yy;
      int value, got;
      if ( k2 % 7 == 0 )
        x[0] = 0, y[0] >>= next() % 32;
      if ( k2 % 11 == 0 )
        x[0] |= 0x80000000u, y[0] |= 0x80000000u;
      value = multiply_mantissas_s(&h[0], &h[1], x[0], x[1], y[0], y[1]);
      yy = (unsigned long long)y[0] << 32 | y[1];
      got = inv_ccm_multiply_mantissas(h[0], h[1], x[0], x[1], value, &low, &high);
      ok_mul += got && low <= yy && yy <= high;
      if ( !(got && low <= yy && yy <= high) && ++misses < 6 )
        lib_printf("miss multiply %08x%08x * %08x%08x: high %08x%08x value %d got %d [%08x%08x, %08x%08x]\n", x[0], x[1], y[0], y[1], h[0], h[1], value, got,
                   (unsigned int)(low >> 32), (unsigned int)low, (unsigned int)(high >> 32), (unsigned int)high);
      if ( got )
      {
        multiply_mantissas_s(&g[0], &g[1], x[0], x[1], (unsigned int)(low >> 32), (unsigned int)low);
        ends_same += g[0] == h[0] && g[1] == h[1];
        multiply_mantissas_s(&g[0], &g[1], x[0], x[1], (unsigned int)(high >> 32), (unsigned int)high);
        ends_same += g[0] == h[0] && g[1] == h[1];
        if ( low )
          multiply_mantissas_s(&g[0], &g[1], x[0], x[1], (unsigned int)((low - 1) >> 32), (unsigned int)(low - 1)), past_refused += g[0] != h[0] || g[1] != h[1];
        else
          ++past_refused;
        if ( high != ~0ull )
          multiply_mantissas_s(&g[0], &g[1], x[0], x[1], (unsigned int)((high + 1) >> 32), (unsigned int)(high + 1)), past_refused += g[0] != h[0] || g[1] != h[1];
        else
          ++past_refused;
      }
    }
    lib_printf("multiply_mantissas: 40000 products, y within the interval %d, ends the same %d (of 2 each), one past refused %d\n", ok_mul, ends_same, past_refused);
  }
  {
    static unsigned int record[16];
    static int table[16];
    fflush(0);
    static char printed[512], name[32];
    int ok_dump = 0, refused = 0, k2, misses = 0;
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      InvType *h = (InvType *)record;
      InvTypeLine lines[2];
      int indent = (int)(next() % 30) - 8, value, n2, q, hit = 0, length, has_name = (int)(next() % 3), type_class, f40, f80;
      memset(record, 0, sizeof(record)), memset(table, 0, sizeof(table));
      h->kind_qualifiers = (unsigned char)(1 + next() % 8) | (unsigned char)(next() & 0xe0), h->derivation_count = 0, h->derivation_index = 0, h->derivation_table = table;
      if ( next() % 3 == 0 )
        h->derivation_count = 1, h->derivation_index = -4;   /* (a pointer, inline) */
      record[2] = next() & 0xffff, record[11] = next() % 7 == 0 ? next() : next() % 300;
      for ( q = 0; q < 6 && has_name; ++q )
        name[q] = " ab_9"[next() % 5];
      name[q] = 0;
      if ( has_name == 2 )
        name[0] = 0;
      type_class = backend_type_class_s(h), f40 = qualifier_test_s(h, 0x40, 1) != 0, f80 = qualifier_test_s(h, 0x80, 2) != 0;
      {
        FILE *saved = capture_begin();
        value = dump_type_line_s(h, indent, capture, has_name ? name : 0);
        length = capture_end(saved, printed, sizeof(printed));
      }
      n2 = inv_dump_type_line(printed, value, lines);
      for ( q = 0; q < n2; ++q )
      {
        InvTypeLine *l = &lines[q];
        int start, indents[3], ni, m, i2, any = 0;
        if ( l->header != (unsigned int)h || l->type_class != (unsigned int)type_class || l->flagged != ((record[2] & 4) != 0) || (l->flagged && l->slot_word != record[11])
             || l->qualifier_40 != f40 || l->qualifier_80 != f80 || l->name_present != (has_name != 0) )
          continue;
        /* some start of the name is the true one: the name there and the indent among its */
        for ( start = l->name_low; start <= l->name_high; ++start )
        {
          int line_end = (int)strlen(";   ") + 8 + 2 + l->line_length;
          m = start - (line_end + l->pad);
          ni = inv_dump_type_line_indents(m, indents);
          for ( i2 = 0; i2 < ni; ++i2 )
            any |= indents[i2] == indent && (!has_name || ((int)strlen(name) == l->name_end - start && !strncmp(printed + start, name, strlen(name))));
        }
        hit |= any;
      }
      ok_dump += hit;
      if ( !hit && ++misses < 6 )
        lib_printf("miss dump [%s] value %d indent %d class %d n %d\n", printed, value, indent, type_class, n2);
      /* mutation: an address digit changed */
      if ( length > 6 )
      {
        char *digit = printed + strlen(";   ");
        *digit = *digit == '0' ? '1' : '0';
        n2 = inv_dump_type_line(printed, value, lines);
        refused += !n2 || lines[0].header != (unsigned int)h;
      }
    }
    lib_printf("dump_type_line: 20000 lines read back %d, an address digit changed refused %d\n", ok_dump, refused);
  }

  {
    /* batch 19: function types with descriptors (pointer levels 0..3): the conversion
       check's descriptor words before among its inverse's ways, the other value refused;
       fcnargmrg over the categories without a report: D2's word before among the ways, a
       count bit changed after refused; reuse entries holding a REG removed by
       invalidate_reuse_of: the removed number among the inverse's */
    static int table_t[16], table_s[16], table_1[16], table_2[16];
    static unsigned int desc_t[4], desc_s[4], desc_1[4], desc_2[4], pointed;
    int ok_conv = 0, convs = 0, refused_conv = 0, set_conv = 0, ok_merge = 0, merges = 0, refused_merge = 0, k2, q;
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      InvType t_h, s_h;
      InvConversionWay ways[16];
      unsigned int warning = 0x1234, wt, ws;
      int levels = (int)(next() % 4), value, n2, hit = 0, unmodelled;
      static const unsigned int counts[4] = {0, 1, 2, 3};
      memset(table_t, 0, sizeof(table_t)), memset(table_s, 0, sizeof(table_s));
      for ( q = 0; q < levels; ++q )
        table_t[2 * q] = 4, table_s[2 * q] = 4;
      table_t[2 * levels] = 2, table_t[2 * levels + 1] = (int)desc_t, table_s[2 * levels] = 2, table_s[2 * levels + 1] = (int)desc_s;
      t_h.kind_qualifiers = 4, t_h.derivation_count = (unsigned char)(levels + 1), t_h.derivation_index = 0, t_h.derivation_table = table_t;
      s_h = t_h, s_h.derivation_table = table_s;
      wt = (next() & 3) | counts[next() % 4] << 2 | (next() & 0xfffe0000u), ws = (next() & 3) | counts[next() % 4] << 2 | (next() & 0xfffe0000u);
      desc_t[1] = wt, desc_s[1] = ws;
      value = conversion_check_s(&t_h, &s_h, &warning);
      n2 = inv_function_pointer_conversion_check(&t_h, &s_h, value, warning, ways, 16);
      for ( q = 0; q < n2; ++q )
        if ( !ways[q].set )
          hit |= desc_t[1] == wt && desc_s[1] == ws;
        else
          hit |= ways[q].set == 1 ? (wt & ways[q].care) == ways[q].bits && desc_s[1] == ws : (ws & ways[q].care) == ways[q].bits && desc_t[1] == wt;
      ++convs, ok_conv += hit, set_conv += desc_t[1] != wt || desc_s[1] != ws;
      refused_conv += inv_function_pointer_conversion_check(&t_h, &s_h, value ^ 3, warning, ways, 16) == 0;
      /* fcnargmrg */
      {
        InvType h1, h2;
        InvMergeWay merge[32];
        unsigned int w1 = (next() & 3) | counts[next() % 4] << 2, w2 = (next() & 3) | counts[next() % 4] << 2, code;
        unsigned int c1 = (w1 & 1) + 4 * ((w1 & 2) >> 1) - 2 * ((w1 & 0x1fffc) == 0) + 2, c2 = (w2 & 1) + 4 * ((w2 & 2) >> 1) - 2 * ((w2 & 0x1fffc) == 0) + 2;
        code = c2 | 8 * c1;
        if ( code != 0 && code != 1 && code != 8 && code != 9 && code != 36 && code != 39 && code != 54 && code != 4 && code != 7 && code != 12 && code != 15 && code != 32
             && code != 48 && code != 52 && code != 60 && code != 56 && code != 57 )
          continue;   /* (the reports: template errors and mismatches stop the compiler; 33/49 not in the build) */
        memset(table_1, 0, sizeof(table_1)), memset(table_2, 0, sizeof(table_2));
        table_1[0] = 2, table_1[1] = (int)desc_1, table_2[0] = 2, table_2[1] = (int)desc_2;
        h1.kind_qualifiers = 4, h1.derivation_count = 1, h1.derivation_index = 0, h1.derivation_table = table_1;
        h2 = h1, h2.derivation_table = table_2;
        desc_1[1] = w1, desc_2[1] = w2, desc_2[2] = (unsigned int)&pointed, pointed = next();
        fcnargmrg_s(&h1, &h2);
        n2 = inv_fcnargmrg(&h1, &h2, merge, 32, &unmodelled);
        for ( hit = 0, q = 0; q < n2; ++q )
          hit |= (w2 & merge[q].care) == merge[q].bits && (!merge[q].count_nonzero || (w2 & 0x1fffc));
        ++merges, ok_merge += hit;
        desc_2[1] ^= 0x10000, n2 = inv_fcnargmrg(&h1, &h2, merge, 32, &unmodelled), desc_2[1] ^= 0x10000;
        for ( hit = 0, q = 0; q < n2; ++q )
          hit |= (w2 & merge[q].care) == merge[q].bits && (!merge[q].count_nonzero || (w2 & 0x1fffc));
        refused_merge += !hit;
      }
    }
    lib_printf("function_pointer_conversion_check: %d pairs (%d with a word set), words before among the ways %d, other value refused %d\n", convs, set_conv, ok_conv, refused_conv);
    lib_printf("fcnargmrg: %d pairs, D2's word before among the ways %d, a count bit changed refused %d\n", merges, ok_merge, refused_merge);
  }
  {
    static unsigned int entries[8][6];
    static InvNode regs[8], target;
    unsigned int *saved_entries = reuse_entries_s, *saved_free = reuse_free_s;
    char saved_64 = opt_64_s;
    int ok_inv = 0, invs = 0, refused_inv = 0, tested_inv = 0, k2, q;
    opt_64_s = 0;
    for ( k2 = 0; k2 < 4000; ++k2 )
    {
      int n_entries = 1 + (int)(next() % 6), removed, ks[64], n2, hit = 0, before, after;
      unsigned int *e;
      memset(entries, 0, sizeof(entries)), memset(regs, 0, sizeof(regs));
      memset(&target, 0, sizeof(target)), target.type = int_type_s19, target.opcode_0a = 10, target.left_1c = 2;
      reuse_entries_s = 0, reuse_free_s = 0;
      for ( q = n_entries - 1; q >= 0; --q )
      {
        regs[q].type = int_type_s19, regs[q].opcode_0a = 10, regs[q].left_1c = next() % 3 ? 5 : 2;   /* (some the target's register) */
        entries[q][0] = (unsigned int)reuse_entries_s, entries[q][1] = 0, entries[q][2] = (unsigned int)q, entries[q][3] = (unsigned int)&regs[q];
        if ( reuse_entries_s )
          reuse_entries_s[1] = (unsigned int)entries[q];
        reuse_entries_s = entries[q];
      }
      for ( before = 0, e = reuse_entries_s; e; e = (unsigned int *)*e )
        ++before;
      invalidate_reuse_of_s(&target);
      for ( after = 0, e = reuse_entries_s; e; e = (unsigned int *)*e )
        ++after;
      removed = before - after;
      n2 = inv_invalidate_reuse_of(&target, ks, 64);
      for ( q = 0; q < n2; ++q )
        hit |= ks[q] == removed;
      ++invs, ok_inv += n2 > 0 && hit;
      if ( removed )
      {
        unsigned int saved = reuse_free_s[3];
        reuse_free_s[3] = (unsigned int)&regs[7], regs[7].type = int_type_s19, regs[7].opcode_0a = 10, regs[7].left_1c = 9;
        n2 = inv_invalidate_reuse_of(&target, ks, 64), reuse_free_s[3] = saved;
        for ( hit = 0, q = 0; q < n2; ++q )
          hit |= ks[q] == removed;
        ++tested_inv, refused_inv += !hit;
      }
    }
    reuse_entries_s = saved_entries, reuse_free_s = saved_free, opt_64_s = saved_64;
    lib_printf("invalidate_reuse_of: %d lists, the removed number among the inverse's %d; %d with removals, the last removed made another refused %d\n", invs, ok_inv,
               tested_inv, refused_inv);
  }
  {
    /* batch 20: records through encode_fp (every regime: normal, shifted below -1022,
       dropped, carries, ties, the infinity flag and exponents, NaN kinds, no mantissa);
       the record among the double's pieces, and piece members encoding the same */
    static InvEncodeFpPiece pieces[160];
    int ok_enc = 0, encs = 0, members = 0, members_same = 0, misses = 0, refused_enc = 0, k2, q;
    for ( k2 = 0; k2 < 60000; ++k2 )
    {
      InvRecord16 record, work;
      unsigned int d[2], g[2], regime = k2 % 9;
      int n2, hit = 0, e;
      memset(&record, 0, sizeof(record));
      record.hi = next(), record.lo = next(), record.flags = next() & 0xf1;
      if ( regime < 3 )
        record.hi >>= next() % 32;
      if ( regime == 3 )
        record.lo = (record.lo & ~0xfffu) | (next() % 2 ? 0x400 : 0xc00);   /* (ties) */
      if ( regime == 4 )
        record.hi = 0xffffffffu, record.lo = next() % 2 ? 0xfffff400u : 0xfffffc00u | (next() & 0x3ff);
      if ( regime == 5 )
        record.hi = record.lo = 0;
      e = regime == 6 ? -1022 - 64 - (int)(next() % 2000) : regime == 7 ? -1022 - (int)(next() % 64) : regime == 8 ? 1000 + (int)(next() % 60) : (int)(next() % 2200) - 1100;
      record.exponent = (short)e;
      if ( next() % 9 == 0 )
        record.flags |= 2;
      if ( next() % 7 == 0 )
        record.flags |= (next() % 3 + 1) << 2;
      work = record;
      ccm_encode_fp_s(d, &work);
      n2 = inv_ccm_encode_fp(d, pieces, 80);
      for ( q = 0; q < n2; ++q )
        hit |= inv_ccm_encode_fp_piece_holds(&pieces[q], &record);
      ++encs, ok_enc += hit;
      {
        unsigned int other[2] = {d[0], d[1] ^ 1};
        int m2 = inv_ccm_encode_fp(other, pieces + 80, 80), in_other = 0;
        for ( q = 0; q < m2; ++q )
          in_other |= inv_ccm_encode_fp_piece_holds(&pieces[80 + q], &record);
        refused_enc += !in_other;
      }
      if ( !hit && ++misses < 6 )
        lib_printf("miss encode %08x%08x e %d flags %x -> %08x %08x (%d pieces)\n", record.hi, record.lo, record.exponent, record.flags, d[0], d[1], n2);
      for ( q = 0; q < n2 && q < 4; ++q )
      {
        const InvEncodeFpPiece *pc = &pieces[next() % (unsigned int)n2];
        InvRecord16 m;
        unsigned long long span, normal;
        int z = 0, ee;
        memset(&m, 0, sizeof(m)), m.flags = (next() & ~pc->flags_care & 0xf0) | pc->flags_bits | (next() & ~pc->flags_care & 0xf);
        ee = pc->e_low + (int)(next() % (unsigned int)(pc->e_high - pc->e_low + 1));
        if ( pc->path == 0 || pc->path == 3 )
          m.hi = pc->path == 3 ? next() : 0, m.lo = pc->path == 3 ? next() : 0, m.exponent = (short)ee;
        else
        {
          if ( pc->path == 1 )
            span = pc->n_high - pc->n_low, normal = pc->n_low + (span == ~0ull ? ((unsigned long long)next() << 32 | next()) : ((unsigned long long)next() << 32 | next()) % (span + 1));
          else if ( pc->path == 2 )
          {
            int s = -1022 - ee;
            unsigned long long low = pc->n_low << s, high = ((pc->n_high + 1) << s) - 1;
            if ( pc->n_low >> (64 - s) )
              continue;   /* (no N below 2^64 shifts there) */
            if ( low < TOP_S )
              low = TOP_S;
            if ( (pc->n_high + 1) >> (64 - s) )
              high = ~0ull;
            if ( low > high )
              continue;
            normal = low + ((unsigned long long)next() << 32 | next()) % (high - low + 1);
          }
          else if ( pc->path == 5 )
            normal = (((unsigned long long)next() << 32 | next()) & ~pc->n_care) | pc->n_bits;
          else
            normal = ((unsigned long long)next() << 32 | next()) | TOP_S;
          if ( !(normal & TOP_S) )
            continue;
          z = (int)(next() % 4);
          if ( normal & ((1ull << z) - 1) )
            z = 0;
          if ( ee + z > 32767 )
            z = 0;
          m.hi = (unsigned int)((normal >> z) >> 32), m.lo = (unsigned int)(normal >> z), m.exponent = (short)(ee + z);
        }
        {
          InvRecord16 shown = m;
          ccm_encode_fp_s(g, &m);
          ++members, members_same += g[0] == d[0] && g[1] == d[1];
          if ( (g[0] != d[0] || g[1] != d[1]) && ++misses < 14 )
            lib_printf("member miss path %d [%08x%08x, %08x%08x] e %d..%d care %x/%x: %08x%08x e %d flags %x -> %08x %08x want %08x %08x\n", pc->path,
                       (unsigned int)(pc->n_low >> 32), (unsigned int)pc->n_low, (unsigned int)(pc->n_high >> 32), (unsigned int)pc->n_high, pc->e_low, pc->e_high,
                       pc->flags_care, pc->flags_bits, shown.hi, shown.lo, shown.exponent, shown.flags, g[0], g[1], d[0], d[1]);
        }
      }
    }
    lib_printf("encode_fp: %d records among their double's pieces %d, not among the low bit's other double's %d; %d piece members encode the same %d\n", encs, ok_enc,
               refused_enc, members, members_same);
  }
  {
    /* batch 20: rputs texts of every feature (quote and backquote segments and insertions
       at line starts, braces, "$(" "$)", byte 1, comments) written; the plain text the
       inverse gives writes the same; a '^' in the result refused */
    static char input[600], printed[2048], again[2048], canonical[2048];
    int ok_rputs = 0, rputs_calls = 0, refused = 0, k2, q, misses = 0;
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      int at = 0, line_start = 1, tokens = 1 + (int)(next() % 14), section_before = (int)(next() % 2), section, length, n2;
      for ( q = 0; q < tokens; ++q )
      {
        unsigned int kind = next() % 13, r;
        if ( line_start && next() % 4 == 0 )
          kind = next() % 2 ? 100 : 101;   /* (an insertion at the line's start) */
        switch ( kind )
        {
          case 0: case 1: case 2: input[at++] = "abcXY,.()0 "[next() % 11]; break;
          case 3: input[at++] = '\n'; break;
          case 4: input[at++] = '{'; break;
          case 5: input[at++] = '}'; break;
          case 6: input[at++] = '$', input[at++] = next() % 2 ? '(' : ')'; break;
          case 7: input[at++] = '$'; break;
          case 8: input[at++] = 1; break;
          case 9: input[at++] = '^'; for ( r = next() % 4; r; --r ) input[at++] = "abq"[next() % 3]; input[at++] = '^'; break;
          case 10:
            if ( line_start )
              break;
            input[at++] = '\''; for ( r = next() % 4; r; --r ) input[at++] = "pq\n"[next() % 3]; input[at++] = '\'';
            break;
          case 11: case 12:
            if ( line_start )
              break;
            input[at++] = '`'; for ( r = 1 + next() % 3; r; --r ) input[at++] = "uv"[next() % 2]; input[at++] = '`';
            break;
          case 100: input[at++] = '\''; break;
          case 101: input[at++] = '`'; break;
        }
        line_start = !at || input[at - 1] == '\n';
      }
      input[at] = 0;
      current_section_inst = section_before;
      {
        FILE *saved = capture_begin();
        rputs_s(input, capture);
        length = capture_end(saved, printed, sizeof(printed));
      }
      ++rputs_calls;
      n2 = inv_rputs(printed, section_before, canonical, sizeof(canonical), &section);
      if ( n2 >= 0 )
      {
        current_section_inst = section_before;
        {
          FILE *saved = capture_begin();
          rputs_s(canonical, capture);
          capture_end(saved, again, sizeof(again));
        }
        ok_rputs += !strcmp(again, printed);
      }
      if ( (n2 < 0 || strcmp(again, printed)) && ++misses < 6 )
        lib_printf("miss rputs [%s] -> [%s] canonical %d [%s] -> [%s]\n", input, printed, n2, canonical, again);
      if ( length > 1 )
      {
        printed[length - 2] = '^';
        refused += inv_rputs(printed, section_before, canonical, sizeof(canonical), &section) < 0;
      }
    }
    lib_printf("rputs: %d texts written, the inverse's plain text writes the same %d, a '^' in the result refused %d\n", rputs_calls, ok_rputs, refused);
  }
  {
    /* batch 21: products of doubles of every class (normal, denormal, zero, infinity,
       NaN): the second among the result's boxes, not among another result's; box
       members give the same result */
    static InvFpBox boxes[4096];
    int ok_mul = 0, muls = 0, refused = 0, members = 0, members_same = 0, k2, q, misses = 0;
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      unsigned int a[2], b[2], d[2], g[2], other[2];
      int n2, hit = 0;
      for ( q = 0; q < 2; ++q )
      {
        unsigned int *w = q ? b : a, cls = next() % 10, field = cls < 6 ? 1023 + (unsigned int)((int)(next() % 1200) - 600) : cls == 6 ? 0 : cls == 7 ? 2047 : cls == 8 ? 1 + next() % 60 : 2000 + next() % 46;
        w[0] = (next() & 0x800fffffu) | field << 20, w[1] = next();
        if ( cls == 6 && next() % 3 == 0 )
          w[0] &= 0x80000000u, w[1] = 0;   /* (zero) */
        if ( cls == 7 && next() % 2 )
          w[0] &= 0xfff00000u, w[1] = 0;   /* (infinity) */
      }
      multiply_fp_s(d, a, b);
      n2 = inv_ccm_multiply_fp(d, a, boxes, 4096);
      for ( q = 0; q < n2; ++q )
        hit |= inv_ccm_multiply_fp_box_holds(&boxes[q], b);
      ++muls, ok_mul += hit;
      if ( !hit && ++misses < 6 )
        lib_printf("miss multiply %08x%08x * %08x%08x = %08x%08x (%d boxes)\n", a[0], a[1], b[0], b[1], d[0], d[1], n2);
      other[0] = d[0], other[1] = d[1] ^ 1;
      n2 = inv_ccm_multiply_fp(other, a, boxes, 4096);
      for ( hit = 0, q = 0; q < n2; ++q )
        hit |= inv_ccm_multiply_fp_box_holds(&boxes[q], b);
      refused += !hit;
      n2 = inv_ccm_multiply_fp(d, a, boxes, 4096);
      for ( q = 0; q < 3 && n2; ++q )
      {
        const InvFpBox *bx = &boxes[next() % (unsigned int)n2];
        unsigned int field = (unsigned int)bx->field_low + next() % (unsigned int)(bx->field_high - bx->field_low + 1), w[2];
        unsigned long long k = bx->k_low + ((unsigned long long)next() << 32 | next()) % (bx->k_high - bx->k_low + 1);
        w[0] = (bx->sign < 0 ? next() & 0x80000000u : (unsigned int)bx->sign << 31) | field << 20 | (unsigned int)(k >> 32), w[1] = (unsigned int)k;
        multiply_fp_s(g, a, w);
        ++members, members_same += g[0] == d[0] && g[1] == d[1];
      }
    }
    lib_printf("multiply_fp: %d products, the second among the boxes %d, not among another result's %d; %d box members give the same %d\n", muls, ok_mul, refused, members,
               members_same);
  }
  {
    /* divide64 in its plain domain (remainder below the divisor): the words before given
       back; a remainder changed after refused.  Quotients of doubles: the denominator
       among the boxes (its plain domain), not among another result's; members the same */
    static InvFpBox boxes[4096];
    int ok_div64 = 0, div64s = 0, refused64 = 0, ok_div = 0, divs = 0, overflow_cases = 0, refused = 0, members = 0, members_same = 0, k2, q, misses = 0;
    for ( k2 = 0; k2 < 40000; ++k2 )
    {
      unsigned int r[2], qq[2], d[2], r0[2], q0[2], rb[2], qb[2];
      d[0] = next() | (k2 % 3 ? 0x80000000u : 0), d[1] = next();
      if ( !d[0] && !d[1] )
        d[1] = 1;
      r[0] = next() % (d[0] + 1), r[1] = next();
      if ( r[0] == d[0] && r[1] >= d[1] )
        r[1] = d[1] ? d[1] - 1 : 0, r[0] -= !d[1] && r[0];
      if ( r[0] > d[0] || (r[0] == d[0] && r[1] >= d[1]) )
        continue;
      qq[0] = next(), qq[1] = next(), r0[0] = r[0], r0[1] = r[1], q0[0] = qq[0], q0[1] = qq[1];
      divide64_s(&r[0], &r[1], &qq[0], &qq[1], &d[0], &d[1]);
      ++div64s, ok_div64 += inv_divide64(r, qq, d, rb, qb) == 1 && rb[0] == r0[0] && rb[1] == r0[1] && qb[0] == q0[0] && qb[1] == q0[1];
      r[1] ^= 1, refused64 += !(inv_divide64(r, qq, d, rb, qb) == 1 && rb[0] == r0[0] && rb[1] == r0[1] && qb[0] == q0[0] && qb[1] == q0[1]);
    }
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      unsigned int a[2], b[2], dd[2], g[2], other[2];
      int n2, hit = 0, overflow_any, plain;
      unsigned long long nm, dm;
      for ( q = 0; q < 2; ++q )
      {
        unsigned int *w = q ? b : a, cls = next() % 10, field = cls < 7 ? 1023 + (unsigned int)((int)(next() % 1200) - 600) : cls == 7 ? 0 : cls == 8 ? 1 + next() % 60 : 2000 + next() % 46;
        w[0] = (next() & 0x800fffffu) | field << 20, w[1] = next();
      }
      divide_fp_s(dd, a, b);
      nm = (a[0] >> 20 & 0x7ff ? 0x8000000000000000ull : 0) | ((unsigned long long)(a[0] & 0xfffff) << 32 | a[1]) << 11;
      dm = (b[0] >> 20 & 0x7ff && (b[0] >> 20 & 0x7ff) != 0x7ff ? 0x8000000000000000ull : 0) | ((unsigned long long)(b[0] & 0xfffff) << 32 | b[1]) << 11;
      plain = dm > nm >> 1;
      n2 = inv_ccm_divide_fp(dd, a, boxes, 4096, &overflow_any);
      for ( q = 0; q < n2; ++q )
        hit |= inv_ccm_multiply_fp_box_holds(&boxes[q], b);
      if ( !plain )
      {
        ++overflow_cases;
        continue;
      }
      ++divs, ok_div += hit;
      if ( !hit && ++misses < 6 )
        lib_printf("miss divide %08x%08x / %08x%08x = %08x%08x (%d boxes)\n", a[0], a[1], b[0], b[1], dd[0], dd[1], n2);
      other[0] = dd[0], other[1] = dd[1] ^ 1;
      n2 = inv_ccm_divide_fp(other, a, boxes, 4096, &overflow_any);
      for ( hit = 0, q = 0; q < n2; ++q )
        hit |= inv_ccm_multiply_fp_box_holds(&boxes[q], b);
      refused += !hit;
      n2 = inv_ccm_divide_fp(dd, a, boxes, 4096, &overflow_any);
      for ( q = 0; q < 3 && n2; ++q )
      {
        const InvFpBox *bx = &boxes[next() % (unsigned int)n2];
        unsigned int field = (unsigned int)bx->field_low + next() % (unsigned int)(bx->field_high - bx->field_low + 1), w[2];
        unsigned long long k = bx->k_low + ((unsigned long long)next() << 32 | next()) % (bx->k_high - bx->k_low + 1);
        w[0] = (bx->sign < 0 ? next() & 0x80000000u : (unsigned int)bx->sign << 31) | field << 20 | (unsigned int)(k >> 32), w[1] = (unsigned int)k;
        divide_fp_s(g, a, w);
        ++members, members_same += g[0] == dd[0] && g[1] == dd[1];
        if ( (g[0] != dd[0] || g[1] != dd[1]) && ++misses < 10 )
          lib_printf("member miss %08x%08x / %08x%08x = %08x%08x want %08x%08x box sign %d fields %d..%d k %llx..%llx (b %08x%08x)\n", a[0], a[1], w[0], w[1], g[0], g[1],
                     dd[0], dd[1], bx->sign, bx->field_low, bx->field_high, bx->k_low, bx->k_high, b[0], b[1]);
      }
    }
    lib_printf("divide64: %d plain divisions given back %d, a remainder changed refused %d\n", div64s, ok_div64, refused64);
    lib_printf("divide_fp: %d quotients (plain domain), the denominator among the boxes %d, not among another result's %d; %d box members give the same %d; %d in the overflow domain (not inverted)\n",
               divs, ok_div, refused, members, members_same, overflow_cases);
  }
  {
    /* sums of doubles of every class (normal of near and far exponents, cancelling ones,
       denormal, zero, infinity, NaN): the second among the result's boxes, not among
       another result's; members the same */
    static InvFpBox boxes[8192];
    int ok_add = 0, adds = 0, refused = 0, members = 0, members_same = 0, k2, q, misses = 0, most = 0;
    for ( k2 = 0; k2 < 20000; ++k2 )
    {
      unsigned int a[2], b[2], d[2], g[2], other[2];
      int n2, hit = 0;
      for ( q = 0; q < 2; ++q )
      {
        unsigned int *w = q ? b : a, cls = next() % 11, field = cls < 6 ? 1023 + (unsigned int)((int)(next() % 200) - 100) : cls == 6 ? 0 : cls == 7 ? 2047 : cls == 8 ? 1 + next() % 60 : cls == 9 ? 2000 + next() % 46 : 1023;
        w[0] = (next() & 0x800fffffu) | field << 20, w[1] = next();
        if ( cls == 6 && next() % 3 == 0 )
          w[0] &= 0x80000000u, w[1] = 0;
        if ( cls == 7 && next() % 2 )
          w[0] &= 0xfff00000u, w[1] = 0;
        if ( q && cls == 10 )
          b[0] = a[0] ^ 0x80000000u, b[1] = a[1] ^ (next() & 0xff);   /* (cancelling) */
      }
      add_fp_s(d, a, b);
      n2 = inv_ccm_add_fp(d, a, boxes, 8192);
      most = n2 > most ? n2 : most;
      for ( q = 0; q < n2; ++q )
        hit |= inv_ccm_multiply_fp_box_holds(&boxes[q], b);
      ++adds, ok_add += hit;
      if ( !hit && ++misses < 8 )
        lib_printf("miss add %08x%08x + %08x%08x = %08x%08x (%d boxes)\n", a[0], a[1], b[0], b[1], d[0], d[1], n2);
      other[0] = d[0], other[1] = d[1] ^ 1;
      n2 = inv_ccm_add_fp(other, a, boxes, 8192);
      for ( hit = 0, q = 0; q < n2; ++q )
        hit |= inv_ccm_multiply_fp_box_holds(&boxes[q], b);
      refused += !hit;
      n2 = inv_ccm_add_fp(d, a, boxes, 8192);
      for ( q = 0; q < 3 && n2; ++q )
      {
        const InvFpBox *bx = &boxes[next() % (unsigned int)n2];
        unsigned int field = (unsigned int)bx->field_low + next() % (unsigned int)(bx->field_high - bx->field_low + 1), w[2];
        unsigned long long k = bx->k_low + ((unsigned long long)next() << 32 | next()) % (bx->k_high - bx->k_low + 1);
        w[0] = (bx->sign < 0 ? next() & 0x80000000u : (unsigned int)bx->sign << 31) | field << 20 | (unsigned int)(k >> 32), w[1] = (unsigned int)k;
        add_fp_s(g, a, w);
        ++members, members_same += g[0] == d[0] && g[1] == d[1];
        if ( (g[0] != d[0] || g[1] != d[1]) && ++misses < 14 )
          lib_printf("member miss %08x%08x + %08x%08x = %08x%08x want %08x%08x box sign %d fields %d..%d k %llx..%llx (b %08x%08x)\n", a[0], a[1], w[0], w[1], g[0], g[1],
                     d[0], d[1], bx->sign, bx->field_low, bx->field_high, bx->k_low, bx->k_high, b[0], b[1]);
      }
    }
    lib_printf("add_fp: %d sums, the second among the boxes %d, not among another result's %d; %d box members give the same %d (boxes at most %d)\n", adds, ok_add, refused,
               members, members_same, most);
  }
  {
    /* batch 22: synthetic trees (binary, 96/97, unary, other nodes, null children, pending
       lists) dumped by side_expression at an indent; the text read back to the same tree
       (addresses, opcodes, shapes, children); an address digit changed refused */
    static InvNode pool[64];
    static InvSideNode parsed[256];
    static char printed[1 << 16];
    int ok_side = 0, sides = 0, refused = 0, k2, misses = 0;
    for ( k2 = 0; k2 < 6000; ++k2 )
    {
      int used = 0, indent = (int)(next() % 6), count, root, length;
      InvNode *tree;
      /* a random tree: each node's opcode by its class, children at depth below 4 */
      {
        int stack_depth[64], k, made;
        memset(pool, 0, sizeof(pool));
        for ( k = 0; k < 64; ++k )
          pool[k].type = int_type_s19, pool[k].flags_08 = (unsigned short)(next() & 4), pool[k].unknown_2c = next() % 300;
        tree = &pool[used++], stack_depth[0] = 0, made = 1;
        for ( k = 0; k < made && used < 60; ++k )
        {
          InvNode *node = &pool[k];
          int op, f, depth = stack_depth[k], kids = 0, c;
          do
            op = (int)(next() % 98), f = backend_opcode_class_flags_s22[op];
          while ( depth >= 3 && ((f & 0x40) || (f & 0x20) || op == 96 || op == 97) );
          node->opcode_0a = (unsigned char)op;
          kids = op == 96 || op == 97 ? 3 : f & 0x40 ? 2 : f & 0x20 ? 1 : 0;
          for ( c = 0; c < kids; ++c )
          {
            InvNode *child = next() % 6 == 0 || used >= 60 ? 0 : &pool[used];
            if ( child )
              stack_depth[used] = depth + 1, ++used, ++made;
            if ( c == 0 )
              node->left_1c = (unsigned int)child;
            else if ( c == 1 )
              node->right_20 = (unsigned int)child;
            else
              node->third_24 = (unsigned int)child;
          }
          if ( depth < 2 && next() % 7 == 0 && used < 60 )
            node->unknown_10 = (unsigned int)&pool[used], stack_depth[used] = depth + 1, ++used, ++made;
        }
      }
      {
        FILE *saved = capture_begin();
        side_expression_s(next() % 9 == 0 ? 0 : tree, indent, capture);
        length = capture_end(saved, printed, sizeof(printed));
      }
      ++sides;
      root = inv_side_expression(printed, indent, parsed, 256, &count);
      {
        /* compare: each parsed node's header the node, its opcode and children the node's */
        int k, good = printed[0] == ';' && (root >= 0 ? (unsigned int)parsed[root].line.header == (unsigned int)tree : !strncmp(printed, ";   0x00", 8) && count == 0);
        for ( k = 0; k < count && good; ++k )
        {
          InvNode *node = (InvNode *)parsed[k].line.header;
          int op = (signed char)node->opcode_0a;
          good = (parsed[k].opcode < 0 ? op == 96 || op == 97 : parsed[k].opcode == op)
                 && (parsed[k].left < 0 ? !node->left_1c : (unsigned int)parsed[parsed[k].left].line.header == node->left_1c);
          if ( parsed[k].shape >= 2 )
            good = good && (parsed[k].right < 0 ? !node->right_20 : (unsigned int)parsed[parsed[k].right].line.header == node->right_20);
          if ( parsed[k].shape == 3 )
            good = good && (parsed[k].third < 0 ? !node->third_24 : (unsigned int)parsed[parsed[k].third].line.header == node->third_24);
          good = good && (parsed[k].pending < 0 ? !node->unknown_10 : (unsigned int)parsed[parsed[k].pending].line.header == node->unknown_10);
        }
        ok_side += good;
        if ( !good && ++misses < 4 )
          lib_printf("miss side root %d count %d:\n%s", root, count, printed);
      }
      if ( length > 12 && strncmp(printed, ";   0x00", 8) )
      {
        /* the root's own address digit changed: the root's line (the pending line's for a list) */
        int k, at = -1;
        char want[16];
        snprintf(want, sizeof(want), "%8.8X", (unsigned int)tree);
        for ( k = 0; printed[k] && at < 0; ++k )
          if ( !strncmp(printed + k, want, 8) )
            at = k;
        if ( at >= 0 )
          printed[at + 7] = printed[at + 7] == '0' ? '1' : '0';
        root = inv_side_expression(printed, indent, parsed, 256, &count);
        refused += root < 0 || (unsigned int)parsed[root].line.header != (unsigned int)tree;
      }
      else
        ++refused;
    }
    lib_printf("side_expression: %d dumps read back %d, an address digit changed refused %d\n", sides, ok_side, refused);
  }
  {
    /* batch 24: data lines (sizes 1, 2, 4), fills of 0..40 bytes, source lines copied from
       a scratch source (wanted lines past the counter, an end), operator names of every
       opcode both ways: read back; a character more refused */
    static char printed[4096], text[64], got[4096];
    int ok_data = 0, datas = 0, ok_fill = 0, fills = 0, ok_lines = 0, lines_calls = 0, ok_names = 0, names = 0, refused = 0, k2, q;
    for ( k2 = 0; k2 < 3000; ++k2 )
    {
      int size = "\1\2\4"[k2 % 3], got_size, length;
      for ( q = 0; q < (int)(next() % 20); ++q )
        text[q] = "abc0x,9 "[next() % 8];
      text[q] = 0;
      {
        FILE *saved = capture_begin();
        put_data_line_s(text, size);
        length = capture_end(saved, printed, sizeof(printed));
      }
      ++datas, ok_data += inv_put_data_line(printed, &got_size, got, sizeof(got)) && got_size == size && !strcmp(got, text);
      if ( length )
        printed[length - 1] = 'Q', refused += !(inv_put_data_line(printed, &got_size, got, sizeof(got)) && got_size == size && !strcmp(got, text));
    }
    for ( k2 = 0; k2 < 41; ++k2 )
    {
      int count, length;
      {
        FILE *saved = capture_begin();
        emit_bit_field_fill_s(k2);
        length = capture_end(saved, printed, sizeof(printed));
      }
      ++fills, ok_fill += inv_emit_bit_field_fill(printed, &count) >= 0 && count == k2;
      if ( length )
        printed[length - 1] = 'Q', refused += !(inv_emit_bit_field_fill(printed, &count) >= 0 && count == k2);
    }
    {
      /* a scratch source of 12 lines (one with a carriage return), copied in steps */
      FILE *source, *saved_source = source_stream_s;
      int saved_counter = source_line_counter_s;
      const char *path = inv_inst_scratch_path("listing.c");
      FILE *w = lib_fopen(path, "wb");
      if ( w )
      {
        static const char body[] = "int a;\nint b;\r\n\nint c = 1;\nx\ny\nz\n\n\nlast\nmore\nend\n";
        lib_fputs(body, w), lib_fclose(w);
        for ( k2 = 0; k2 < 40; ++k2 )
        {
          int wanted = 0, counter_before, low, high, before;
          if ( !(source = lib_fopen(path, "rb")) )
            break;
          source_stream_s = source, source_line_counter_s = 0;
          while ( source_line_counter_s >= 0 && wanted < 20 )
          {
            wanted += (int)(next() % 4);
            before = source_line_counter_s;
            {
              FILE *saved = capture_begin();
              copy_source_lines_s((unsigned int)wanted);
              capture_end(saved, printed, sizeof(printed));
            }
            ++lines_calls, ok_lines += inv_copy_source_lines(printed, &counter_before, &low, &high) && (counter_before == -2 || counter_before == before)
                                      && wanted >= low && wanted <= high;
          }
          lib_fclose(source);
        }
      }
      source_stream_s = saved_source, source_line_counter_s = saved_counter;
    }
    for ( k2 = 0; k2 < 256; ++k2 )
    {
      char *name = operator_name_s(k2 - 128, 0, k2 & 1);
      int opcodes[8], thirds[8], n2 = inv_operator_name(name, opcodes, thirds, 8), hit = 0;
      for ( q = 0; q < n2; ++q )
        hit |= opcodes[q] == k2 - 128 && (thirds[q] < 0 || thirds[q] == (k2 & 1));
      ++names, ok_names += hit;
    }
    lib_printf("batch 24: put_data_line %d read back %d; emit_bit_field_fill %d read back %d; copy_source_lines %d read back %d; operator_name %d read back %d; a character more refused %d of %d\n",
               datas, ok_data, fills, ok_fill, lines_calls, ok_lines, names, ok_names, refused, datas + fills - 1);
  }
  {
    /* batch 27: synthetic trees (binary, 96/97, unary, every leaf form, empty children)
       dumped by print_expression_tree; the text read back to the tree; a character more
       refused */
    static InvNode pool[64];
    static InvDumpNode parsed[256];
    static unsigned char symbols[4][64];
    static char printed[1 << 16];
    int dumps = 0, ok_dump = 0, refused = 0, k2, misses = 0, k;
    for ( k = 0; k < 4; ++k )
      memset(symbols[k], 0, 64), snprintf((char *)symbols[k] + 48, 16, "v%d", k);
    for ( k2 = 0; k2 < 6000; ++k2 )
    {
      int used = 0, count, root, depth_of[64], made = 1;
      InvNode *tree = &pool[used++];
      memset(pool, 0, sizeof(pool));
      for ( k = 0; k < 64; ++k )
        pool[k].type = int_type_s19;
      depth_of[0] = 0;
      for ( k = 0; k < made && used < 60; ++k )
      {
        InvNode *node = &pool[k];
        int op, f, kids, c;
        do
          op = (int)(next() % 98), f = backend_opcode_class_flags_s22[op];
        while ( depth_of[k] >= 3 && ((f & 0x40) || (f & 0x20) || op == 96 || op == 97) );
        node->opcode_0a = (unsigned char)op, node->flags_08 = (unsigned short)(next() & 0x0c);
        kids = op == 96 || op == 97 ? 3 : f & 0x40 ? 2 : f & 0x20 ? 1 : 0;
        if ( !kids )
          switch ( op )
          {
            case 5: node->left_1c = next() % 23; break;
            case 8: node->left_1c = next() % 2000 - 1000; break;
            case 9: node->left_1c = (unsigned int)symbols[next() % 4]; break;
            case 10: node->left_1c = next() % 5 == 0 ? (unsigned int)-1 : next() % 16; break;
            case 12: case 13: node->left_1c = (unsigned int)symbols[next() % 4], node->right_20 = next() % 200 - 100; break;
          }
        for ( c = 0; c < kids; ++c )
        {
          InvNode *child = next() % 6 == 0 || used >= 60 ? 0 : &pool[used];
          if ( child )
            depth_of[used] = depth_of[k] + 1, ++used, ++made;
          if ( c == 0 )
            node->left_1c = (unsigned int)child;
          else if ( c == 1 )
            node->right_20 = (unsigned int)child;
          else
            node->third_24 = (unsigned int)child;
        }
      }
      {
        FILE *saved = capture_begin();
        print_expression_tree_s(capture, next() % 9 == 0 ? 0 : tree);
        capture_end(saved, printed, sizeof(printed));
      }
      ++dumps;
      root = inv_print_expression_tree(printed, parsed, 256, &count);
      if ( root > -2 && (printed[0] ? dump_matches_s27(parsed, root, tree, 0) : root == -1) )
        ++ok_dump;
      else if ( ++misses < 4 )
        lib_printf("miss dump root %d count %d: %s\n", root, count, printed);
      {
        int n = (int)strlen(printed);
        if ( n + 2 < (int)sizeof(printed) )
        {
          memmove(printed + n, printed + n - (n > 0), 2), printed[n - (n > 0)] = 'Q';
          root = inv_print_expression_tree(printed, parsed, 256, &count);
          refused += !(root > -2 && dump_matches_s27(parsed, root, tree, 0));
        }
      }
    }
    lib_printf("batch 27: print_expression_tree %d dumps read back %d, a character more refused %d\n", dumps, ok_dump, refused);
  }
  {
    /* batch 27: synthetic asm statements (text pieces with newlines, raw modes; variables
       of classes 1, 8, 16 (named or numbered), 96 (flagged or not), 97, and 102 with
       location records) written by genasm at an event; the event read back among the
       intervals; a character more refused */
    extern int __cdecl genasm_s(unsigned char *list, unsigned int event_index) __asm__("FUN_00405f4c");
    extern char *a6_forms_s27[8] __asm__("PTR_DAT_004ae7d8");
    extern char *a7_forms_s27[8] __asm__("PTR_DAT_004ae7f8");
    extern unsigned char frame_pointer_mode_s27 __asm__("DAT_004bd6a1");
    static unsigned char pieces[8][64], variables[8][96];
    static unsigned int records[8][4][12], numbers[8];
    static char printed[1 << 14];
    static const char *texts[] = {" MOVE.L ", ",", "#1", "\n", " JMP ", "D", "(A0)", "\n NOP\n"};
    static const int classes[] = {1, 8, 16, 96, 97, 102};
    char **forms = frame_pointer_mode_s27 == 3 ? a6_forms_s27 : a7_forms_s27;
    int statements = 0, ok_statement = 0, refused = 0, located = 0, k2, misses = 0, frames = forms[4] && forms[5] && forms[6] && forms[7];
    unsigned int lows[64], highs[64];
    for ( k2 = 0; k2 < 6000; ++k2 )
    {
      int count = 1 + (int)(next() % 6), q, raw = (int)(next() % 2), n, hit = 0, has_102 = 0;
      unsigned int event = next() % 40;
      for ( q = 0; q < count; ++q )
      {
        unsigned char *piece = pieces[q], *variable = variables[q];
        memset(piece, 0, 64);
        *(unsigned char **)piece = q + 1 < count ? pieces[q + 1] : 0, piece[5] = (unsigned char)(next() % 8 == 0 ? !raw : raw);
        if ( next() % 2 )
        {
          piece[6] = 1, strcpy((char *)piece + 8, texts[next() % 8]);
          continue;
        }
        piece[6] = 2, *(unsigned char **)(piece + 8) = variable;
        memset(variable, 0, 96), snprintf((char *)variable + 48, 16, "var%d", q);
        do
          variable[20] = (unsigned char)classes[next() % 6];
        while ( variable[20] == 96 && !frames );
        numbers[q] = next() % 3 ? 0 : 1 + next() % 500, *(unsigned int *)(variable + 12) = numbers[q];
        *(unsigned int *)(variable + 8) = next() % 2 ? 0x100 : 0;
        *(int *)(variable + 4) = variable[20] == 97 ? (int)(next() % 16) : (int)(next() % 400) - 200;
        if ( variable[20] == 102 )
        {
          /* 1..3 records at rising events (the first at or below the event: a location) */
          int r, m = 1 + (int)(next() % 3);
          unsigned int at = event ? next() % (event + 1) : 0;
          has_102 = 1;
          for ( r = 0; r < m; ++r )
          {
            unsigned int *record = records[q][r], kind = frames ? 1 + next() % 2 : 1, value = kind == 1 ? next() % 16 : (next() % 400 - 200) & 0xfffffff;
            memset(record, 0, 48);
            record[0] = r + 1 < m ? (unsigned int)records[q][r + 1] : 0, record[1] = kind << 28 | value, ((unsigned char *)record)[20] = 81, record[11] = at;
            at += 1 + next() % 10;
          }
          *(unsigned int **)variable = records[q][0];
        }
      }
      {
        FILE *saved = capture_begin();
        genasm_s(pieces[0], event);
        capture_end(saved, printed, sizeof(printed));
      }
      ++statements, located += has_102;
      for ( n = inv_genasm(printed, pieces[0], lows, highs, 64), q = 0; q < n && q < 64; ++q )
        hit |= lows[q] <= event && event <= highs[q];
      ok_statement += hit;
      if ( !hit && ++misses < 6 )
      {
        char shown[512];
        int a, b = 0;
        for ( a = 0; printed[a] && b < 500; ++a )
          if ( printed[a] == '\n' )
            shown[b++] = '\\', shown[b++] = 'n';
          else
            shown[b++] = printed[a];
        shown[b] = 0;
        lib_printf("miss genasm event %u n %d: [%s] forms [%s|%s|%s|%s]\n", event, n, shown, forms[4], forms[5], forms[6], forms[7]);
        for ( q = 0; q < count; ++q )
          if ( pieces[q][6] == 1 )
            lib_printf("  piece %d raw %d text\n", q, pieces[q][5]);
          else
            lib_printf("  piece %d raw %d class %d flags %x value %d number %u\n", q, pieces[q][5], (signed char)variables[q][20], *(unsigned int *)(variables[q] + 8),
                       *(int *)(variables[q] + 4), numbers[q]);
      }
      {
        int length = (int)strlen(printed);
        memmove(printed + length, printed + length - (length > 0), 2), printed[length - (length > 0)] = 'Q';
        for ( hit = 0, n = inv_genasm(printed, pieces[0], lows, highs, 64), q = 0; q < n && q < 64; ++q )
          hit |= lows[q] <= event && event <= highs[q];
        refused += !hit;
      }
    }
    lib_printf("batch 27: genasm %d statements (%d with class-102 locations, frames %d) read back %d, a character more refused %d\n", statements, located, frames, ok_statement,
               refused);
  }
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int p, q;
  (void)envp;
  compiler_init(argv[1]);
  if ( argc > 2 && argv[2][0] == 'S' )
  {
    domains();
    return 0;
  }
  for ( p = 2; p < argc; ++p )
  {
    unsigned int length;
    const unsigned char *data = records_map(argv[p], &length), *at, *next_record;
    Record r;
    if ( !data )
      continue;
    for ( at = data + 8; record_read(at, data + length, &r, &next_record); at = next_record )
      replay_record(&r);
  }
  for ( q = 0; q < COUNTS; ++q )
    lib_printf("replay %-28s %8d calls: forward %8d, found %8d, mutation %8d, members %8d same %8d\n", counts[q].name, counts[q].calls,
               counts[q].forward, counts[q].found, counts[q].mutation, counts[q].members, counts[q].members_same);
  return 0;
}
