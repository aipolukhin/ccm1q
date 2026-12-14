#include "compiler_abi.h"
#include "float_arithmetic.h"
#include "symbol_lookup.h"
#include "driver_diagnostics.h"
#include "label_text.h"
#include "register_text.h"
#include "type_queries.h"
#include "template_output.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

enum { TEMPLATE_STACK_COUNT_DECLARED = 0x200000 };

int ccm_lowest_set_bit(int);
char *ccm_emit_constant_part(int);
extern char ccm_error_wide_constant[];
char *lib_strcpy(char *Destination, const char *Source);
extern char ccm_constant_adjust_text[];
size_t lib_strlen(const char *Str);
extern int ccm_adjusted_negative_constant;
char *format_number(char *Destination, unsigned int, int);
extern char ccm_error_byte_constant[];
extern short ccm_type_widths[];
extern char ccm_error_float_part[];
char *ccm_float_operand_text(unsigned int *words, int constant_class);
int ccm1q_table_failure(char *Format, int);
extern char ccm_error_constant_opcode[];
extern char ccm_error_temporary[];
extern char ccm_drop_left_fragment;
char *lib_strchr(const char *Str, int Val);
extern unsigned char ccm_special_temporary_selected;
extern char ccm_error_stack_directive[];
extern short data_pointer_width;
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char ccm_stack_format[];
extern unsigned int ccm_internal_stack_adjustment;
extern char ccm_error_missing_internal_name[];
char *backend_save_operand_text(char *Source);
extern char identifier_text[256];
char *lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char ccm_error_internal_symbol[];
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern char ccm_error_descriptor[];
void ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count,
                              const char *diagnostic_context, int diagnostic_mode);
void ccm_restore_diagnostic_text(char *Destination, char *Source);
extern char ccm_error_directive_K[];
extern SdsTypeHeader right_operand_type;
extern char ccm_error_duplicate_name[];
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
extern SdsTypeHeader left_operand_type;
int ccm_new_internal_name_id(void);
extern int stack_alignment;
extern char *ccm_fragment_x;
extern char *ccm_fragment_y;
extern char *ccm_fragment_z;
extern unsigned int scratch_registers_used;
extern unsigned int scratch_registers;
int ccm_note_call_clobbers(void);
extern char ccm_error_quoted_operand[];
extern char ccm_digit_values[256];
extern char ccm_error_address_fragment[];
extern char ccm_error_directive[];
extern char ccm_error_output_overflow[];
int ccm_missing_template_diagnostic(char *Format, int);
extern char ccm_error_missing_template[];

static void append_template_text(const char *text)
{
  lib_strcpy(asm_template_cursor, text);
  asm_template_cursor += lib_strlen(asm_template_cursor);
}

static void append_template_number(unsigned int word, int is_signed)
{
  format_number(asm_template_cursor, word, is_signed);
  asm_template_cursor += lib_strlen(asm_template_cursor);
}

static const char *write_template_integer(const char *cursor, int directive,
                                          SdsExpression *node)
{
  SdsTypeHeader *type = &node->type_header;
  int stack_relative = (node->flags & EXPR_STACK_OFFSET) != 0;
  int number = node->constant_word;
  unsigned int bytes;
  int modifier = 0;
  int is_signed;

  if (directive == '~')
    number = ccm_lowest_set_bit(~number);
  else if (directive == '%')
    number = ccm_lowest_set_bit(number);
  else if (cursor[0] == ':' && cursor[1] == 's') {
    cursor += 2;
    number = ccm_adjust_constant_bits(number, type);
  }

  if (*cursor == ':') {
    modifier = cursor[1];
    if (modifier == 'b' || modifier == 'B' || modifier == 'w')
      cursor += 2;
  }
  bytes = (unsigned int)number;
  switch (modifier) {
  case 'w':
    if (stack_relative)
      report_internal_error(ccm_error_wide_constant);
    ccm_emit_constant_part(bytes >> 16);
    ccm_emit_constant_part((ccm1q_u16)bytes);
    break;
  case 'B':
    ccm_emit_constant_part(bytes >> 24);
    ccm_emit_constant_part((bytes >> 16) & 255u);
    /* A long constant ends with the same two bytes as a short constant. */
    /* fall through */
  case 'b':
    if (stack_relative)
      report_internal_error(ccm_error_byte_constant);
    ccm_emit_constant_part((bytes >> 8) & 255u);
    ccm_emit_constant_part((unsigned char)bytes);
    break;
  default:
    is_signed = !(type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) && ccm_header_is_integer(type);
    if (stack_relative) {
      *asm_template_cursor++ = '%';
      if (!compiler_options.use_fixed_frame_layout &&
          ((!is_signed && !number) || (is_signed && number <= 0))) {
        append_template_text(ccm_constant_adjust_text);
        ccm_adjusted_negative_constant = 1;
      }
      if (!is_signed || number >= 0)
        *asm_template_cursor++ = '+';
    }
    append_template_number(bytes, is_signed);
    break;
  }
  return cursor;
}

static const char *write_template_float(const char *cursor, SdsExpression *node)
{
  unsigned int kind = node->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  unsigned int first;
  unsigned int second;
  int part;

  if (*cursor != ':') {
    append_template_text(ccm_float_operand_text(node->constant_words,
                                                ccm_current_rule->opcode_dependent_aux));
    return cursor;
  }

  if (ccm_type_widths[kind] == 8) {
    first = node->constant_word;
    second = node->constant_high_word;
  } else {
    ccm_narrow_float_encoding(&first, node->constant_words);
    second = 0;
  }
  part = cursor[1];
  if (part == '0')
    append_template_number(first, 0);
  else if (part == '1')
    append_template_number(second, 0);
  else
    report_internal_error(ccm_error_float_part);
  return cursor + 2;
}

static const char *write_template_constant(const char *cursor, int directive)
{
  SdsExpression *node = ccm_current_node;
  SdsTypeHeader *type = &node->type_header;

  switch (node->opcode) {
  case EXPR_CONSTANT:
    if (ccm_header_is_integer(type) || header_is_pointer(type))
      return write_template_integer(cursor, directive, node);
    if (ccm_header_is_floating(type))
      return write_template_float(cursor, node);
    break;
  case EXPR_SYMBOL:
  case EXPR_PC_RELATIVE_SYMBOL:
    *asm_template_cursor++ = '_';
    append_template_text(ccm_symbol_text(node->symbol));
    if ((int)node->symbol_addend > 0)
      *asm_template_cursor++ = '+';
    if (node->symbol_addend)
      append_template_number(node->symbol_addend, 1);
    return cursor;
  }
  ccm1q_table_failure(ccm_error_constant_opcode, (signed char)node->opcode);
  return cursor;
}

/* Expand the stack adjustment and associate its argument count with a name. */
static const char *write_template_stack_count(const char *cursor, const char *internal_name,
                                              unsigned int internal_name_length)
{
  char count_text[12];
  char *saved_diagnostic;
  SdsSymbol *symbol;
  int requested_count;
  SdsFunctionDescriptor *descriptor;

  if (*cursor < '0' || *cursor > '9')
    report_internal_error(ccm_error_stack_directive);
  requested_count = data_pointer_width * (*cursor++ - '0');
  if (!requested_count)
    return cursor;
  if (ccm_internal_stack_adjustment) {
    format_number(count_text, (unsigned int)requested_count, 0);
    lib_sprintf(asm_template_cursor, ccm_stack_format, count_text);
    asm_template_cursor = lib_strchr(asm_template_cursor, 0);
  }
  if (!internal_name_length) {
    report_internal_error(ccm_error_missing_internal_name);
    return cursor;
  }
  saved_diagnostic = backend_save_operand_text(identifier_text);
  lib_strncpy(identifier_text, internal_name + 1, internal_name_length - 1);
  identifier_text[internal_name_length - 1] = 0;
  symbol = ccm_find_internal_symbol(SDS_LOOKUP_FILE_SCOPE_ONLY);
  if (symbol) {
    if (ccm_derivation_kind(&symbol->type_header) == SDS_DERIVATION_FUNCTION) {
      if (symbol->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION) {
        if (symbol->flags & SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE)
          ccm_template_diagnostic(ccm_error_internal_symbol, identifier_text);
        symbol->flags |= TEMPLATE_STACK_COUNT_DECLARED;
        symbol->payload = (unsigned int)requested_count;
      }
      descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&symbol->type_header);
      if (!descriptor)
        report_internal_error(ccm_error_descriptor);
      ccm_set_descriptor_count(descriptor, requested_count, identifier_text, 1);
    } else if (symbol->record_class != SDS_SYMBOL_EXTERNAL_DECLARATION ||
               !(symbol->flags & TEMPLATE_STACK_COUNT_DECLARED) ||
               symbol->payload != (unsigned int)requested_count)
      ccm_template_diagnostic(ccm_error_internal_symbol, identifier_text);
  } else {
    symbol = ccm_create_internal_symbol(identifier_text,
                               SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
    symbol->flags |= TEMPLATE_STACK_COUNT_DECLARED;
    symbol->lookup_scope = 0;
    symbol->payload = (unsigned int)requested_count;
    ccm_install_internal_symbol(symbol, 1);
  }
  ccm_restore_diagnostic_text(identifier_text, saved_diagnostic);
  return cursor;
}

/* Expand the operand before applying any displacement or address edits. */
static const char *expand_template_operand(const char *cursor, const char *template_text,
                                          const char *fragment, int skip_quotes)
{
  int modifier;
  char *fragment_start;
  int displacement;
  const char *closing_percent;

  modifier = 0;
  if (*cursor == ':' &&
      (modifier = (unsigned char)ccm_digit_values[(unsigned char)cursor[1]]) <= 9) {
    if ((lib_strchr(fragment, '`') || lib_strchr(fragment, '\'')) && modifier)
      ccm_template_diagnostic(ccm_error_quoted_operand, template_text);
    cursor += 2;
  } else
    modifier = 0;
  fragment_start = asm_template_cursor;
  sds_replace(fragment, modifier, skip_quotes);
  if (cursor[0] == ':' && cursor[1] == 'x') {
    cursor += 2;
    displacement = 0;
    while ((modifier = (unsigned char)ccm_digit_values[(unsigned char)*cursor]) < 16) {
      /* Accumulate hexadecimal displacements modulo the target word size. */
      displacement = (int)((unsigned int)displacement * 16u + (unsigned int)modifier);
      ++cursor;
    }
    if (displacement)
      ccm_edit_displacement((unsigned int)displacement, fragment_start, &asm_template_cursor,
                            asm_template_buffer + SDS_TEMPLATE_BUFFER_SIZE);
    if (*cursor == ';')
      ++cursor;
    else if (*cursor == '%') {
      closing_percent = lib_strchr(++cursor, '%');
      if (!closing_percent)
        ccm_template_diagnostic(ccm_error_address_fragment, template_text);
      ccm_edit_address_fragment(cursor, (int)(closing_percent - cursor), fragment_start,
                                &asm_template_cursor,
                                asm_template_buffer + SDS_TEMPLATE_BUFFER_SIZE);
      cursor = closing_percent + 1;
    }
  }
  return cursor;
}

/* Braces select an alternative and repeated operands skip quoted fragments. */
char *sds_replace(const char *text, int target_region, int skip_quoted_text)
{
  const char *cursor = text;
  const char *fragment;
  const char *internal_name = 0;
  unsigned int internal_name_length = 0;
  unsigned char temporary_seen[SDS_TEMPLATE_TEMPORARY_LIMIT] = {0};
  int left_seen = 0;
  int right_seen = 0;
  int region_count = 0;
  int brace_depth = 0;
  int character, directive, index;
  int requested_count, fragment_seen;

  if (!cursor) {
    if (ccm_current_rule->node_opcode == EXPR_REGISTER) {
      append_template_text(ccm_register_text(ccm_current_rule->opcode_dependent_aux));
    } else
      ccm_missing_template_diagnostic(ccm_error_missing_template, (int)ccm_current_rule);
    goto terminate_output;
  }
  for (;;) {
    if (!*cursor)
      goto terminate_output;
    while ((*cursor == '`' || *cursor == '\'') && skip_quoted_text) {
      int quote = *cursor++;
      while (*cursor) {
        character = *cursor++;
        if (character == quote)
          break;
      }
    }
    if (region_count < target_region && *cursor != '{' && *cursor != '}') {
      ++cursor;
      continue;
    }
    character = *cursor++;
    if (character == '$') {
      directive = *cursor++;
      switch (directive) {
      case '%':
      case '0':
      case '~':
        cursor = write_template_constant(cursor, directive);
        continue;
      case '(':
        *asm_template_cursor++ = '$';
        *asm_template_cursor++ = '(';
        continue;
      case ')':
        *asm_template_cursor++ = '$';
        *asm_template_cursor++ = ')';
        continue;
      case '1':
      case '2':
      case '3':
      case '4':
      case '5':
      case '6':
      case '7':
      case '8':
      case '9':
        index = directive - '1';
        fragment_seen = temporary_seen[index];
        temporary_seen[index] = 1;
        if (index >= ccm_temporary_count)
          ccm_template_diagnostic(ccm_error_temporary, text);
        fragment = ccm_selected_temporaries[index]->template_pointer;
        if (!fragment)
          fragment = ccm_register_text(ccm_selected_temporaries[index]->opcode_dependent_aux);
        goto expand_operand;
      case 'C':
        if (ccm_drop_left_fragment) {
          zapreg(ccm_left_operand);
          cursor = ccm_skip_fragment(cursor, 'Z');
        }
        continue;
      case 'E':
        ccm_raw_template_message((char *)cursor);
        cursor = lib_strchr(cursor, 0);
        continue;
      case 'I':
        if (ccm_special_temporary_selected)
          cursor = ccm_skip_fragment(cursor, 'Z');
        continue;
      case 'J':
        cursor = write_template_stack_count(cursor, internal_name, internal_name_length);
        continue;
      case 'K':
        report_internal_error(ccm_error_directive_K);
        continue;
      case 'L':
        requested_count = backend_type_size_bytes(&left_operand_type);
        goto format_size;
      case 'O':
        requested_count = (unsigned char)(ccm_header_mode_word(&left_operand_type) >> 16);
        goto format_size;
      case 'P':
        requested_count = (unsigned char)(ccm_header_mode_word(&right_operand_type) >> 16);
        goto format_size;
      case 'R':
        requested_count = backend_type_size_bytes(&right_operand_type);
      format_size:
        append_template_number((unsigned int)requested_count, 0);
        continue;
      case 'N':
        if (internal_name)
          report_internal_error(ccm_error_duplicate_name);
        internal_name = cursor;
        cursor = ccm_skip_fragment(cursor, 0);
        internal_name_length = (unsigned int)(cursor - internal_name);
        lib_strncpy(asm_template_cursor, internal_name, internal_name_length);
        asm_template_cursor += internal_name_length;
        continue;
      case 'Z':
        continue;
      case 'g':
        index = 0;
        goto internal_name_id;
      case 'G':
        index = 1;
        goto internal_name_id;
      case 'h':
        index = 2;
        goto internal_name_id;
      case 'H':
        index = 3;
      internal_name_id:
        *asm_template_cursor++ = '_';
        if (!ccm_internal_name_ids[index])
          ccm_internal_name_ids[index] = ccm_new_internal_name_id();
        append_template_text(format_internal_label((unsigned int)ccm_internal_name_ids[index]));
        continue;
      case 'm':
        append_template_number((unsigned int)stack_alignment, 0);
        continue;
      case 'l':
        fragment = ccm_left_operand;
        fragment_seen = left_seen;
        left_seen = 1;
        goto operand_strip;
      case 'r':
        fragment = ccm_right_operand;
        fragment_seen = right_seen;
        right_seen = 1;
      operand_strip:
        if (cursor[0] == ':' && cursor[1] == 'z') {
          cursor += 2;
          zapreg(fragment);
        }
        goto expand_operand;
      case 'c':
        fragment = branch_condition_text;
        goto clobber_operand;
      case 'x':
        fragment = ccm_fragment_x;
        goto clobber_operand;
      case 'y':
        fragment = ccm_fragment_y;
        goto clobber_operand;
      case 'z':
        fragment = ccm_fragment_z;
      clobber_operand:
        fragment_seen = 1;
        if (cursor[0] == ':' && cursor[1] == 'z') {
          cursor += 2;
          scratch_registers_used |= scratch_registers;
          ccm_note_call_clobbers();
        }
      expand_operand:
        cursor = expand_template_operand(cursor, text, fragment, fragment_seen);
        continue;
      default:
        ccm_template_diagnostic(ccm_error_directive, text);
        continue;
      }
    }
    if (character == '{') {
      if (target_region < 1)
        goto copy_literal;
      if (brace_depth++) {
        if (region_count >= target_region)
          goto copy_literal;
      } else
        ++region_count;
      continue;
    }
    if (character == '}' && target_region >= 1) {
      if (--brace_depth) {
        if (region_count >= target_region)
          goto copy_literal;
      } else if (region_count == target_region)
        goto terminate_output;
      continue;
    }
  copy_literal:
    /* Compare the cursor against the buffer limit. */
    if (asm_template_cursor >= asm_template_buffer + SDS_TEMPLATE_BUFFER_SIZE - 1)
      ccm_template_diagnostic(ccm_error_output_overflow, text);
    *asm_template_cursor++ = cursor[-1];
  }
terminate_output:
  *asm_template_cursor = 0;
  return asm_template_cursor;
}
