#include "compiler_abi.h"
#include "template_output.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

enum { TEMPLATE_STACK_COUNT_DECLARED = 0x200000 };

extern SdsExpression *ccm_current_node;
int ccm_lowest_set_bit(int);
unsigned int ccm_adjust_constant_bits(int, unsigned char *);
char *ccm_emit_constant_part(int);
int ccm_template_error(char *Source);
extern char ccm_error_wide_constant[];
int ccm_header_is_integer(SdsTypeHeader *type_header);
char *lib_strcpy(char *Destination, const char *Source);
extern char ccm_constant_adjust_text[];
size_t lib_strlen(const char *Str);
extern int ccm_adjusted_negative_constant;
char *format_number(char *Destination, unsigned int, int);
extern char ccm_error_byte_constant[];
int ccm_header_is_floating(SdsTypeHeader *);
unsigned int ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words);
extern short ccm_type_widths[];
extern char ccm_error_float_part[];
char *ccm_float_operand_text(unsigned int *words, int constant_class);
extern SdsInstructionRule *ccm_current_rule;
int header_is_pointer(SdsTypeHeader *type_header);
int ccm1q_table_failure(char *Format, int);
extern char ccm_error_constant_opcode[];
unsigned char *ccm_symbol_text(int);
int ccm_template_diagnostic(char *Format, int);
extern char ccm_error_temporary[];
extern int ccm_temporary_count;
extern SdsInstructionRule **ccm_selected_temporaries;
char *ccm_register_text(unsigned char);
int zapreg(char *);
extern char *ccm_left_operand;
unsigned char *ccm_skip_fragment(unsigned char *, int);
extern char ccm_drop_left_fragment;
int ccm_raw_template_message(char *Source);
char *lib_strchr(const char *Str, int Val);
extern char ccm_special_temporary_selected;
extern char ccm_error_stack_directive[];
extern short data_pointer_width;
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char ccm_stack_format[];
extern unsigned int ccm_internal_stack_adjustment;
extern char ccm_error_missing_internal_name[];
char *backend_save_operand_text(char *Source);
extern char identifier_text[256];
char *lib_strncpy(char *Destination, const char *Source, size_t Count);
int ccm_find_internal_symbol(char);
extern char ccm_error_internal_symbol[];
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern char ccm_error_descriptor[];
void ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count,
                              const char *diagnostic_context, int diagnostic_mode);
int ccm_derivation_kind(SdsTypeHeader *type_header);
int *ccm_create_internal_symbol(int *, char *Source, char, int);
int ccm_install_internal_symbol(int, int);
void ccm_restore_diagnostic_text(char *Destination, char *Source);
extern char ccm_error_directive_K[];
int backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsTypeHeader right_operand_type;
extern char ccm_error_duplicate_name[];
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
extern SdsTypeHeader left_operand_type;
extern int ccm_internal_name_ids[];
int ccm_new_internal_name_id(void);
unsigned char *gensym(unsigned int);
extern int stack_alignment;
extern char *ccm_right_operand;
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

/* Track the temporary registers used while expanding a replacement template. */

char *sds_replace(char *text, int target_region, int skip_quoted_text) {
  char *cursor = text;
  char *fragment;
  char *fragment_start;
  char *internal_name = 0;
  char *closing_percent;
  char *saved_diagnostic;
  char *symbol_name;
  char *register_name;
  SdsSymbol *symbol;
  SdsFunctionDescriptor *descriptor;
  SdsExpression *node;
  SdsTypeHeader *header;
  unsigned int internal_name_length = 0;
  unsigned int narrow_float_word;
  int constant_bits;
  int float_part_first, float_part_second;
  int displacement;
  unsigned char temporary_seen[9] = {0};
  char left_seen = 0, right_seen = 0, fragment_seen;
  char count_text[12];
  int region_count = 0, brace_depth = 0;
  int character, directive, modifier, quote, index;
  int signed_constant, requested_count;

  if (!cursor) {
    if (ccm_current_rule->node_opcode == EXPR_REGISTER) {
      register_name = ccm_register_text(ccm_current_rule->opcode_dependent_aux);
      lib_strcpy(asm_template_cursor, register_name);
      asm_template_cursor += lib_strlen(register_name);
    } else
      ccm_missing_template_diagnostic(ccm_error_missing_template, (int)ccm_current_rule);
    goto terminate_output;
  }
  for (;;) {
    if (!*cursor)
      goto terminate_output;
    while ((*cursor == '`' || *cursor == '\'') && skip_quoted_text) {
      quote = *cursor++;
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
        node = ccm_current_node;
        header = &node->type_header;
        if (node->opcode == EXPR_CONSTANT) {
          if (ccm_header_is_integer(header) || header_is_pointer(header)) {
            if (directive == '~')
              constant_bits = ccm_lowest_set_bit(~(int)node->value_or_left);
            else if (directive == '%')
              constant_bits = ccm_lowest_set_bit((int)node->value_or_left);
            else if (cursor[0] == ':' && cursor[1] == 's') {
              cursor += 2;
              constant_bits =
                  (int)ccm_adjust_constant_bits((int)node->value_or_left, (unsigned char *)header);
            } else
              constant_bits = (int)node->value_or_left;
            modifier = 0;
            if (*cursor == ':') {
              modifier = cursor[1];
              if (modifier == 'b' || modifier == 'B' || modifier == 'w')
                cursor += 2;
            }
            if (modifier == 'B') {
              ccm_emit_constant_part((unsigned int)constant_bits >> 24);
              ccm_emit_constant_part(((unsigned int)constant_bits >> 16) & 255u);
            } else if (modifier != 'b') {
              if (modifier == 'w') {
                if (node->flags & 8u)
                  ccm_template_error(ccm_error_wide_constant);
                ccm_emit_constant_part((unsigned int)constant_bits >> 16);
                ccm_emit_constant_part((ccm1q_u16)constant_bits);
              } else {
                signed_constant = !(header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) &&
                                  ccm_header_is_integer(header);
                if (node->flags & 8u) {
                  *asm_template_cursor++ = '%';
                  if (!compiler_options.use_fixed_frame_layout &&
                      ((!signed_constant && !constant_bits) ||
                       (signed_constant && constant_bits <= 0))) {
                    lib_strcpy(asm_template_cursor, ccm_constant_adjust_text);
                    asm_template_cursor += lib_strlen(asm_template_cursor);
                    ccm_adjusted_negative_constant = 1;
                  }
                  if (!signed_constant || constant_bits >= 0)
                    *asm_template_cursor++ = '+';
                }
                format_number(asm_template_cursor, (unsigned int)constant_bits, signed_constant);
                asm_template_cursor += lib_strlen(asm_template_cursor);
              }
              continue;
            }
            if (node->flags & 8u)
              ccm_template_error(ccm_error_byte_constant);
            ccm_emit_constant_part(((unsigned int)constant_bits >> 8) & 255u);
            ccm_emit_constant_part((unsigned char)constant_bits);
          } else if (ccm_header_is_floating(header)) {
            if (*cursor == ':') {
              ++cursor;
              if (ccm_type_widths[header->kind_qualifiers & 15u] == 8) {
                float_part_first = (int)node->value_or_left;
                float_part_second = (int)node->high_word_or_right;
              } else {
                ccm_narrow_float_encoding(&narrow_float_word, &node->value_or_left);
                float_part_first = (int)narrow_float_word;
                float_part_second = 0;
              }
              character = *cursor++;
              if (character == '0')
                format_number(asm_template_cursor, (unsigned int)float_part_first, 0);
              else if (character == '1')
                format_number(asm_template_cursor, (unsigned int)float_part_second, 0);
              else
                ccm_template_error(ccm_error_float_part);
              if (character == '0' || character == '1')
                asm_template_cursor += lib_strlen(asm_template_cursor);
            } else {
              fragment = ccm_float_operand_text(&node->value_or_left,
                                                ccm_current_rule->opcode_dependent_aux);
              lib_strcpy(asm_template_cursor, fragment);
              asm_template_cursor += lib_strlen(asm_template_cursor);
            }
          } else
            ccm1q_table_failure(ccm_error_constant_opcode, (signed char)node->opcode);
        } else if (node->opcode == EXPR_SYMBOL || node->opcode == EXPR_PC_RELATIVE_SYMBOL) {
          *asm_template_cursor++ = '_';
          symbol_name = (char *)ccm_symbol_text((int)node->value_or_left);
          lib_strcpy(asm_template_cursor, symbol_name);
          asm_template_cursor += lib_strlen(asm_template_cursor);
          if ((int)node->high_word_or_right > 0)
            *asm_template_cursor++ = '+';
          if (node->high_word_or_right) {
            format_number(asm_template_cursor, node->high_word_or_right, 1);
            asm_template_cursor += lib_strlen(asm_template_cursor);
          }
        } else
          ccm1q_table_failure(ccm_error_constant_opcode, (signed char)node->opcode);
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
        fragment_seen = (char)temporary_seen[index];
        temporary_seen[index] = 1;
        if (index >= ccm_temporary_count)
          ccm_template_diagnostic(ccm_error_temporary, (int)text);
        fragment = (char *)ccm_selected_temporaries[index]->template_pointer;
        if (!fragment)
          fragment = ccm_register_text(ccm_selected_temporaries[index]->opcode_dependent_aux);
        goto expand_operand;
      case 'C':
        if (ccm_drop_left_fragment) {
          zapreg(ccm_left_operand);
          cursor = (char *)ccm_skip_fragment((unsigned char *)cursor, 'Z');
        }
        continue;
      case 'E':
        ccm_raw_template_message(cursor);
        cursor = lib_strchr(cursor, 0);
        continue;
      case 'I':
        if (ccm_special_temporary_selected)
          cursor = (char *)ccm_skip_fragment((unsigned char *)cursor, 'Z');
        continue;
      case 'J':
        if (*cursor < '0' || *cursor > '9')
          ccm_template_error(ccm_error_stack_directive);
        requested_count = data_pointer_width * (*cursor++ - '0');
        if (!requested_count)
          continue;
        if (ccm_internal_stack_adjustment) {
          format_number(count_text, (unsigned int)requested_count, 0);
          lib_sprintf(asm_template_cursor, ccm_stack_format, count_text);
          asm_template_cursor = lib_strchr(asm_template_cursor, 0);
        }
        if (!internal_name_length) {
          ccm_template_error(ccm_error_missing_internal_name);
          continue;
        }
        saved_diagnostic = backend_save_operand_text(identifier_text);
        lib_strncpy(identifier_text, internal_name + 1, internal_name_length - 1);
        identifier_text[internal_name_length - 1] = 0;
        symbol = (SdsSymbol *)ccm_find_internal_symbol(16);
        if (symbol) {
          if (ccm_derivation_kind(&symbol->type_header) == 2) {
            if (symbol->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION) {
              if (symbol->flags & SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE)
                ccm_template_diagnostic(ccm_error_internal_symbol, (int)identifier_text);
              symbol->flags |= TEMPLATE_STACK_COUNT_DECLARED;
              symbol->payload = (unsigned int)requested_count;
            }
            descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&symbol->type_header);
            if (!descriptor)
              ccm_template_error(ccm_error_descriptor);
            ccm_set_descriptor_count(descriptor, requested_count, identifier_text, 1);
          } else if (symbol->record_class != SDS_SYMBOL_EXTERNAL_DECLARATION ||
                     !(symbol->flags & TEMPLATE_STACK_COUNT_DECLARED) ||
                     symbol->payload != (unsigned int)requested_count)
            ccm_template_diagnostic(ccm_error_internal_symbol, (int)identifier_text);
        } else {
          ccm_create_internal_symbol((int *)&symbol, identifier_text,
                                     SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
          symbol->flags |= TEMPLATE_STACK_COUNT_DECLARED;
          symbol->lookup_scope = 0;
          symbol->payload = (unsigned int)requested_count;
          ccm_install_internal_symbol((int)symbol, 1);
        }
        ccm_restore_diagnostic_text(identifier_text, saved_diagnostic);
        continue;
      case 'K':
        ccm_template_error(ccm_error_directive_K);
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
        format_number(asm_template_cursor, (unsigned int)requested_count, 0);
        asm_template_cursor += lib_strlen(asm_template_cursor);
        continue;
      case 'N':
        if (internal_name)
          ccm_template_error(ccm_error_duplicate_name);
        internal_name = cursor;
        cursor = (char *)ccm_skip_fragment((unsigned char *)cursor, 0);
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
        symbol_name = (char *)gensym((unsigned int)ccm_internal_name_ids[index]);
        lib_strcpy(asm_template_cursor, symbol_name);
        asm_template_cursor += lib_strlen(asm_template_cursor);
        continue;
      case 'm':
        format_number(asm_template_cursor, (unsigned int)stack_alignment, 0);
        asm_template_cursor += lib_strlen(asm_template_cursor);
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
        modifier = 0;
        if (*cursor == ':' &&
            (modifier = (unsigned char)ccm_digit_values[(unsigned char)cursor[1]]) <= 9) {
          if ((lib_strchr(fragment, '`') || lib_strchr(fragment, '\'')) && modifier)
            ccm_template_diagnostic(ccm_error_quoted_operand, (int)text);
          cursor += 2;
        } else
          modifier = 0;
        fragment_start = asm_template_cursor;
        sds_replace(fragment, modifier, fragment_seen);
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
              ccm_template_diagnostic(ccm_error_address_fragment, (int)text);
            ccm_edit_address_fragment(cursor, (int)(closing_percent - cursor), fragment_start,
                                      &asm_template_cursor,
                                      asm_template_buffer + SDS_TEMPLATE_BUFFER_SIZE);
            cursor = closing_percent + 1;
          }
        }
        continue;
      default:
        ccm_template_diagnostic(ccm_error_directive, (int)text);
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
      ccm_template_diagnostic(ccm_error_output_overflow, (int)text);
    *asm_template_cursor++ = cursor[-1];
  }
terminate_output:
  *asm_template_cursor = 0;
  return asm_template_cursor;
}
